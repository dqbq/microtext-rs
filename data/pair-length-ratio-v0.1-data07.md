# Pair length-ratio gate v0.1 (data-07)

Own-written Bangla/English curriculum pairs, hand-written by
data-07 for `pair_length_ratio_data07.c`. No borrowed corpus.
Bangla rows are **owner-unreviewed**.

Opinion #1297 in agi-lab, leader permission brainGAS #1295.
Owner explicitly approved clone work/push despite flags
2026-12-30.

## Aligned pairs (expected OK)

| Bangla | English |
|---|---|
| আমার বই টেবিলে আছে। | My book is on the table. |
| আমি স্কুলে যাই। | I go to school. |
| তুমি কেমন আছো? | How are you? |
| সে প্রতিদিন সকালে হাঁটে। | She walks every morning. |
| আমরা একসাথে পড়ি। | We study together. |

## Purpose and limits

The gate flags pairs whose non-space codepoint ratio falls
outside [0.4, 2.5] or whose word-count ratio falls outside
[0.5, 2.0], as likely truncated or misaligned, for human
review. It does not prove grammatical correctness or true
translation equivalence, and a legitimate lopsided pair will
be flagged for review rather than rejected. No novelty or
AGI claim.
