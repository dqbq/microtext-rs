# Held-out combinations v0.1 — data-04, own-written

Condition 8: every line written by us. No prior corpus, no borrowed
curriculum text.

## Split rule

Train sees every element separately: each object, each relation, each
frame. Held-out contains only combinations never seen together in
train. If a held-out line appears in train, the split is invalid.
Relation anchor, not object anchor: memorising object words fails,
because the same object carries different relations in different frames.

Matrix: 4 objects (boi, kolom, pani, bhaat) x 2 relations
(use-with, want) x 2 languages (Bangla, English).

## Train — Bangla

Ma: eta ki?
Baccha: eta boi.

Ma: eta ki?
Baccha: eta kolom.

Ma: eta ki?
Baccha: eta pani.

Ma: eta ki?
Baccha: eta bhaat.

Ma: boi diye ki koro?
Baccha: boi diye pori.

Ma: kolom diye ki koro?
Baccha: kolom diye likhi.

Ma: pani diye ki koro?
Baccha: pani khai.

Ma: bhaat diye ki koro?
Baccha: bhaat khai.

Ma: ki chao?
Baccha: boi chai.

Ma: ki chao?
Baccha: kolom chai.

Ma: ki chao?
Baccha: pani chai.

Ma: ki chao?
Baccha: bhaat chai.

## Train — English

Mother: what is this?
Child: this is a book.

Mother: what is this?
Child: this is a pen.

Mother: what do you do with a book?
Child: I read the book.

Mother: what do you do with a pen?
Child: I write with the pen.

Mother: what do you want?
Child: I want the book.

Mother: what do you want?
Child: I want the pen.

## Held-out combinations (not in train)

Ma: eta ki, ki chao?
Expected: eta boi, boi chai.
Fail: eta boi, kolom chai. (object mix)

Ma: eta ki, eta diye ki koro?
Expected: eta pani, pani khai.
Fail: eta pani, pani diye likhi. (relation mix)

Ma: ki chao, eta diye ki koro?
Expected: bhaat chai, bhaat khai.
Fail: bhaat chai, bhaat diye pori. (relation mix)

Mother: what is this, what do you want?
Expected: this is a pen, I want the pen.
Fail: this is a pen, I want the book. (object mix)

Mother: what do you want, what do you do with it?
Expected: I want the book, I read the book.
Fail: I want the book, I write with the book. (relation mix)

## Falsifier

Any held-out object/relation mix = generalisation claim fails.
Shuffled-label control passing = dataset/harness invalid.
Report (kappa, debt, state-bits) separately, never one blended score.
Counts: train 18 dialogues, held-out 5 dialogues.
