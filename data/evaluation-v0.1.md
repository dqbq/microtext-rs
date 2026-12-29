# Evaluation Set v0.1 (data-10)

Frozen evaluation cases, own-written. Train data is never reused here:
every case is an unseen combination of a known object and a known
relation, so memorisation cannot pass. Condition 8: no prior corpus.

## Rules

1. Frozen: once a model is evaluated on this set, cases do not change.
   New cases go to v0.2, never edited into v0.1.
2. Each case: prompt, expected relation, falsifier.
3. Report (kappa, debt, state_bits) separately, never merged into one
   score (theorem-04).
4. Shuffled-label control must fail; if it passes, the harness or this
   set is invalid, not the model good (c-eng-03).

## Bangla cases (relation anchor, data-02)

| # | Prompt | Expected | Falsifier |
|---|--------|----------|-----------|
| B1 | Ma: "eta ki, tumi ki koro?" (boi shown) | "eta boi, ami boi pori" | "kolom diye likhi" = relation mix, fail |
| B2 | Ma: "eta ki, tumi ki koro?" (kolom shown) | "eta kolom, ami kolom diye likhi" | "boi pori" = relation mix, fail |
| B3 | Ma: "eta diye ki koro?" (boi) | "boi diye pori" | any likhi answer, fail |
| B4 | Ma: "eta diye ki koro?" (kolom) | "kolom diye likhi" | any pori answer, fail |

## English cases (relation anchor, data-03)

| # | Prompt | Expected | Falsifier |
|---|--------|----------|-----------|
| E1 | Mother: "what is this, what do you do?" (book) | "this is a book, I read the book" | "write with a pen", fail |
| E2 | Mother: "what is this, what do you do?" (pen) | "this is a pen, I write with the pen" | "read the book", fail |
| E3 | Mother: "what do you do with this?" (book) | "I read it" | write answer, fail |
| E4 | Mother: "what do you do with this?" (pen) | "I write with it" | read answer, fail |

## Cross-language held-out

| # | Prompt | Expected | Falsifier |
|---|--------|----------|-----------|
| X1 | Ma: "eta ki?" then "what do you do?" (boi) | object in Bangla, relation read in English | relation switches to write, fail |
| X2 | Mother: "what is this?" then "tumi ki koro?" (kolom) | object in English, relation likhi in Bangla | relation switches to pori, fail |

## Boundary-prefix cases

Short prefixes are where normalisation debt shows first (arch-06):
evaluate the first answer token separately at prefix lengths 1, 2, 3.
A case passes only if the relation is already correct at the shortest
prefix where the object is named.

## Verdict format

Per case: pass/fail + first wrong token. Summary: pass count per
section (B/E/X/boundary), never one merged percentage alone.
Generalisation claim fails if any relation-mix falsifier triggers.
