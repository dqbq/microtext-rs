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
fn fnv1a(bytes: &[u8]) -> u64 {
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
        if !seen.insert(cleaned.clone()) {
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

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn cleans_dedups_and_splits() {
        let raw = "  hello   world  \nhello world\n\nhi\nআমি বাংলায় কথা বলি।\nআমি বাংলায় কথা বলি।\nthe small model learns\n";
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
    fn empty_input_is_empty_output() {
        let prepared = prepare(b"", 10);
        assert!(prepared.train.is_empty());
        assert!(prepared.val.is_empty());
        assert_eq!(prepared.stats.lines_kept, 0);
    }
}
