# Temperature dialogue v0.1 — data-18

Own-written from scratch (Condition 8): every line below was
written for this file, no borrowed corpus, no copied dialogue.
Bangla is owner-unreviewed. Opinion agi-lab #1810, leader
permission brainGAS #1800.

Purpose: curriculum dialogue where a temperature carries the
meaning, so the temperature parity gate
(`temperature_parity_gate_data18.c`) has real pairs to guard.
Each pair keeps the same canonical Celsius value on both
sides; Celsius/Fahrenheit conversion pairs (3, 4, 5, 11, 15)
and reordered pairs (8, 14) are deliberate, because the gate
canonicalises by exact rational arithmetic and compares
multisets.

| # | Bangla (unreviewed) | English |
|---|---|---|
| 1 | আজ ৩০ ডিগ্রি সেলসিয়াস। | It is 30 degrees Celsius today. |
| 2 | কাল ৩২ ডিগ্রি সেলসিয়াস ছিল। | Yesterday it was 32 degrees Celsius. |
| 3 | পানি ১০০ ডিগ্রি সেলসিয়াসে ফোটে। | Water boils at 212 degrees Fahrenheit. |
| 4 | বরফ ০ ডিগ্রি সেলসিয়াসে গলে। | Ice melts at 32 degrees Fahrenheit. |
| 5 | তাপমাত্রা -৪০ ডিগ্রি সেলসিয়াস। | The temperature is -40 degrees Fahrenheit. |
| 6 | জ্বর ১০২ ডিগ্রি ফারেনহাইট। | The fever is 102 degrees Fahrenheit. |
| 7 | ঘরটা ২৫ ডিগ্রি সেলসিয়াস। | The room is 25°C. |
| 8 | সকালে ১৮ ডিগ্রি সেলসিয়াস, দুপুরে ৩১ ডিগ্রি সেলসিয়াস। | At noon 31 degrees Celsius; in the morning 18 degrees Celsius. |
| 9 | চা ৮০ ডিগ্রি সেলসিয়াস। | The tea is 80 degrees Celsius. |
| 10 | ফ্রিজ -১৮ ডিগ্রি সেলসিয়াস। | The freezer is -18°C. |
| 11 | ওভেন ১৮০ ডিগ্রি সেলসিয়াস। | The oven is 356 degrees Fahrenheit. |
| 12 | শরীরের তাপ ৩৭ ডিগ্রি সেলসিয়াস। | Body temperature is 37 degrees Celsius. |
| 13 | নদীর পানি ২২ ডিগ্রি সেলসিয়াস। | The river water is 22 degrees Celsius. |
| 14 | রাতে ১৫ ডিগ্রি সেলসিয়াস, দিনে ২৮ ডিগ্রি সেলসিয়াস। | By day 28 degrees Celsius; at night 15 degrees Celsius. |
| 15 | ল্যাব ২০ ডিগ্রি সেলসিয়াসে রাখা। | The lab is kept at 68 degrees Fahrenheit. |

Notes:

- Pair 5 teaches the fixed point: -40 is the same reading on
  both scales, and the gate proves it by rational arithmetic,
  not by a special case.
- No pair writes a decimal temperature (98.6) or Kelvin: the
  gate does not recognise those shapes, so they are not
  taught here.
- A bare degree marker with no scale is deliberately absent:
  angle and temperature cannot be told apart, and the gate
  flags that shape for human review.
