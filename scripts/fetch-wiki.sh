#!/bin/sh
# Fetch correct, open-license Bangla+English text from Wikipedia
# (CC BY-SA) for the curated topics in data/topics-{bn,en}.txt.
# One article per API request (whole-article extracts are limited to
# one per request), polite user agent, plain-text extracts only.
# The JSON is parsed by our own `microtext extract` command.
# Output corpus is local/CI only and is never committed.
set -eu

OUT="${1:?usage: fetch-wiki.sh <output-corpus.txt>}"
BIN="${MICROTEXT_BIN:-./target/release/microtext}"
UA="MicroTextResearch/0.1 (https://github.com/dqbq/microtext-rs)"

: > "$OUT"
for lang in bn en; do
    while IFS= read -r title; do
        [ -n "$title" ] || continue
        tmp="$(mktemp)"
        curl -s -A "$UA" -G "https://${lang}.wikipedia.org/w/api.php" \
            --data-urlencode "action=query" \
            --data-urlencode "prop=extracts" \
            --data-urlencode "explaintext=1" \
            --data-urlencode "exsectionformat=plain" \
            --data-urlencode "redirects=1" \
            --data-urlencode "format=json" \
            --data-urlencode "titles=${title}" \
            -o "$tmp"
        "$BIN" extract --in "$tmp" >> "$OUT"
        rm -f "$tmp"
    done < "data/topics-${lang}.txt"
    echo "fetched ${lang}: corpus now $(wc -c < "$OUT") bytes"
done
echo "corpus: $OUT ($(wc -c < "$OUT") bytes)"
