# English curriculum v0.2 (data-01)

Own-written rows only. No borrowed text or corpus (Condition 8). The
curriculum/held-out concept itself is prior art; no novelty claim is made
for it — only these rows are ours.

Design (opinion agi-lab #439): verb x object unseen combinations alone are
not enough. Auxiliary, negation and question frames are separate families,
otherwise slot memorisation can pass without relation learning.

Falsifier, stated before any training: if any held-out row appears in the
train section, or train/held-out overlap is not exactly 0, any
generalisation claim from this file is void. Duplicate rows must be 0.
Negative-control rows are expected-reject only, never positive train rows.

## Train — declarative present
mother: The girl reads the book.
child: The girl reads the book.
mother: The boy writes the letter.
child: The boy writes the letter.
mother: The woman opens the window.
child: The woman opens the window.
mother: The man carries the basket.
child: The man carries the basket.

## Train — declarative past
mother: Yesterday the girl read the book.
child: Yesterday the girl read the book.
mother: Yesterday the boy wrote the letter.
child: Yesterday the boy wrote the letter.
mother: Yesterday the woman opened the window.
child: Yesterday the woman opened the window.
mother: Yesterday the man carried the basket.
child: Yesterday the man carried the basket.

## Train — declarative future
mother: Tomorrow the girl will read the book.
child: Tomorrow the girl will read the book.
mother: Tomorrow the boy will write the letter.
child: Tomorrow the boy will write the letter.
mother: Tomorrow the woman will open the window.
child: Tomorrow the woman will open the window.
mother: Tomorrow the man will carry the basket.
child: Tomorrow the man will carry the basket.

## Train — negation
mother: The girl does not read the letter.
child: The girl does not read the letter.
mother: The boy does not write the book.
child: The boy does not write the book.
mother: The woman does not open the basket.
child: The woman does not open the basket.
mother: The man does not carry the window.
child: The man does not carry the window.

## Train — yes/no question
mother: Does the girl read the book?
child: Yes, the girl reads the book.
mother: Does the boy write the letter?
child: Yes, the boy writes the letter.
mother: Does the woman open the window?
child: Yes, the woman opens the window.
mother: Does the man carry the basket?
child: Yes, the man carries the basket.

## Train — wh-question
mother: What does the girl read?
child: The girl reads the book.
mother: What does the boy write?
child: The boy writes the letter.
mother: What does the woman open?
child: The woman opens the window.
mother: What does the man carry?
child: The man carries the basket.

## Train — possession
mother: The book is the girl's.
child: The book is the girl's.
mother: The letter is the boy's.
child: The letter is the boy's.
mother: The window is the woman's.
child: The window is the woman's.
mother: The basket is the man's.
child: The basket is the man's.

## Train — comparison
mother: The basket is heavier than the book.
child: The basket is heavier than the book.
mother: The window is wider than the letter.
child: The window is wider than the letter.

## Held-out — unseen subject x verb x object combinations
Prompt is given; expected continuation is the child line. None of these
combinations appear in train.
mother: The boy reads the book.
child: The boy reads the book.
mother: The girl writes the letter.
child: The girl writes the letter.
mother: The man opens the window.
child: The man opens the window.
mother: The woman carries the basket.
child: The woman carries the basket.

## Held-out — unseen family x lexical combinations
mother: Does the boy read the book?
child: Yes, the boy reads the book.
mother: What does the girl write?
child: The girl writes the letter.
mother: Tomorrow the man will open the window.
child: Tomorrow the man will open the window.
mother: Yesterday the woman carried the basket.
child: Yesterday the woman carried the basket.
mother: The boy does not read the letter.
child: The boy does not read the letter.
mother: The letter is the girl's.
child: The letter is the girl's.

## Negative control — expected-reject, never train
These word-order/auxiliary errors must be rejected or corrected, never
produced as correct English. If a model produces them as its answer, the
frame-family claim fails.
reject: Reads the girl the book.
reject: The girl does reads the book.
reject: Yesterday the girl will read the book.
reject: Does the boy writes the letter?
reject: The book the girl reads is.
reject: Tomorrow the man carried the basket.

## Counts and gates
- Train rows: 30 mother/child pairs across 8 frame families.
- Held-out rows: 10 pairs, physically separated above.
- Negative-control rows: 6, marked reject, not train data.
- Duplicate mother prompts: 0 verified; child answers may repeat across frame families by design.
- Train/held-out overlap: must be 0, else claim void (falsifier above).
- Script purity: ASCII English only in dialogue rows.
- Report kappa, debt and state-bits separately; no merged score.
- Shuffled-label control must fail; if it passes, the test is broken.
