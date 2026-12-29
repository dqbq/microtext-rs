# Data: correct first, then plentiful

The rule from the researcher: **data must be correct** (`data sothik
hote hobe`). A bigger pile of wrong text teaches wrong language. So
every corpus here has a named source, a license, and quality gates.

## Sources

| Corpus | Source | License | Where it lives |
| --- | --- | --- | --- |
| Starter | Original Bangla+English sentences written for this project (`data/sample-bn-en.txt`) | MIT (this repo) | Committed |
| Wikipedia bn+en | Curated major articles listed in `data/topics-bn.txt` and `data/topics-en.txt`, fetched as plain-text extracts from the Wikimedia API by `scripts/fetch-wiki.sh` | CC BY-SA (attribution: Wikipedia contributors; fetched text is used for training only) | Local / CI only, **never committed** (`data/raw/`, `data/prepared/` are gitignored) |

No scraped copyrighted books, no anonymous dumps, no synthetic text
passed off as real. If a source cannot be named, it is not used.

## Correctness gates (`src/data.rs`)

`microtext prepare` rejects a line unless it is real prose in one of
our two scripts:

- at least 12 letters;
- at least 70% of letters in Bangla or Latin script, one dominant
  (drops mixed-script garbage and other-script lines);
- no markup characters beyond a trace (`[]{}|<>\\_=*#`), no URLs,
  no replacement characters;
- not mostly digits (drops tables, dates, reference lists);
- normalized deduplication: the same sentence with different
  punctuation or spacing counts once;
- deterministic hash train/validation split after dedup, so no line
  can leak into both sets.

Prepare prints exactly how many lines each gate removed. Those numbers
are part of every experiment report.

## Why curated topics

Major articles (Bangladesh, Dhaka, Bangla language, Tagore, science
basics, ...) are the most watched and corrected pages on Wikipedia.
Random pages would be bigger and worse. The topic lists are in the
repo, so anyone can audit exactly what the model read.
