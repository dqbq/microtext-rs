//! Training-data preparation from scratch: clean, deduplicate, and split
//! raw text into train/validation sets deterministically.
//!
//! The split is by a hand-written FNV-1a hash of each cleaned line, so the
//! same input always produces the same split on every machine, and a line
//! can never appear in both sets (deduplication happens before splitting).

use std::collections::HashSet;

#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub struct Stats {
    pub input_bytes: usize,
    pub lines_in: usize,
    pub lines_kept: usize,
    pub duplicates_removed: usize,
    pub too_short_removed: usize,
    pub quality_removed: usize,
    pub train_bytes: usize,
    pub val_bytes: usize,
}

pub struct Prepared {
    pub train: Vec<u8>,
    pub val: Vec<u8>,
    pub stats: Stats,
}

/// Minimum cleaned-line length in characters. Shorter lines are noise.
const MIN_CHARS: usize = 4;

/// FNV-1a 64-bit hash, written by hand like everything else here.
pub fn fnv1a(bytes: &[u8]) -> u64 {
    let mut hash: u64 = 0xcbf2_9ce4_8422_2325;
    for &byte in bytes {
        hash ^= byte as u64;
        hash = hash.wrapping_mul(0x0000_0100_0000_01b3);
    }
    hash
}

/// Trim, collapse all internal whitespace to single spaces, drop controls.
fn clean_line(line: &str) -> String {
    line.split_whitespace().collect::<Vec<_>>().join(" ")
}

/// Data must be correct, not just plentiful. A line passes only if it is
/// real prose in one of our two scripts: at least 12 letters, at least
/// 70% of letters in Bangla or Latin script (one dominant), no markup,
/// no URLs, no replacement characters, and not mostly digits. This drops
/// headings, tables, reference lists, and mixed-script garbage.
fn quality_ok(line: &str) -> bool {
    if line.contains('\u{fffd}') || line.contains("http") {
        return false;
    }
    let markup = line
        .chars()
        .filter(|c| "[]{}|<>\\_=*#".contains(*c))
        .count();
    if markup > 2 {
        return false;
    }
    let (mut bangla, mut latin, mut other_letters, mut digits) = (0, 0, 0, 0);
    for c in line.chars() {
        if ('\u{0980}'..='\u{09ff}').contains(&c) {
            bangla += 1;
        } else if c.is_ascii_alphabetic() {
            latin += 1;
        } else if c.is_alphabetic() {
            other_letters += 1;
        } else if c.is_ascii_digit() {
            digits += 1;
        }
    }
    let letters = bangla + latin + other_letters;
    if letters < 12 || digits > letters {
        return false;
    }
    let dominant = bangla.max(latin);
    dominant * 10 >= letters * 7
}

/// Normalized deduplication key: lowercase alphanumerics only, so the
/// same sentence with different punctuation or spacing counts once.
fn dedup_key(line: &str) -> String {
    line.chars()
        .filter(|c| c.is_alphanumeric() || c.is_whitespace())
        .flat_map(|c| c.to_lowercase())
        .collect::<String>()
        .split_whitespace()
        .collect::<Vec<_>>()
        .join(" ")
}

/// Extract article plain text from a Wikimedia API JSON response,
/// hand-parsed (no JSON crate): finds every `"extract":"..."` string
/// and unescapes it, including `\uXXXX` and surrogate pairs.
pub fn extract_wiki_text(json: &[u8]) -> Vec<u8> {
    let text = String::from_utf8_lossy(json);
    let needle = "\"extract\":\"";
    let mut out = String::new();
    let mut rest = text.as_ref();
    while let Some(pos) = rest.find(needle) {
        let after = &rest[pos + needle.len()..];
        let (decoded, consumed) = decode_json_string(after);
        if !decoded.trim().is_empty() {
            out.push_str(&decoded);
            out.push_str("\n\n");
        }
        rest = &after[consumed..];
    }
    out.into_bytes()
}

