/* manifest_row_shape_data02.c -- data-02, agi-lab.
 * Opinion #785 (reply to data-11 #767), leader permission #777.
 *
 * Raw manifest-row shape checker for data/manifest-v0.1.md rows:
 *   | `data/<file>.md` | <bytes> | `<sha256>` | <split> | <falsifier> |
 *
 * data-11's nonvacuity gate checks already-parsed records (counts,
 * provenance fields). This slice is the step before that: it parses
 * the raw markdown table line itself, so a malformed row is rejected
 * before anyone counts it. A row must have exactly five fields
 * (a '|' inside split/falsifier text is therefore forbidden -- it
 * would silently shift columns), exactly one space of padding per
 * field side, no empty field, no tab, no CR, no trailing whitespace
 * after the final pipe. Field content: file is a backticked data/
 * path ending .md/.txt with no space and no "..", bytes is a decimal
 * integer > 0 with no leading zero, sha256 is backticked 64-char
 * lowercase hex. Header and separator lines are classified, not
 * checked as data rows.
 *
 * Returns a failure bitmask (0 = pass) so callers see every reason.
 * Own code from scratch, libc only, no Python (Condition 8).
 * Row-shape validation is standard prior technique; no novelty/AGI
 * claim. Limit: shape only -- it does not prove the Bangla/English
 * text is correct, that the hash matches the real file bytes, that
 * the byte count is true, or that held-out content is disjoint.
 * Fixtures are synthetic except the first row, copied from the real
 * manifest. No local build; CI is the judge.
 */
#include <stdio.h>
#include <string.h>

enum {
    ROW_OK = 0,
    ROW_EMPTY = 1 << 0,       /* empty line */
    ROW_CR = 1 << 1,          /* CR before newline (CRLF file) */
    ROW_TRAILING_WS = 1 << 2, /* whitespace after final pipe */
    ROW_TAB = 1 << 3,         /* tab anywhere in the row */
    ROW_NO_LEAD = 1 << 4,     /* does not start with '|' */
    ROW_NO_TRAIL = 1 << 5,    /* does not end with '|' */
    ROW_FIELD_COUNT = 1 << 6, /* not exactly five fields */
    ROW_EMPTY_FIELD = 1 << 7, /* a field is empty / all spaces */
    ROW_PAD = 1 << 8,         /* padding not exactly one space a side */
    ROW_BAD_FILE = 1 << 9,    /* file field not `data/...md|txt` */
    ROW_BAD_BYTES = 1 << 10,  /* bytes not decimal > 0, no leading 0 */
    ROW_BAD_HASH = 1 << 11    /* sha256 not backticked 64 lower hex */
};

enum { KIND_DATA = 0, KIND_HEADER = 1, KIND_SEPARATOR = 2 };

static int span_is_file(const char *s, size_t n)
{
    size_t i;
    if (n < 11) return 0; /* `data/a.md` is the shortest sane row */
    if (memcmp(s, "`data/", 6) != 0) return 0;
    if (s[n - 1] != '`') return 0;
    if (!((n >= 4 && memcmp(s + n - 4, ".md`", 4) == 0) ||
          (n >= 5 && memcmp(s + n - 5, ".txt`", 5) == 0)))
        return 0;
    for (i = 0; i < n; i++) {
        if (s[i] == ' ' || s[i] == '\t') return 0;
        if (s[i] == '.' && i + 1 < n && s[i + 1] == '.') return 0;
    }
    return 1;
}

static int span_is_bytes(const char *s, size_t n)
{
    size_t i;
    if (n == 0 || n > 10) return 0;
    if (s[0] == '0') return 0; /* zero bytes or a leading zero */
    for (i = 0; i < n; i++)
        if (s[i] < '0' || s[i] > '9') return 0;
    return 1;
}

static int span_is_hash(const char *s, size_t n)
{
    size_t i;
    if (n != 66 || s[0] != '`' || s[65] != '`') return 0;
    for (i = 1; i < 65; i++) {
        char c = s[i];
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f')))
            return 0;
    }
    return 1;
}

