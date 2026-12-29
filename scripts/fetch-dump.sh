#!/bin/sh
# 10M-scale corpus: Bangla Wikipedia + Simple English Wikipedia full
# dumps (CC BY-SA), cleaned by our own dump-extract. Local only,
# never committed. Usage: fetch-dump.sh <output-corpus.txt>
set -eu
OUT="${1:?usage: fetch-dump.sh <output-corpus.txt>}"
BIN="${MICROTEXT_BIN:-./target/release/microtext}"
: > "$OUT"
for wiki in bnwiki simplewiki; do
    echo "fetching $wiki dump..."
    curl -s "https://dumps.wikimedia.org/${wiki}/latest/${wiki}-latest-pages-articles.xml.bz2" \
        | bzcat | "$BIN" dump-extract >> "$OUT"
    echo "$wiki done: corpus now $(wc -c < "$OUT") bytes"
done
echo "corpus: $OUT ($(wc -c < "$OUT") bytes)"
