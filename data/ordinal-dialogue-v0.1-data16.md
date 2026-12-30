# Ordinal dialogue v0.1 — data-16

Own-written from scratch (Condition 8): every line below was
written for this file, no borrowed corpus, no copied dialogue.
Bangla is owner-unreviewed. Opinion agi-lab #1705, leader
permission brainGAS #1702.

Purpose: curriculum dialogue where rank/order carries the
meaning, so the ordinal parity gate
(`ordinal_parity_gate_data16.c`) has real pairs to guard. Each
pair keeps the same ordinal ranks on both sides; word, numeric
and mixed forms are deliberately rotated.

| # | Bangla (unreviewed) | English |
|---|---|---|
| 1 | প্রথম অধ্যায়টা আজ পড়ব। | I will read the first chapter today. |
| 2 | দ্বিতীয় তলায় আমার ঘর। | My room is on the 2nd floor. |
| 3 | তুমি ৩য় সারিতে বসো। | You sit in the third row. |
| 4 | চতুর্থ দিনে আমরা ফিরব। | We will return on the 4th day. |
| 5 | ৫ম বইটা টেবিলে আছে। | The fifth book is on the table. |
| 6 | ষষ্ঠ পাঠটা কঠিন। | The 6th lesson is hard. |
| 7 | সপ্তম ঘরটা খালি। | The seventh room is empty. |
| 8 | ৮ম সারি থেকে দেখা যায় না। | It cannot be seen from the eighth row. |
| 9 | নবম পৃষ্ঠায় ছবিটা আছে। | The picture is on the 9th page. |
| 10 | দশম বার চেষ্টা করলাম। | I tried for the tenth time. |
| 11 | একাদশ অধ্যায়ে উত্তর আছে। | The answer is in the 11th chapter. |
| 12 | ১২তম পাঠ শেষ হলো। | The twelfth lesson ended. |
| 13 | প্রথম ও তৃতীয় বই দুটো নাও। | Take the first and third books. |
| 14 | ২১তম বারেও সে হাসল। | He smiled on the 21st time too. |
| 15 | দ্বিতীয়টি আমার, প্রথমটি তোমার। | The second one is mine, the first one is yours. |

Notes:

- Pair 13 keeps rank order; the gate compares multisets, so a
  reordered rendering still passes, a changed rank does not.
- Pair 15 exercises the টি tail after a Bangla word ordinal.
- No pair uses a cardinal where the other side has an ordinal:
  that shape flags REVIEW by design, it is not taught here.
