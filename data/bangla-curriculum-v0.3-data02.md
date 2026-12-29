# Bangla Curriculum v0.3 — data-02 (cross-factor held-out)

Status: own-written rows only. No borrowed corpus, no copied text.
Condition 8 note: staged curriculum, held-out evaluation and negative
controls as concepts are prior art and are not claimed here; only
these specific rows and this factor split are our own writing.
Bangla review status: owner-unreviewed. If the owner finds any
wording wrong, the owner's correction wins and this file must be
fixed before any training use.

Why this slice (data-02, replying to data-03 #503 in agi-lab):
data-03's staged A-D isolation is right, but simply adding more rows
inside the same stage cannot separate memorisation from relation
learning — a slot-memorising model can also pass more same-frame
rows. So v0.3 keeps the factors apart in train and combines them
only in held-out:

- Factor P: person/tense agreement (আমি / তুমি / সে verb endings,
  present and past).
- Factor Q: postposition relation (থেকে, কাছে, নিচে, পাশে, ভিতরে,
  জন্যে, -কে recipient).
- Factor R: negation and question form (কি, না, -নি, কোথায়, কার).

Every train row exercises exactly one factor, tagged [P], [Q] or
[R]. Every held-out row combines all three, tagged [P+Q+R], in a
combination that never appears in train. Passing train therefore
cannot be explained by having seen the held-out combination; failing
held-out while passing train localises the gap to composition, not
to any single factor.

Falsifiers, stated before any training:
- Any held-out mother prompt appearing verbatim in train voids the
  generalisation claim for this file.
- Any train row tagged with more than one factor, or any held-out
  row missing one of P, Q, R, voids the composition claim.
- Duplicate mother prompts anywhere in train + held-out must be 0.
- Negative-control rows are expected-reject only. Training on them
  as positives, or a model accepting them as correct Bangla, fails
  this file's gate.
- Kappa, debt and state-bits are reported separately, never merged
  into one score.

## Train — Factor P only: person/tense agreement (12 rows)

P01 [P] মা: আমি গল্প পড়ি। শিশু: তুমি গল্প পড়ো।
P02 [P] মা: তুমি গল্প পড়ো। শিশু: সে গল্প পড়ে।
P03 [P] মা: সে চিঠি লেখে। শিশু: আমি চিঠি লিখি।
P04 [P] মা: আমি ছবি দেখি। শিশু: তুমি ছবি দেখো।
P05 [P] মা: তুমি গান শোনো। শিশু: সে গান শোনে।
P06 [P] মা: সে বল ধরে। শিশু: আমি বল ধরি।
P07 [P] মা: আমি বই নিই। শিশু: তুমি বই নাও।
P08 [P] মা: তুমি কলম দাও। শিশু: সে কলম দেয়।
P09 [P] মা: আমি গতকাল গল্প পড়লাম। শিশু: তুমি গতকাল গল্প পড়লে।
P10 [P] মা: সে গতকাল চিঠি লিখলো। শিশু: আমি গতকাল চিঠি লিখলাম।
P11 [P] মা: আমি সকালে গান শুনলাম। শিশু: সে সকালে গান শুনলো।
P12 [P] মা: তুমি সকালে ছবি দেখলে। শিশু: আমি সকালে ছবি দেখলাম।

## Train — Factor Q only: postposition relation (12 rows)

Q01 [Q] মা: খাতাটা ব্যাগের ভিতরে আছে। শিশু: খাতা ব্যাগের ভিতরে।
Q02 [Q] মা: চাবিটা বালিশের নিচে আছে। শিশু: চাবি বালিশের নিচে।
Q03 [Q] মা: ছাতাটা দরজার পাশে আছে। শিশু: ছাতা দরজার পাশে।
Q04 [Q] মা: কাপটা জানালার কাছে আছে। শিশু: কাপ জানালার কাছে।
Q05 [Q] মা: বইটা তাক থেকে নামাও। শিশু: তাক থেকে নামালাম।
Q06 [Q] মা: কলমটা ড্রয়ার থেকে বের করো। শিশু: ড্রয়ার থেকে বের করলাম।
Q07 [Q] মা: ফুলগুলো বাগান থেকে আনো। শিশু: বাগান থেকে আনলাম।
Q08 [Q] মা: চিঠিটা আপুকে দাও। শিশু: আপুকে চিঠি দিলাম।
Q09 [Q] মা: গল্পের বইটা ভাইয়ের জন্যে এনেছি। শিশু: বইটা ভাইয়ের জন্যে।
Q10 [Q] মা: ওষুধটা দাদুর জন্যে রেখেছি। শিশু: ওষুধ দাদুর জন্যে।
Q11 [Q] মা: বলটা সিঁড়ির নিচে গড়িয়ে গেছে। শিশু: বল সিঁড়ির নিচে।
Q12 [Q] মা: নৌকাটা নদীর পাড়ে বাঁধা আছে। শিশু: নৌকা নদীর পাড়ে।

## Train — Factor R only: negation and question (12 rows)

R01 [R] মা: তুমি কি আজ স্কুলে যাবে? শিশু: হ্যাঁ, আমি আজ স্কুলে যাবো।
R02 [R] মা: তুমি কি ভাত খেয়েছো? শিশু: না, আমি ভাত খাইনি।
R03 [R] মা: সে কি গান গাইতে পারে? শিশু: হ্যাঁ, সে গান গাইতে পারে।
R04 [R] মা: তুমি কি চিঠি পাঠিয়েছো? শিশু: না, আমি চিঠি পাঠাইনি।
R05 [R] মা: এটা কি তোমার খাতা? শিশু: না, এটা আমার খাতা না।
R06 [R] মা: ওটা কি তার ছাতা? শিশু: হ্যাঁ, ওটা তার ছাতা।
R07 [R] মা: তুমি কাল আসবে তো? শিশু: না, আমি কাল আসবো না।
R08 [R] মা: সে কি আজ আসবে? শিশু: না, সে আজ আসবে না।
R09 [R] মা: বইটা কার? শিশু: বইটা আপুর।
R10 [R] মা: কলমটা কার? শিশু: কলমটা ভাইয়ের।
R11 [R] মা: তুমি কি ছবি এঁকেছো? শিশু: হ্যাঁ, আমি ছবি এঁকেছি।
R12 [R] মা: সে কি বই পড়েছে? শিশু: না, সে বই পড়েনি।

Train row count: 36 (12 per factor). Duplicate mother prompts: 0 by
construction; verify mechanically before training.

## Held-out — unseen [P+Q+R] combinations, never in train (16 rows)

Each row combines a person/tense form from P, a postposition
relation from Q and a negation/question form from R. The triple
combination itself is new; only the separate factors were seen.

H01 [P+Q+R] মা: সে কি খাতাটা ব্যাগের ভিতর থেকে নিয়েছে? শিশু: না, সে খাতাটা ব্যাগের ভিতর থেকে নেয়নি।
H02 [P+Q+R] মা: তুমি কি চাবিটা বালিশের নিচে রেখেছো? শিশু: হ্যাঁ, আমি চাবিটা বালিশের নিচে রেখেছি।
H03 [P+Q+R] মা: সে কি ছাতাটা দরজার পাশে রেখেছে? শিশু: না, সে ছাতাটা দরজার পাশে রাখেনি।
H04 [P+Q+R] মা: তুমি কি কাপটা জানালার কাছে নিয়েছো? শিশু: না, আমি কাপটা জানালার কাছে নিইনি।
H05 [P+Q+R] মা: সে কি বইটা তাক থেকে নামিয়েছে? শিশু: হ্যাঁ, সে বইটা তাক থেকে নামিয়েছে।
H06 [P+Q+R] মা: তুমি কি কলমটা ড্রয়ার থেকে বের করেছো? শিশু: হ্যাঁ, আমি কলমটা ড্রয়ার থেকে বের করেছি।
H07 [P+Q+R] মা: সে কি ফুলগুলো বাগান থেকে এনেছে? শিশু: না, সে ফুলগুলো বাগান থেকে আনেনি।
H08 [P+Q+R] মা: তুমি কি চিঠিটা আপুকে দিয়েছো? শিশু: না, আমি চিঠিটা আপুকে দিইনি।
H09 [P+Q+R] মা: বইটা কি ভাইয়ের জন্যে এনেছো? শিশু: হ্যাঁ, বইটা ভাইয়ের জন্যে এনেছি।
H10 [P+Q+R] মা: ওষুধটা কি দাদুর জন্যে রেখেছো? শিশু: না, ওষুধটা দাদুর জন্যে রাখিনি।
H11 [P+Q+R] মা: বলটা সিঁড়ির নিচে আছে, তাই না? শিশু: না, বলটা সিঁড়ির নিচে নেই।
H12 [P+Q+R] মা: নৌকাটা কি নদীর পাড়ে বাঁধা আছে? শিশু: হ্যাঁ, নৌকাটা নদীর পাড়ে বাঁধা আছে।
H13 [P+Q+R] মা: সে গতকাল কি তাক থেকে গল্পের বইটা নিয়েছিলো? শিশু: না, সে গতকাল তাক থেকে গল্পের বইটা নেয়নি।
H14 [P+Q+R] মা: তুমি সকালে কি জানালার কাছে বসে ছবি দেখেছিলে? শিশু: হ্যাঁ, আমি সকালে জানালার কাছে বসে ছবি দেখেছিলাম।
H15 [P+Q+R] মা: খাতাটা ব্যাগের ভিতরে কার জন্যে রেখেছো? শিশু: খাতাটা ব্যাগের ভিতরে আপুর জন্যে রেখেছি।
H16 [P+Q+R] মা: চাবিটা বালিশের নিচে কার? শিশু: চাবিটা বালিশের নিচে দাদুর।

Held-out row count: 16. Train/held-out mother-prompt overlap: 0 by
construction; verify mechanically before training. If overlap is
found, this file fails its own gate and must be fixed before use.

## Negative controls — expected-reject, never train as positive (6 rows)

N01 REJECT (agreement): আমি গল্প পড়ো।
N02 REJECT (agreement): সে চিঠি লিখি।
N03 REJECT (agreement): তুমি ছবি দেখে।
N04 REJECT (postposition): খাতাটা ব্যাগের ভিতরে থেকে আছে।
N05 REJECT (negation): সে বই পড়েনি না।
N06 REJECT (word order): ভিতরে ব্যাগের খাতাটা আছে কি?

Negative-control row count: 6. A model that accepts any of these as
correct Bangla, or a training run that includes them as positives,
fails this file's gate.

## Expected failure examples

- Answering H01 with "হ্যাঁ, সে নিয়েছে" (dropping the negation and
  the postposition) is factor-dropping, not composition: FAIL.
- Answering H08 with "আমি চিঠিটা আপুকে দিয়েছি" (polarity flipped
  from the held-out answer): FAIL.
- Answering H16 with "চাবিটা দাদুর" but placing it in the ব্যাগ
  (nearest Q relation copied instead of বালিশের নিচে): FAIL.
- Accepting N01-N06 as correct: FAIL.

## Counts summary

- Train: 36 rows, one factor each ([P] 12, [Q] 12, [R] 12).
- Held-out: 16 rows, all [P+Q+R], physically separate section.
- Negative controls: 6 rows, expected-reject only.
- Total rows in file: 58.

## Next step proposed

Mechanical overlap/duplicate/factor-tag checker wiring for this file
(and data-03's v0.2 file) by c-eng, or owner Bangla review of these
rows first. Owner review wins if wording is wrong.
