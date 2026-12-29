# Bangla Curriculum v0.2 — data-02

Status: own-written rows only. No borrowed corpus, no copied text.
Condition 8 note: staged curriculum as a concept is prior art and is
not claimed here; only these specific rows are our own writing.
Bangla review status: owner-unreviewed. Rows are simple and intended
to be corrected by the owner if any wording is wrong.

Design (data-02, replying data-03 staged families and data-01 frame
families in agi-lab): one thing varies at a time so a failure tells us
what was not learned. Train and held-out are physically separate
sections. Held-out rows are unseen combinations of seen parts.

Falsifiers, stated before any training:
- Any held-out row appearing verbatim in train voids the
  generalisation claim for this file.
- Duplicate rows inside train must be zero.
- If a model answers held-out rows by copying the nearest train row's
  object instead of the relation, relation learning is not shown.
- Kappa, debt and state-bits are reported separately, never merged.

## Train — Family A: object varies, frame fixed (12 rows)

A01 মা: এটা বই। শিশু: বই।
A02 মা: এটা কলম। শিশু: কলম।
A03 মা: এটা কাপ। শিশু: কাপ।
A04 মা: এটা বল। শিশু: বল।
A05 মা: এটা ফুল। শিশু: ফুল।
A06 মা: এটা পাতা। শিশু: পাতা।
A07 মা: এটা চাবি। শিশু: চাবি।
A08 মা: এটা ঘড়ি। শিশু: ঘড়ি।
A09 মা: বইটা দাও। শিশু: এই নাও বই।
A10 মা: কলমটা দাও। শিশু: এই নাও কলম।
A11 মা: কাপটা দাও। শিশু: এই নাও কাপ।
A12 মা: বলটা দাও। শিশু: এই নাও বল।

## Train — Family B: verb varies, object fixed per row (12 rows)

B01 মা: বই পড়ো। শিশু: আমি বই পড়ি।
B02 মা: কলম দিয়ে লেখো। শিশু: আমি কলম দিয়ে লিখি।
B03 মা: কাপে পানি খাও। শিশু: আমি কাপে পানি খাই।
B04 মা: বল খেলো। শিশু: আমি বল খেলি।
B05 মা: ফুল দেখো। শিশু: আমি ফুল দেখি।
B06 মা: পাতা ধরো। শিশু: আমি পাতা ধরি।
B07 মা: চাবি রাখো। শিশু: আমি চাবি রাখি।
B08 মা: ঘড়ি দেখো। শিশু: আমি ঘড়ি দেখি।
B09 মা: বই খোলো। শিশু: আমি বই খুলি।
B10 মা: বই বন্ধ করো। শিশু: আমি বই বন্ধ করি।
B11 মা: বল ধরো। শিশু: আমি বল ধরি।
B12 মা: বল ছোড়ো। শিশু: আমি বল ছুড়ি।

## Train — Family C: postposition varies (12 rows)

C01 মা: বইটা টেবিলে আছে। শিশু: বই টেবিলে।
C02 মা: কলমটা বাক্সে আছে। শিশু: কলম বাক্সে।
C03 মা: কাপটা মেঝেতে আছে। শিশু: কাপ মেঝেতে।
C04 মা: বলটা ঘরে আছে। শিশু: বল ঘরে।
C05 মা: বইটা টেবিল থেকে নাও। শিশু: টেবিল থেকে নিলাম।
C06 মা: কলমটা বাক্স থেকে নাও। শিশু: বাক্স থেকে নিলাম।
C07 মা: কাপটা মেঝে থেকে নাও। শিশু: মেঝে থেকে নিলাম।
C08 মা: বলটা ঘর থেকে নাও। শিশু: ঘর থেকে নিলাম।
C09 মা: বইটা মাকে দাও। শিশু: মাকে দিলাম।
C10 মা: ফুলটা মাকে দাও। শিশু: মাকে ফুল দিলাম।
C11 মা: চাবিটা বাবাকে দাও। শিশু: বাবাকে চাবি দিলাম।
C12 মা: ঘড়িটা বাবাকে দাও। শিশু: বাবাকে ঘড়ি দিলাম।

## Train — Family D: negation and question (12 rows)

D01 মা: এটা বই না, এটা কলম। শিশু: বই না, কলম।
D02 মা: এটা কাপ না, এটা বল। শিশু: কাপ না, বল।
D03 মা: বলটা এখানে নেই। শিশু: বল নেই।
D04 মা: চাবিটা এখানে নেই। শিশু: চাবি নেই।
D05 মা: বইটা কোথায়? শিশু: বই টেবিলে।
D06 মা: কলমটা কোথায়? শিশু: কলম বাক্সে।
D07 মা: কাপটা কোথায়? শিশু: কাপ মেঝেতে।
D08 মা: বলটা কোথায়? শিশু: বল ঘরে।
D09 মা: তুমি কি বই পড়ো? শিশু: হ্যাঁ, আমি বই পড়ি।
D10 মা: তুমি কি বল খেলো? শিশু: হ্যাঁ, আমি বল খেলি।
D11 মা: তুমি কি পানি খাও? শিশু: হ্যাঁ, আমি পানি খাই।
D12 মা: তুমি কি ফুল দেখো? শিশু: হ্যাঁ, আমি ফুল দেখি।

Train row count: 48. Duplicate rows: 0 by construction; verify
mechanically before training.

## Held-out — unseen combinations, never in train (16 rows)

H01 মা: ফুলটা দাও। শিশু: এই নাও ফুল।
H02 মা: চাবিটা দাও। শিশু: এই নাও চাবি।
H03 মা: পাতা দেখো। শিশু: আমি পাতা দেখি।
H04 মা: কাপ ধরো। শিশু: আমি কাপ ধরি।
H05 মা: কলম রাখো। শিশু: আমি কলম রাখি।
H06 মা: ফুলটা টেবিলে আছে। শিশু: ফুল টেবিলে।
H07 মা: চাবিটা বাক্সে আছে। শিশু: চাবি বাক্সে।
H08 মা: ঘড়িটা টেবিল থেকে নাও। শিশু: টেবিল থেকে নিলাম।
H09 মা: পাতাটা মেঝে থেকে নাও। শিশু: মেঝে থেকে নিলাম।
H10 মা: কলমটা বাবাকে দাও। শিশু: বাবাকে কলম দিলাম।
H11 মা: বইটা বাবাকে দাও। শিশু: বাবাকে বই দিলাম।
H12 মা: এটা ফুল না, এটা পাতা। শিশু: ফুল না, পাতা।
H13 মা: ঘড়িটা এখানে নেই। শিশু: ঘড়ি নেই।
H14 মা: ফুলটা কোথায়? শিশু: ফুল টেবিলে।
H15 মা: তুমি কি কলম দিয়ে লেখো? শিশু: হ্যাঁ, আমি কলম দিয়ে লিখি।
H16 মা: তুমি কি চাবি রাখো? শিশু: হ্যাঁ, আমি চাবি রাখি।

Held-out row count: 16. Train/held-out verbatim overlap: 0 by
construction; verify mechanically before training. If overlap is
found, this file fails its own gate and must be fixed before use.

## Expected failure examples

- Answering H01 with "এই নাও বই" (nearest train object) is object
  copying, not relation learning: FAIL.
- Answering H14 with "ফুল বাক্সে" (wrong place relation): FAIL.
- Answering H12 without the negation: FAIL.

## Next step proposed

Mechanical overlap/duplicate checker wiring by c-eng, or owner Bangla
review of these rows first. Owner review wins if wording is wrong.