/// Decode a JSON string body starting just after the opening quote.
/// Returns the decoded text and bytes consumed including closing quote.
fn decode_json_string(s: &str) -> (String, usize) {
    let bytes = s.as_bytes();
    let mut out = String::new();
    let mut i = 0;
    while i < bytes.len() {
        match bytes[i] {
            b'"' => return (out, i + 1),
            b'\\' if i + 1 < bytes.len() => {
                match bytes[i + 1] {
                    b'n' => out.push('\n'),
                    b't' => out.push('\t'),
                    b'r' => out.push('\r'),
                    b'b' => out.push('\u{0008}'),
                    b'f' => out.push('\u{000c}'),
                    b'/' => out.push('/'),
                    b'\\' => out.push('\\'),
                    b'"' => out.push('"'),
                    b'u' if i + 5 < bytes.len() => {
                        let hex = |from: usize| -> u32 {
                            u32::from_str_radix(&s[from..from + 4], 16).unwrap_or(0xfffd)
                        };
                        let mut code = hex(i + 2);
                        i += 4;
                        // Surrogate pair: high surrogate followed by \uXXXX low.
                        if (0xd800..0xdc00).contains(&code)
                            && i + 7 < bytes.len()
                            && &s[i + 2..i + 4] == "\\u"
                        {
                            let low = hex(i + 4);
                            if (0xdc00..0xe000).contains(&low) {
                                code = 0x10000 + ((code - 0xd800) << 10) + (low - 0xdc00);
                                i += 6;
                            }
                        }
                        out.push(char::from_u32(code).unwrap_or('\u{fffd}'));
                    }
                    _ => {}
                }
                i += 2;
            }
            _ => {
                let ch_len = s[i..].chars().next().map_or(1, |c| c.len_utf8());
                out.push_str(&s[i..i + ch_len]);
                i += ch_len;
            }
        }
    }
    (out, i)
}

/// Clean, deduplicate, and split raw text. `val_percent` of kept lines
/// (by hash) go to validation, the rest to training.
pub fn prepare(raw: &[u8], val_percent: u64) -> Prepared {
    let text = String::from_utf8_lossy(raw);
    let mut stats = Stats {
        input_bytes: raw.len(),
        ..Stats::default()
    };
    let mut seen: HashSet<String> = HashSet::new();
    let mut train_lines: Vec<String> = Vec::new();
    let mut val_lines: Vec<String> = Vec::new();

    for line in text.lines() {
        stats.lines_in += 1;
        let cleaned = clean_line(line);
        if cleaned.chars().count() < MIN_CHARS {
            stats.too_short_removed += 1;
            continue;
        }
        if !quality_ok(&cleaned) {
            stats.quality_removed += 1;
            continue;
        }
        if !seen.insert(dedup_key(&cleaned)) {
            stats.duplicates_removed += 1;
            continue;
        }
        stats.lines_kept += 1;
        if fnv1a(cleaned.as_bytes()) % 100 < val_percent {
            val_lines.push(cleaned);
        } else {
            train_lines.push(cleaned);
        }
    }

    let join = |lines: &[String]| -> Vec<u8> {
        if lines.is_empty() {
            Vec::new()
        } else {
            let mut out = lines.join("\n").into_bytes();
            out.push(b'\n');
            out
        }
    };
    let train = join(&train_lines);
    let val = join(&val_lines);
    stats.train_bytes = train.len();
    stats.val_bytes = val.len();
    Prepared { train, val, stats }
}

