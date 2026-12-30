# Duration dialogue v0.1 — data-19

Own-written from scratch (Condition 8): every line below was
written for this file, no borrowed corpus, no copied dialogue.
Bangla is owner-unreviewed. Opinion agi-lab #1837, leader
permission brainGAS #1831.

Purpose: curriculum dialogue where an elapsed duration carries
the meaning, so the duration parity gate
(`duration_parity_gate_data19.c`) has real pairs to guard.
Each pair keeps the same canonical total seconds on both
sides; conversion pairs (2, 4, 5, 7, 9, 10, 11, 12, 14, 15),
compound pairs (3, 13) and the reordered pair (8) are
deliberate, because the gate sums canonical seconds instead
of matching surface units.

| # | Bangla (unreviewed) | English |
|---|---|---|
| 1 | আমি ৩০ মিনিট হাঁটলাম। | I walked for 30 minutes. |
| 2 | যাত্রা ২ ঘণ্টা লাগবে। | The trip will take 120 minutes. |
| 3 | কাজটা ১ ঘণ্টা ৩০ মিনিট লাগবে। | The work will take 90 minutes. |
| 4 | ছুটি ২ দিন। | The holiday is 48 hours. |
| 5 | কোর্সটা ১ সপ্তাহ চলবে। | The course will run for 7 days. |
| 6 | সে ৪৫ সেকেন্ডে শেষ করল। | He finished in 45 seconds. |
| 7 | বিরতি ৩ মিনিট। | The break is 180 seconds. |
| 8 | সকালে ২০ মিনিট, বিকেলে ৪০ মিনিট হাঁটলাম। | I walked 40 minutes in the afternoon and 20 minutes in the morning. |
| 9 | সফর ৫ দিনের। | The tour is 120 hours. |
| 10 | বিরতি ২ সপ্তাহ। | The break is 14 days. |
| 11 | মিটিং ১০ মিনিট চলল। | The meeting ran for 600 seconds. |
| 12 | সে ৮ ঘণ্টা ঘুমাল। | He slept for 480 minutes. |
| 13 | অপেক্ষা ৯০ মিনিট। | The wait is 1 hour 30 minutes. |
| 14 | বৃষ্টি ৩ দিন ধরে হচ্ছে। | It has been raining for 72 hours. |
| 15 | ৬০ সেকেন্ড অপেক্ষা করো। | Wait 1 minute. |

Notes:

- Pair 3 and pair 13 teach the same compound from both
  directions: 1 hour 30 minutes is 90 minutes, proved by the
  gate's canonical-second sum, not by a special case.
- No pair writes a decimal duration (1.5 hours), a spelled-out
  number (two hours), or months/years: the gate does not
  recognise those shapes, so they are not taught here.
- Clock times (৯:৩০, 9:30) are deliberately absent: that is
  data-15's territory, and this gate treats a colon-glued
  digit as part of a clock time, never a duration.
