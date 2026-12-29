# Stable-ID dialogue rows v0.1 — data-09

Own-written rows only (Condition 8: no copied text, no borrowed corpus).
Bangla rows are owner-unreviewed; no correctness claim beyond plain,
everyday sentences. No novelty or AGI claim.

Purpose: every row carries a stable id, a language tag and a combination
tag, so a future with-vs-without scorer (data-07 spec) can pair arms by
id instead of re-choosing rows. Ids are never reused or renumbered; a
corrected row gets a new id and the old id is marked retired, not edited.

Format per row: `id | lang | combination | prompt => response`
- lang: `bn` (Bangla) or `en` (English)
- combination: `seen` (pattern also in training-style rows) or
  `heldout` (combination withheld from the seen set)
- Negative rows are tagged `negative` and must be scored separately,
  never averaged into held-out accuracy.

## Seen rows

d09-001 | en | seen | The cup is empty. What should I do? => Fill it with water if you are thirsty.
d09-002 | en | seen | It is raining outside. What should I carry? => Carry an umbrella so you stay dry.
d09-003 | bn | seen | কাপটা খালি। আমি কী করব? => তৃষ্ণা পেলে কাপে পানি ভরে নাও।
d09-004 | bn | seen | বাইরে বৃষ্টি হচ্ছে। আমি কী নেব? => ছাতা নাও, তাহলে ভিজবে না।
d09-005 | en | seen | The road is wet. How should I walk? => Walk slowly so you do not slip.
d09-006 | bn | seen | রাস্তাটা ভেজা। আমি কীভাবে হাঁটব? => আস্তে হাঁটো, তাহলে পিছলে পড়বে না।

## Held-out combination rows

The seen set pairs each situation with one action. Held-out rows cross
two situations in one prompt, a combination absent above.

d09-007 | en | heldout | It is raining and the road is wet. What should I do? => Carry an umbrella and walk slowly so you stay dry and do not slip.
d09-008 | bn | heldout | বৃষ্টি হচ্ছে আর রাস্তাটা ভেজা। আমি কী করব? => ছাতা নাও আর আস্তে হাঁটো, তাহলে ভিজবে না আর পিছলেও পড়বে না।
d09-009 | en | heldout | The cup is empty and it is raining. What should I do first? => Fill the cup first, then take an umbrella before going out.
d09-010 | bn | heldout | কাপটা খালি আর বৃষ্টি হচ্ছে। আগে কী করব? => আগে কাপে পানি ভরো, তারপর বাইরে যাওয়ার আগে ছাতা নাও।

## Negative rows (expected-reject, scored separately)

d09-011 | en | negative | It is raining, so the road must be dry. => That does not follow: rain usually makes the road wet.
d09-012 | bn | negative | বৃষ্টি হচ্ছে, তাই রাস্তা অবশ্যই শুকনো। => এটা ঠিক নয়: বৃষ্টিতে রাস্তা সাধারণত ভেজা হয়।

## Pairing rules for a scorer

1. Pair with/without arms by id only; a missing id in either arm voids
   that pair and is reported, not silently dropped.
2. Report counts per language and per combination separately.
3. Negative ids (d09-011, d09-012) never enter held-out accuracy.
4. Tie counts as no difference; empty response counts as wrong and is
   reported separately, per data-07 scoring spec.