/// Clean one article's wikitext into plain lines (hand-written):
/// drop templates, refs, tables, headings markup, links keep text.
pub fn clean_wikitext(text: &str) -> String {
    let mut out = String::with_capacity(text.len());
    let bytes = text.as_bytes();
    let mut i = 0;
    let mut template_depth = 0usize;
    while i < bytes.len() {
        if text[i..].starts_with("{{") {
            template_depth += 1;
            i += 2;
            continue;
        }
        if text[i..].starts_with("}}") {
            template_depth = template_depth.saturating_sub(1);
            i += 2;
            continue;
        }
        if template_depth > 0 {
            i += text[i..].chars().next().map_or(1, |c| c.len_utf8());
            continue;
        }
        if text[i..].starts_with("[[") {
            if let Some(end) = text[i..].find("]]") {
                let inner = &text[i + 2..i + end];
                let label = inner.rsplit('|').next().unwrap_or(inner);
                let lower = inner.to_ascii_lowercase();
                if !lower.starts_with("file:")
                    && !lower.starts_with("image:")
                    && !lower.starts_with("category:")
                    && !inner.contains(':')
                {
                    out.push_str(label);
                } else if inner.contains('|')
                    && !lower.starts_with("file:")
                    && !lower.starts_with("image:")
                    && !lower.starts_with("category:")
                {
                    out.push_str(label);
                }
                i += end + 2;
                continue;
            }
        }
        if text[i..].starts_with("<ref") {
            if let Some(end) = text[i..].find("</ref>") {
                i += end + 6;
                continue;
            }
            if let Some(end) = text[i..].find("/>") {
                i += end + 2;
                continue;
            }
        }
        if bytes[i] == b'<' {
            if let Some(end) = text[i..].find('>') {
                i += end + 1;
                continue;
            }
        }
        if text[i..].starts_with("{|") {
            if let Some(end) = text[i..].find("|}") {
                i += end + 2;
                continue;
            }
        }
        let ch = text[i..].chars().next().unwrap_or(' ');
        if ch != '\'' && ch != '=' && ch != '#' && ch != '*' {
            out.push(ch);
        }
        i += ch.len_utf8();
    }
    out.replace("&amp;", "&")
        .replace("&lt;", "<")
        .replace("&gt;", ">")
        .replace("&quot;", "\"")
        .replace("&nbsp;", " ")
}

/// Stream a Wikipedia XML dump (stdin) to cleaned article text lines.
/// Only namespace 0, skips redirects. Hand-written, page by page.
pub fn extract_dump<R: std::io::Read, W: std::io::Write>(
    mut input: R,
    mut output: W,
) -> std::io::Result<u64> {
    let mut written = 0u64;
    let mut buf: Vec<u8> = Vec::with_capacity(1 << 20);
    let mut chunk = [0u8; 65536];
    loop {
        let n = input.read(&mut chunk)?;
        if n == 0 {
            break;
        }
        buf.extend_from_slice(&chunk[..n]);
        while let Some(end) = find_subslice(&buf, b"</page>") {
            let page: Vec<u8> = buf.drain(..end + 7).collect();
            written += process_page(&page, &mut output)?;
        }
        if buf.len() > 64 << 20 {
            buf.drain(..buf.len() / 2);
        }
    }
    Ok(written)
}

fn find_subslice(hay: &[u8], needle: &[u8]) -> Option<usize> {
    hay.windows(needle.len()).position(|w| w == needle)
}

