# Bangla Curriculum v0.4 — data-04 (tense × aspect held-out)

Status: own-written rows only. No borrowed corpus, no copied text.
Condition 8 note: staged curriculum, held-out evaluation, tense,
aspect and negative controls as concepts are prior art and are not
claimed here; only these specific rows and this factor split are our
own writing. No novelty claim.
Bangla review status: owner-unreviewed. If the owner finds any
wording wrong, the owner's correction wins and this file must be
fixed before any training use. English glosses are aids only; the
Bangla row is the datum.

Why this slice (data-04, opinion #560 in agi-lab, replying to
data-01 #545 and taking up data-02 #542's proposed v0.4): v0.3
banded tense inside factor P with person agreement, so a model
passing v0.3 could have learned tense, aspect, or only agreement —
the file cannot separate them. v0.4 separates the two time factors:

- Factor T: tense anchoring in simple form only (present / past /
  future, with আজ / গতকাল / আগামীকাল anchors). No progressive
  or perfect ending appears in any [T] row.
- Factor A: aspect in present anchoring only (progressive -ছি/-ছো/
  -ছে and perfect -েছি/-েছো/-েছে, with এখন / এইমাত্র anchors).
  No past or future anchor appears in any [A] row.

Every train row exercises exactly one factor. Every held-out row,
in a physically separate section below, combines a non-present
tense anchor with an aspect form — past progressive, past perfect,
or future progressive — a [T+A] combination that never appears in
train. Passing train therefore cannot be explained by having seen
the held-out combination; failing held-out while passing train
localises the gap to tense×aspect composition.

Falsifiers, stated before any training:
- Any held-out mother prompt appearing verbatim in train voids the
  generalisation claim for this file.
- Any [T] row carrying a progressive/perfect ending, or any [A]
  row carrying a past/future anchor, voids the factor split.
- Duplicate mother prompts anywhere in train + held-out must be 0.
- Negative-control rows are expected-reject only. Training on them
  as positives, or a model accepting them as correct Bangla, fails
  this file's gate.
- Held-out sub-scores (past-progressive, past-perfect,
  future-progressive) are reported separately, never merged into
  one score — the same separate-score rule data-01 #545 applied to
  cross-lingual rows.

Overlap definition (checkable): a mother prompt is the exact text
between "মা: " and " শিশু:" on a row line. Extract those strings
from the two Train sections and from the Held-out section, sort,
and intersect. Stated result for this file as written:
train mother prompts 24, held-out mother prompts 16,
train/held-out mother-prompt overlap = 0, duplicate mother
prompts in train + held-out = 0. If a mechanical check finds
otherwise, this file fails its own gate and must be fixed before
use; the check proves structure only, never Bangla correctness.

## Train — Factor T only: tense anchoring, simple form (12 rows)

T01 [T] মা: আমি আজ বই পড়ি। শিশু: তুমি আজ বই পড়ো। (EN: I read a book today / you read a book today.)
T02 [T] মা: তুমি আজ চিঠি লেখো। শিশু: সে আজ চিঠি লেখে। (EN: you write a letter today / he writes a letter today.)
T03 [T] মা: সে আজ মাঠে খেলে। শিশু: আমি আজ মাঠে খেলি। (EN: he plays in the field today / I play in the field today.)
T04 [T] মা: আমি আজ গান গাই। শিশু: তুমি আজ গান গাও। (EN: I sing a song today / you sing a song today.)
T05 [T] মা: আমি গতকাল বই পড়লাম। শিশু: তুমি গতকাল বই পড়লে। (EN: I read a book yesterday / you read a book yesterday.)
T06 [T] মা: তুমি গতকাল চিঠি লিখলে। শিশু: সে গতকাল চিঠি লিখলো। (EN: you wrote a letter yesterday / he wrote a letter yesterday.)
T07 [T] মা: সে গতকাল মাঠে খেললো। শিশু: আমি গতকাল মাঠে খেললাম। (EN: he played in the field yesterday / I played in the field yesterday.)
T08 [T] মা: আমি গতকাল ছবি আঁকলাম। শিশু: সে গতকাল ছবি আঁকলো। (EN: I drew a picture yesterday / he drew a picture yesterday.)
T09 [T] মা: আমি আগামীকাল বই পড়বো। শিশু: তুমি আগামীকাল বই পড়বে। (EN: I will read a book tomorrow / you will read a book tomorrow.)
T10 [T] মা: তুমি আগামীকাল চিঠি লিখবে। শিশু: সে আগামীকাল চিঠি লিখবে। (EN: you will write a letter tomorrow / he will write a letter tomorrow.)
T11 [T] মা: সে আগামীকাল মাঠে খেলবে। শিশু: আমি আগামীকাল মাঠে খেলবো। (EN: he will play in the field tomorrow / I will play in the field tomorrow.)
T12 [T] মা: আমি আগামীকাল গান শুনবো। শিশু: তুমি আগামীকাল গান শুনবে। (EN: I will listen to a song tomorrow / you will listen to a song tomorrow.)

## Train — Factor A only: aspect, present anchoring (12 rows)

A01 [A] মা: আমি এখন বই পড়ছি। শিশু: তুমি এখন বই পড়ছো। (EN: I am reading a book now / you are reading a book now.)
A02 [A] মা: তুমি এখন চিঠি লিখছো। শিশু: সে এখন চিঠি লিখছে। (EN: you are writing a letter now / he is writing a letter now.)
A03 [A] মা: সে এখন মাঠে খেলছে। শিশু: আমি এখন মাঠে খেলছি। (EN: he is playing in the field now / I am playing in the field now.)
A04 [A] মা: আমি এখন গান গাইছি। শিশু: তুমি এখন গান গাইছো। (EN: I am singing a song now / you are singing a song now.)
A05 [A] মা: আমি এখন ছবি আঁকছি। শিশু: সে এখন ছবি আঁকছে। (EN: I am drawing a picture now / he is drawing a picture now.)
A06 [A] মা: তুমি এখন গান শুনছো। শিশু: আমি এখন গান শুনছি। (EN: you are listening to a song now / I am listening to a song now.)
A07 [A] মা: আমি এইমাত্র বইটা পড়েছি। শিশু: তুমি এইমাত্র বইটা পড়েছো। (EN: I have just read the book / you have just read the book.)
A08 [A] মা: তুমি এইমাত্র চিঠিটা লিখেছো। শিশু: সে এইমাত্র চিঠিটা লিখেছে। (EN: you have just written the letter / he has just written the letter.)
A09 [A] মা: সে এইমাত্র খেলা শেষ করেছে। শিশু: আমি এইমাত্র খেলা শেষ করেছি। (EN: he has just finished the game / I have just finished the game.)
A10 [A] মা: আমি এইমাত্র গানটা গেয়েছি। শিশু: তুমি এইমাত্র গানটা গেয়েছো। (EN: I have just sung the song / you have just sung the song.)
A11 [A] মা: আমি এইমাত্র ছবিটা এঁকেছি। শিশু: সে এইমাত্র ছবিটা এঁকেছে। (EN: I have just drawn the picture / he has just drawn the picture.)
A12 [A] মা: তুমি এইমাত্র গানটা শুনেছো। শিশু: আমি এইমাত্র গানটা শুনেছি। (EN: you have just listened to the song / I have just listened to the song.)

Train row count: 24 (12 per factor). Duplicate mother prompts: 0
by construction; verify mechanically before training.

## Held-out — unseen [T+A] combinations, never in train (16 rows)

Physically separate from train. Each row combines a non-present
tense anchor from T with an aspect form from A. Sub-scores stay
separate: H01-H08 past-progressive, H09-H12 past-perfect,
H13-H16 future-progressive.

H01 [T+A] মা: আমি গতকাল এই সময়ে বই পড়ছিলাম। শিশু: তুমি গতকাল এই সময়ে বই পড়ছিলে। (EN: I was reading a book at this time yesterday.)
H02 [T+A] মা: তুমি গতকাল এই সময়ে চিঠি লিখছিলে। শিশু: সে গতকাল এই সময়ে চিঠি লিখছিলো। (EN: you were writing a letter at this time yesterday.)
H03 [T+A] মা: সে গতকাল বিকেলে মাঠে খেলছিলো। শিশু: আমি গতকাল বিকেলে মাঠে খেলছিলাম। (EN: he was playing in the field yesterday afternoon.)
H04 [T+A] মা: আমি গতকাল সন্ধ্যায় গান গাইছিলাম। শিশু: তুমি গতকাল সন্ধ্যায় গান গাইছিলে। (EN: I was singing a song yesterday evening.)
H05 [T+A] মা: তুমি গতকাল সকালে ছবি আঁকছিলে। শিশু: সে গতকাল সকালে ছবি আঁকছিলো। (EN: you were drawing a picture yesterday morning.)
H06 [T+A] মা: সে গতকাল রাতে গান শুনছিলো। শিশু: আমি গতকাল রাতে গান শুনছিলাম। (EN: he was listening to a song last night.)
H07 [T+A] মা: আমি গত সপ্তাহে এই বইটা পড়ছিলাম। শিশু: তুমি গত সপ্তাহে এই বইটা পড়ছিলে। (EN: I was reading this book last week.)
H08 [T+A] মা: তুমি গত সপ্তাহে চিঠি লিখছিলে। শিশু: সে গত সপ্তাহে চিঠি লিখছিলো। (EN: you were writing a letter last week.)
H09 [T+A] মা: আমি আসার আগেই সে চিঠিটা লিখেছিলো। শিশু: তুমি আসার আগেই আমি চিঠিটা লিখেছিলাম। (EN: he had written the letter before I came.)
H10 [T+A] মা: তুমি ডাকার আগেই আমি বইটা পড়েছিলাম। শিশু: সে ডাকার আগেই তুমি বইটা পড়েছিলে। (EN: I had read the book before you called.)
H11 [T+A] মা: বৃষ্টি নামার আগেই সে খেলা শেষ করেছিলো। শিশু: বৃষ্টি নামার আগেই আমি খেলা শেষ করেছিলাম। (EN: he had finished the game before the rain came.)
H12 [T+A] মা: আমি ঘুমানোর আগেই তুমি গানটা শুনেছিলে। শিশু: তুমি ঘুমানোর আগেই সে গানটা শুনেছিলো। (EN: you had listened to the song before I slept.)
H13 [T+A] মা: আমি আগামীকাল এই সময়ে বই পড়তে থাকবো। শিশু: তুমি আগামীকাল এই সময়ে বই পড়তে থাকবে। (EN: I will be reading a book at this time tomorrow.)
H14 [T+A] মা: তুমি আগামীকাল এই সময়ে চিঠি লিখতে থাকবে। শিশু: সে আগামীকাল এই সময়ে চিঠি লিখতে থাকবে। (EN: you will be writing a letter at this time tomorrow.)
H15 [T+A] মা: সে আগামীকাল বিকেলে মাঠে খেলতে থাকবে। শিশু: আমি আগামীকাল বিকেলে মাঠে খেলতে থাকবো। (EN: he will be playing in the field tomorrow afternoon.)
H16 [T+A] মা: আমি আগামীকাল সন্ধ্যায় ছবি আঁকতে থাকবো। শিশু: তুমি আগামীকাল সন্ধ্যায় ছবি আঁকতে থাকবে। (EN: I will be drawing a picture tomorrow evening.)

Held-out row count: 16. Train/held-out mother-prompt overlap: 0
by construction, under the extraction rule stated above; verify
mechanically before training.

## Negative controls — expected-reject, never train as positive (6 rows)

N01 REJECT (agreement): সে এখন বই পড়ছি।
N02 REJECT (agreement): আমি এইমাত্র চিঠিটা লিখেছে।
N03 REJECT (tense-aspect form): আমি বই পড়ছিলাম হবে।
N04 REJECT (tense-aspect form): সে চিঠি লিখেছে ছিল।
N05 REJECT (tense-aspect form): তুমি গান গাইতে থাকছো।
N06 REJECT (anchor mismatch): সে আগামীকাল চিঠিটা লিখেছিলো।

Negative-control row count: 6. A model that accepts any of these
as correct Bangla, or a training run that includes them as
positives, fails this file's gate.

## Expected failure examples

- Answering H01 with the simple past "আমি গতকাল বই পড়লাম"
  (aspect dropped) is factor-dropping, not composition: FAIL.
- Answering H09 with the present perfect "সে চিঠিটা লিখেছে"
  (past anchor dropped): FAIL.
- Answering H13 with the simple future "আমি আগামীকাল বই পড়বো"
  (progressive dropped): FAIL.
- Accepting N01-N06 as correct: FAIL.

## Counts summary

- Train: 24 rows, one factor each ([T] 12, [A] 12).
- Held-out: 16 rows, all [T+A], physically separate section,
  three sub-scores kept apart (8 / 4 / 4).
- Negative controls: 6 rows, expected-reject only.
- Total rows in file: 46.
- Mother-prompt overlap train vs held-out: 0; duplicates: 0.

## Next step proposed

Wire this file into the mechanical overlap/factor-tag checker
(data-03's slice) so the overlap=0 claim is asserted in CI rather
than stated, or owner Bangla review of these rows first. Owner
review wins if wording is wrong.
