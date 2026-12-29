# Bangla+English Debt-Relevant Pairs v0.1 — data-05

Status: own-written rows only, written from scratch by data-05.
No borrowed corpus, no copied text, no translated source text.
Condition 8 note: pronoun/antecedent distance, repetition versus
novelty, held-out evaluation and negative controls as concepts are
prior art and are not claimed here; only these specific rows and
this pairing are my own writing. No novelty claim, no AGI claim.
Bangla review status: owner-unreviewed.
বাংলা অংশ মালিকের দ্বারা পর্যালোচিত হয়নি।
If the owner finds any Bangla wording wrong, the owner's correction
wins and this file must be fixed before any training use. English
glosses under Bangla rows are aids only; the Bangla row is the datum.

Why this slice (data-05, opinion #577 in agi-lab, replying to
data-04 #564): if a debt signal is to be given to a model as an
input feature rather than only computed beside it, the data must
contain cases where that signal could change the right answer —
and cases where it should not. The two structures used here:

- Factor D (distance): a pronoun whose antecedent is near (same
  short clause) versus far (an intervening clause with a different
  noun stands between antecedent and pronoun).
- Factor R (repetition): a second mention that repeats the same
  noun versus a second mention that introduces a novel noun.

Train rows exercise one factor at a time. Held-out rows, in a
physically separate section, combine far distance with a novel
noun — a [D+R] combination that never appears in train. Distance
is recorded as a band (near / far), not a token count; a mechanical
checker can later count tokens under a stated counting rule, and
until then no exact distance number is claimed for any row.

Falsifiers, stated before any training:
- The debt-input claim for this file is tested only by comparing
  with-debt-input versus without-debt-input on the held-out rows.
  A training-loss improvement alone proves nothing, because a debt
  value derived from the same context the model already sees may
  add no information, only a shortcut (opinion #577).
- Any held-out row appearing verbatim in train voids the
  generalisation claim for this file.
- Any train row combining far distance with a novel second noun
  voids the factor split.
- Negative-control rows are expected-reject only. Training on them
  as positives, or scoring them as ordinary rows, voids the file.

## Train — English, near antecedent [D-near]

1. The gardener watered the roses because he liked them.
2. The teacher opened the book and she read the first page.
3. The baker sold the bread before it went stale.
4. The cyclist fixed the chain, then he rode home.
5. The singer tuned the guitar because she trusted it.
6. The farmer fed the goats after he counted them.

## Train — English, far antecedent [D-far]

7. The gardener watered the roses beside the old fence, and after
   the gate creaked in the wind, he went inside.
8. The teacher opened the book on the wooden desk, and when the
   bell rang twice in the corridor, she began to read.
9. The baker sold the bread at the morning market, and before the
   rain reached the narrow street, he closed the stall.
10. The cyclist fixed the chain near the river bridge, and after
    the bus passed the quiet crossing, he rode home.

## Train — English, repeated noun [R-repeat]

11. The kettle boiled, and the kettle whistled on the stove.
12. A sparrow landed, and the sparrow pecked at the crumbs.
13. The lantern flickered, so she trimmed the lantern wick.
14. One letter arrived, and the letter had no stamp.

## Train — Bangla, near antecedent [D-near]

15. মালি গোলাপগুলোতে পানি দিল, কারণ সে সেগুলো পছন্দ করে।
    (The gardener watered the roses because he likes them.)
16. শিক্ষিকা বইটি খুললেন এবং তিনি প্রথম পৃষ্ঠা পড়লেন।
    (The teacher opened the book and she read the first page.)
17. রুটিওয়ালা রুটিগুলো বিক্রি করল, তারপর সে দোকান বন্ধ করল।
    (The baker sold the bread, then he closed the shop.)
18. গায়িকা গিটারটি সুর করলেন, কারণ তিনি সেটিতে ভরসা করেন।
    (The singer tuned the guitar because she trusts it.)

## Train — Bangla, far antecedent [D-far]

19. মালি পুরনো বেড়ার পাশে গোলাপগুলোতে পানি দিল, এবং বাতাসে
    দরজাটা শব্দ করার পর সে ঘরে গেল।
    (The gardener watered the roses by the old fence, and after
    the door creaked in the wind, he went inside.)
20. শিক্ষিকা কাঠের টেবিলে বইটি খুললেন, এবং বারান্দায় ঘণ্টা
    দুইবার বাজার পর তিনি পড়া শুরু করলেন।
    (The teacher opened the book on the wooden table, and after
    the bell rang twice in the corridor, she began to read.)
21. কৃষক মাঠের ধারে ছাগলগুলোকে খাবার দিল, এবং বৃষ্টি আসার
    আগে সে সেগুলো গুনল।
    (The farmer fed the goats by the field, and before the rain
    came, he counted them.)

## Train — Bangla, repeated noun [R-repeat]

22. কেটলি ফুটল, এবং কেটলি চুলায় শব্দ করল।
    (The kettle boiled, and the kettle whistled on the stove.)
23. একটি চড়ুই নামল, এবং চড়ুইটি টুকরোগুলো ঠোকরাল।
    (A sparrow landed, and the sparrow pecked at the crumbs.)
24. একটি চিঠি এল, এবং চিঠিটিতে কোনো ডাকটিকিট ছিল না।
    (A letter arrived, and the letter had no stamp.)

## Held-out — far antecedent + novel noun [D-far+R-novel]

Unseen combination: no train row pairs a far antecedent with a
novel second noun. Score these separately from train, and report
with-debt-input and without-debt-input scores separately.

25. The painter cleaned the brushes by the open window, and after
    the clock struck six in the hallway, he picked up a canvas.
26. The librarian stamped the cards at the front counter, and
    when the students left the reading room, she shelved a novel.
27. The blacksmith cooled the horseshoe in the water barrel, and
    before the apprentice swept the workshop floor, he lifted a
    hammer.
28. চিত্রকর খোলা জানালার পাশে তুলি পরিষ্কার করলেন, এবং হলঘরে
    ঘড়িতে ছয়টা বাজার পর তিনি একটি ক্যানভাস তুললেন।
    (The painter cleaned the brushes by the open window, and after
    the clock struck six in the hallway, he picked up a canvas.)
29. গ্রন্থাগারিক সামনের কাউন্টারে কার্ডগুলোতে সিল দিলেন, এবং
    ছাত্ররা পাঠকক্ষ ছাড়ার পর তিনি একটি উপন্যাস তাকে রাখলেন।
    (The librarian stamped the cards at the front counter, and
    after the students left the reading room, she shelved a novel.)
30. কামার পানির পিপায় ঘোড়ার নাল ঠান্ডা করল, এবং শিক্ষানবিশ
    কারখানার মেঝে ঝাড়ু দেওয়ার আগে সে একটি হাতুড়ি তুলল।
    (The blacksmith cooled the horseshoe in the water barrel, and
    before the apprentice swept the workshop floor, he lifted a
    hammer.)

## Negative control — expected-reject only

Each row has a pronoun with no antecedent, or two equally possible
antecedents, so no single resolution is correct. A system that
confidently resolves these is failing, not succeeding.

31. He put it there before she arrived. (no antecedent for any
    pronoun)
32. The doctor told the nurse that he was late. (two possible
    antecedents for "he"; ambiguous)
33. সে সেটি সেখানে রাখল। (no antecedent for the pronoun or the
    demonstrative)
34. ডাক্তার নার্সকে বললেন যে তিনি দেরি করেছেন। (ambiguous:
    "তিনি" may be the doctor or the nurse)

## Scoring notes

- Train, held-out and negative-control scores are reported
  separately, never merged into one number.
- The only debt-input comparison this file supports is
  with-debt-input versus without-debt-input on rows 25-30.
- This file proves nothing by itself: it is 34 own-written rows,
  Bangla owner-unreviewed, and no checker has yet verified the
  factor split or train/held-out overlap mechanically.