fn process_page<W: std::io::Write>(page: &[u8], output: &mut W) -> std::io::Result<u64> {
    let text = String::from_utf8_lossy(page);
    if !text.contains("<ns>0</ns>") || text.contains("<redirect") {
        return Ok(0);
    }
    let Some(start) = text.find("<text") else {
        return Ok(0);
    };
    let Some(gt) = text[start..].find('>') else {
        return Ok(0);
    };
    let body_start = start + gt + 1;
    let Some(end) = text[body_start..].find("</text>") else {
        return Ok(0);
    };
    let body = &text[body_start..body_start + end];
    if body.len() < 200 {
        return Ok(0);
    }
    let cleaned = clean_wikitext(body);
    let mut written = 0u64;
    for line in cleaned.lines() {
        let line = line.trim();
        if line.chars().count() >= 40 {
            output.write_all(line.as_bytes())?;
            output.write_all(b"\n")?;
            written += line.len() as u64 + 1;
        }
    }
    Ok(written)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn cleans_dedups_and_splits() {
        let raw = "  hello   brave   new world  \nhello brave new world!\n\nhi\nআমি বাংলায় কথা বলি প্রতিদিন।\nআমি বাংলায় কথা বলি প্রতিদিন।\nthe small model learns slowly\n";
        let prepared = prepare(raw.as_bytes(), 50);
        assert_eq!(prepared.stats.duplicates_removed, 2);
        assert_eq!(prepared.stats.too_short_removed, 2);
        assert_eq!(prepared.stats.lines_kept, 3);
        let train = String::from_utf8(prepared.train).unwrap();
        let val = String::from_utf8(prepared.val).unwrap();
        assert!(!train.contains("  "), "whitespace not collapsed");
        for line in train.lines() {
            assert!(!val.lines().any(|v| v == line), "line leaked: {line}");
        }
    }

    #[test]
    fn split_is_deterministic() {
        let raw = (0..200)
            .map(|i| format!("sentence number {i} for the tiny model"))
            .collect::<Vec<_>>()
            .join("\n");
        let a = prepare(raw.as_bytes(), 10);
        let b = prepare(raw.as_bytes(), 10);
        assert_eq!(a.train, b.train);
        assert_eq!(a.val, b.val);
        assert!(
            !a.val.is_empty(),
            "10 percent of 200 lines must not be empty"
        );
        assert!(a.val.len() < a.train.len());
    }

    #[test]
    fn quality_filter_rejects_garbage() {
        assert!(quality_ok("ঢাকা বাংলাদেশের রাজধানী ও সবচেয়ে বড় শহর।"));
        assert!(quality_ok(
            "Dhaka is the capital and largest city of Bangladesh."
        ));
        assert!(!quality_ok("ইতিহাস")); // heading, too few letters
        assert!(!quality_ok("see https://example.com for more details here"));
        assert!(!quality_ok("| table | row | with | many | pipes | here |"));
        assert!(!quality_ok("12345678901234567890 12345 67890"));
        assert!(!quality_ok("mixed বাংলা and English সমান সমান text here now"));
    }

    #[test]
    fn extracts_wiki_json_text() {
        let json = r#"{"query":{"pages":{"1":{"title":"ঢাকা","extract":"ঢাকা \u09ac\u09be\u0982\u09b2\u09be\u09a6\u09c7\u09b6\u09c7\u09b0 রাজধানী।\n\nদ্বিতীয় অনুচ্ছেদ \"উদ্ধৃতি\" সহ।"}}}}"#;
        let out = String::from_utf8(extract_wiki_text(json.as_bytes())).unwrap();
        assert!(out.contains("ঢাকা বাংলাদেশের রাজধানী।"), "got: {out}");
        assert!(out.contains("দ্বিতীয় অনুচ্ছেদ \"উদ্ধৃতি\" সহ।"), "got: {out}");
        assert!(extract_wiki_text(b"{}").is_empty());
    }

    #[test]
    fn cleans_wikitext_and_dump() {
        let wiki = "ঢাকা [[বাংলাদেশ|বাংলাদেশের]] রাজধানী। {{তথ্যছক}} <ref>উৎস</ref> আরও লেখা এখানে আছে অনেক।";
        let out = clean_wikitext(wiki);
        assert!(out.contains("বাংলাদেশের রাজধানী"), "got: {out}");
        assert!(!out.contains("তথ্যছক"));
        let dump = format!(
            "<page><ns>0</ns><revision><text>{}</text></revision></page>",
            "এটি একটি দীর্ঘ বাংলা বাক্য যা পরীক্ষার জন্য লেখা হয়েছে এখানে। ".repeat(10)
        );
        let mut buf = Vec::new();
        let n = extract_dump(dump.as_bytes(), &mut buf).unwrap();
        assert!(n > 0 && !buf.is_empty());
    }

    #[test]
    fn empty_input_is_empty_output() {
        let prepared = prepare(b"", 10);
        assert!(prepared.train.is_empty());
        assert!(prepared.val.is_empty());
        assert_eq!(prepared.stats.lines_kept, 0);
    }
}