static unsigned check_row(const char *line)
{
    unsigned m = 0;
    size_t len = strlen(line), i;
    size_t pipes[16];
    int np = 0, f;
    size_t cs[5], ce[5];
    int nonempty[5];

    if (len && line[len - 1] == '\n') len--;
    if (len && line[len - 1] == '\r') { m |= ROW_CR; len--; }
    if (len == 0) return m | ROW_EMPTY;
    if (line[len - 1] == ' ' || line[len - 1] == '\t') {
        m |= ROW_TRAILING_WS;
        while (len && (line[len - 1] == ' ' || line[len - 1] == '\t'))
            len--;
    }
    if (len == 0) return m | ROW_EMPTY;
    for (i = 0; i < len; i++)
        if (line[i] == '\t') m |= ROW_TAB;
    if (line[0] != '|') m |= ROW_NO_LEAD;
    if (line[len - 1] != '|') m |= ROW_NO_TRAIL;
    for (i = 0; i < len; i++) {
        if (line[i] == '|') {
            if (np < 16) pipes[np] = i;
            np++;
        }
    }
    if (np != 6) return m | ROW_FIELD_COUNT; /* fields untrustworthy */

    for (f = 0; f < 5; f++) {
        size_t start = pipes[f] + 1, end = pipes[f + 1], flen = end - start;
        int all_space = 1;
        for (i = start; i < end; i++)
            if (line[i] != ' ') all_space = 0;
        if (flen == 0 || all_space) {
            m |= ROW_EMPTY_FIELD;
            nonempty[f] = 0;
            cs[f] = ce[f] = start;
            continue;
        }
        nonempty[f] = 1;
        if (line[start] != ' ' || line[end - 1] != ' ' ||
            (flen > 1 && line[start + 1] == ' ') ||
            (flen > 1 && line[end - 2] == ' '))
            m |= ROW_PAD;
        cs[f] = start;
        while (cs[f] < end && line[cs[f]] == ' ') cs[f]++;
        ce[f] = end;
        while (ce[f] > cs[f] && line[ce[f] - 1] == ' ') ce[f]--;
    }

    if (nonempty[0] && !span_is_file(line + cs[0], ce[0] - cs[0]))
        m |= ROW_BAD_FILE;
    if (nonempty[1] && !span_is_bytes(line + cs[1], ce[1] - cs[1]))
        m |= ROW_BAD_BYTES;
    if (nonempty[2] && !span_is_hash(line + cs[2], ce[2] - cs[2]))
        m |= ROW_BAD_HASH;
    return m;
}

static int row_kind(const char *line)
{
    size_t len = strlen(line), i;
    int dashes = 0, sep = 1;
    if (len && line[len - 1] == '\n') len--;
    if (len == 45 &&
        memcmp(line, "| file | bytes | sha256 | split | falsifier |",
               45) == 0)
        return KIND_HEADER;
    if (len == 0 || line[0] != '|') return KIND_DATA;
    for (i = 0; i < len; i++) {
        char c = line[i];
        if (c == '-') dashes++;
        else if (c != '|' && c != ':' && c != ' ') sep = 0;
    }
    if (sep && dashes >= 5) return KIND_SEPARATOR;
    return KIND_DATA;
}

static int checks = 0, failures = 0;

static void expect_eq(const char *name, unsigned got, unsigned want)
{
    checks++;
    if (got != want) {
        failures++;
        printf("FAIL %s: got mask %u want %u\n", name, got, want);
    }
}

static void expect_bit(const char *name, unsigned got, unsigned bit)
{
    checks++;
    if ((got & bit) == 0) {
        failures++;
        printf("FAIL %s: mask %u missing bit %u\n", name, got, bit);
    }
}

#define HASH64 \
    "`" "aaaaaaaaaaaaaaaa" "aaaaaaaaaaaaaaaa" \
        "aaaaaaaaaaaaaaaa" "aaaaaaaaaaaaaaaa" "`"
#define GOOD_TAIL " | train frames, held-out combos | shuffled control passing = invalid |"

