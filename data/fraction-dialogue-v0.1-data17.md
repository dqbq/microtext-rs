# Fraction dialogue v0.1 — data-17

Own-written from scratch (Condition 8): every line below was
written for this file, no borrowed corpus, no copied dialogue.
Bangla is owner-unreviewed. Opinion agi-lab #1747, leader
permission brainGAS #1741.

Purpose: curriculum dialogue where a fraction carries the
meaning, so the fraction parity gate
(`fraction_parity_gate_data17.c`) has real pairs to guard. Each
pair keeps the same reduced fraction values on both sides; word,
numeric and mixed forms are deliberately rotated, and pair 14
reorders the two fractions (the gate compares multisets).

| # | Bangla (unreviewed) | English |
|---|---|---|
| 1 | অর্ধেক রুটিটা আমার। | Half of the bread is mine. |
| 2 | কেকের এক-চতুর্থাংশ বাকি আছে। | One quarter of the cake remains. |
| 3 | সে কাজের ৩/৪ অংশ শেষ করেছে। | He has finished three quarters of the work. |
| 4 | দুই-তৃতীয়াংশ ছাত্র এসেছে। | Two thirds of the students have come. |
| 5 | আমি বইটার এক-তৃতীয়াংশ পড়েছি। | I have read one third of the book. |
| 6 | জমির ১/২ অংশে ধান আছে। | 1/2 of the land has rice. |
| 7 | পাত্রটা তিন-পঞ্চমাংশ ভরা। | The vessel is three fifths full. |
| 8 | দাম এক-দশমাংশ কমেছে। | The price fell by one tenth. |
| 9 | নয়-দশমাংশ মানুষ একমত। | Nine tenths of the people agree. |
| 10 | সে আয়ের এক-পঞ্চমাংশ সঞ্চয় করে। | He saves one fifth of his income. |
| 11 | ২/৪ আর অর্ধেক একই কথা। | 2/4 and half are the same thing. |
| 12 | চিনির এক-অষ্টমাংশ দাও। | Add one eighth of the sugar. |
| 13 | পথের তিন-অষ্টমাংশ বাকি। | Three eighths of the road remains. |
| 14 | চার-পঞ্চমাংশ কাজ শেষ, এক-পঞ্চমাংশ বাকি। | One fifth remains; four fifths of the work is done. |
| 15 | সময়ের এক-ষষ্ঠাংশ গেছে। | One sixth of the time has passed. |

Notes:

- Pair 11 teaches reduction: ২/৪ and অর্ধেক are the same value,
  and the gate canonicalises by gcd before comparing.
- No pair writes a percent or a decimal where the other side has
  a fraction: that shape is not taught here (percent wording is
  data-20/audit territory, decimals are unguarded by this gate).
- Colloquial forms (সিকি, পৌনে, দেড়) are deliberately absent:
  their values are context-bound and the gate does not guess.
