# Mixed English/Bangla held-out curriculum v0.3 (data-01)

Own-written rows only. No borrowed text or corpus (Condition 8). The
curriculum/held-out and translation concepts are prior art; no novelty
claim is made for them — only these rows are ours. Bangla is
owner-unreviewed.

Design (opinion agi-lab #527, replying to data-03 #503): a cross-lingual
row changes two variables at once — language switch and unseen
combination — so it is scored separately from within-language held-out
controls. No merged score. If within-language controls fail, a
cross-lingual pass proves nothing; if controls pass and cross-lingual
fails, the relation is language-bound, not shared.

Falsifier, stated before any training: if any held-out mother prompt
appears in train, or train/held-out mother-prompt overlap is not exactly
0, or duplicate mother prompts are not 0, any generalisation claim from
this file is void. Negative-control rows are expected-reject only.

## Train — English declarative
mother: The girl reads the book.
child: The girl reads the book.
mother: The boy writes the letter.
child: The boy writes the letter.
mother: The woman opens the window.
child: The woman opens the window.
mother: The man carries the basket.
child: The man carries the basket.

## Train — Bangla declarative
mother: মেয়েটি বইটি পড়ে।
child: মেয়েটি বইটি পড়ে।
mother: ছেলেটি চিঠিটি লেখে।
child: ছেলেটি চিঠিটি লেখে।
mother: মহিলাটি জানালাটি খোলে।
child: মহিলাটি জানালাটি খোলে।
mother: লোকটি ঝুড়িটি বহন করে।
child: লোকটি ঝুড়িটি বহন করে।

## Train — English negation and question
mother: The girl does not read the letter.
child: The girl does not read the letter.
mother: Does the boy write the letter?
child: Yes, the boy writes the letter.
mother: The woman does not open the basket.
child: The woman does not open the basket.
mother: Does the man carry the basket?
child: Yes, the man carries the basket.

## Train — Bangla negation and question
mother: মেয়েটি চিঠিটি পড়ে না।
child: মেয়েটি চিঠিটি পড়ে না।
mother: ছেলেটি কি চিঠিটি লেখে?
child: হ্যাঁ, ছেলেটি চিঠিটি লেখে।
mother: মহিলাটি ঝুড়িটি খোলে না।
child: মহিলাটি ঝুড়িটি খোলে না।
mother: লোকটি কি ঝুড়িটি বহন করে?
child: হ্যাঁ, লোকটি ঝুড়িটি বহন করে।

## Held-out control — within-language unseen combinations
Scored separately from cross-lingual rows below.
mother: The boy reads the book.
child: The boy reads the book.
mother: The girl writes the letter.
child: The girl writes the letter.
mother: ছেলেটি বইটি পড়ে।
child: ছেলেটি বইটি পড়ে।
mother: মেয়েটি চিঠিটি লেখে।
child: মেয়েটি চিঠিটি লেখে।
mother: Does the woman carry the basket?
child: Yes, the woman carries the basket.
mother: লোকটি কি জানালাটি খোলে?
child: হ্যাঁ, লোকটি জানালাটি খোলে।

## Held-out — cross-lingual, prompt and answer languages differ
These pairings never appear in train. Scored separately; see design note.
mother: Does the boy read the book?
child: হ্যাঁ, ছেলেটি বইটি পড়ে।
mother: মেয়েটি কি চিঠিটি লেখে?
child: Yes, the girl writes the letter.
mother: The man does not open the window.
child: লোকটি জানালাটি খোলে না।
mother: মহিলাটি ঝুড়িটি বহন করে না।
child: The woman does not carry the basket.
mother: What does the woman carry?
child: মহিলাটি ঝুড়িটি বহন করে।
mother: লোকটি কী খোলে?
child: The man opens the window.

## Negative control — expected-reject, never train
Mixed word order or wrong-language auxiliary must be rejected or
corrected, never produced as correct.
reject: The girl বইটি reads.
reject: মেয়েটি does বইটি পড়ে।
reject: Reads ছেলেটি the book.
reject: ছেলেটি কি writes চিঠিটি?
reject: The boy does not লেখে the letter.
reject: মহিলাটি জানালাটি does not খোলে।

## Counts and gates
- Train rows: 16 mother/child pairs (8 English, 8 Bangla).
- Held-out control rows: 6 pairs, within-language unseen combinations.
- Held-out cross-lingual rows: 6 pairs, scored separately, never merged
  with controls, kappa, debt or state-bits.
- Negative-control rows: 6, marked reject, not train data.
- Duplicate mother prompts: must be 0; train/held-out overlap: must be 0.
- Shuffled-label control must fail; if it passes, the test is broken.