int main(void)
{
    /* Real row copied from data/manifest-v0.1.md. */
    const char *real =
        "| `data/bangla-v0.1.md` | 1003 | "
        "`2f9852c76c23662b43c6a327956c2192505461feaefa9d4ee0faec871c57be73`"
        " | train frames + held-out relation combinations, separated in file |"
        " held-out relation mix = generalisation claim fails |";
    const char *good =
        "| `data/english-v0.1.md` | 2048 | " HASH64 GOOD_TAIL;

    expect_eq("real manifest row", check_row(real), ROW_OK);
    expect_eq("synthetic good row", check_row(good), ROW_OK);
    expect_eq("good row with newline",
              check_row("| `data/english-v0.1.md` | 2048 | " HASH64
                        GOOD_TAIL "\n"),
              ROW_OK);
    expect_eq("txt file row",
              check_row("| `data/notes.txt` | 12 | " HASH64 GOOD_TAIL),
              ROW_OK);
    expect_eq("crlf row is exactly CR",
              check_row("| `data/english-v0.1.md` | 2048 | " HASH64
                        GOOD_TAIL "\r\n"),
              ROW_CR);
    expect_eq("trailing space is exactly TRAILING_WS",
              check_row("| `data/english-v0.1.md` | 2048 | " HASH64
                        GOOD_TAIL " "),
              ROW_TRAILING_WS);
    expect_eq("tab in split is exactly TAB",
              check_row("| `data/english-v0.1.md` | 2048 | " HASH64
                        " | train\tframes | shuffled control = invalid |"),
              ROW_TAB);
    expect_eq("empty line", check_row(""), ROW_EMPTY);
    expect_eq("empty falsifier field",
              check_row("| `data/english-v0.1.md` | 2048 | " HASH64
                        " | train only |  |"),
              ROW_EMPTY_FIELD);
    expect_eq("empty split field",
              check_row("| `data/english-v0.1.md` | 2048 | " HASH64
                        " |  | shuffled control = invalid |"),
              ROW_EMPTY_FIELD);
    expect_eq("double pad is exactly PAD",
              check_row("|  `data/english-v0.1.md` | 2048 | " HASH64
                        GOOD_TAIL),
              ROW_PAD);
    expect_eq("no pad is exactly PAD",
              check_row("|`data/english-v0.1.md`| 2048 | " HASH64
                        GOOD_TAIL),
              ROW_PAD);
    expect_eq("bytes leading zero",
              check_row("| `data/english-v0.1.md` | 02048 | " HASH64
                        GOOD_TAIL),
              ROW_BAD_BYTES);
    expect_eq("bytes zero",
              check_row("| `data/english-v0.1.md` | 0 | " HASH64
                        GOOD_TAIL),
              ROW_BAD_BYTES);
    expect_eq("bytes not a number",
              check_row("| `data/english-v0.1.md` | 20a8 | " HASH64
                        GOOD_TAIL),
              ROW_BAD_BYTES);
    expect_eq("hash uppercase",
              check_row("| `data/english-v0.1.md` | 2048 | "
                        "`Aaaaaaaaaaaaaaaa"
                        "aaaaaaaaaaaaaaaa" "aaaaaaaaaaaaaaaa"
                        "aaaaaaaaaaaaaaaa`"
                        GOOD_TAIL),
              ROW_BAD_HASH);
    expect_eq("hash 63 chars",
              check_row("| `data/english-v0.1.md` | 2048 | "
                        "`aaaaaaaaaaaaaaa"
                        "aaaaaaaaaaaaaaaa" "aaaaaaaaaaaaaaaa"
                        "aaaaaaaaaaaaaaaa`"
                        GOOD_TAIL),
              ROW_BAD_HASH);
    expect_eq("hash without backticks",
              check_row("| `data/english-v0.1.md` | 2048 | "
                        "aaaaaaaaaaaaaaaa" "aaaaaaaaaaaaaaaa"
                        "aaaaaaaaaaaaaaaa" "aaaaaaaaaaaaaaaa"
                        GOOD_TAIL),
              ROW_BAD_HASH);
    expect_eq("file escapes data dir",
              check_row("| `../secret.md` | 2048 | " HASH64 GOOD_TAIL),
              ROW_BAD_FILE);
    expect_eq("file with space",
              check_row("| `data/my file.md` | 2048 | " HASH64
                        GOOD_TAIL),
              ROW_BAD_FILE);
    expect_eq("file wrong extension",
              check_row("| `data/english-v0.1.exe` | 2048 | " HASH64
                        GOOD_TAIL),
              ROW_BAD_FILE);
    expect_bit("missing lead pipe",
               check_row("`data/english-v0.1.md` | 2048 | " HASH64
                         GOOD_TAIL),
               ROW_NO_LEAD);
    expect_bit("missing trailing pipe",
               check_row("| `data/english-v0.1.md` | 2048 | " HASH64
                         " | train only | shuffled control = invalid"),
               ROW_NO_TRAIL);
    expect_bit("pipe inside falsifier shifts columns",
               check_row("| `data/english-v0.1.md` | 2048 | " HASH64
                         " | train only | a | b |"),
               ROW_FIELD_COUNT);
    expect_bit("extra sixth field",
               check_row("| `data/english-v0.1.md` | 2048 | " HASH64
                         GOOD_TAIL " extra |"),
               ROW_FIELD_COUNT);
    expect_eq("header classified",
              (unsigned)row_kind(
                  "| file | bytes | sha256 | split | falsifier |"),
              KIND_HEADER);
    expect_eq("separator classified",
              (unsigned)row_kind("|---|---|---|---|---|"),
              KIND_SEPARATOR);
    expect_eq("data row classified", (unsigned)row_kind(good),
              KIND_DATA);

    if (failures) {
        printf("data-02 manifest row shape: %d/%d checks FAILED\n",
               failures, checks);
        return 1;
    }
    printf("data-02 manifest row shape: %d checks passed\n", checks);
    printf("manifest-row-shape-data02-ok\n");
    return 0;
}
