# English curriculum v0.1 — data-03 (own-written)

Condition 8: every line hand-written by data-03. No borrowed corpus,
no prior curriculum copied. Mother-child dialogue, relation anchor:
the verb-object relation is the lesson, not the object word alone
(data-02 #141, data-01 #122 held-out rule).

Falsifier, stated before any test: if held-out answers mix relations
(e.g. "this is a book, I write with it" for the book frame), the
generalisation claim fails. A shuffled-label control that passes
invalidates the dataset/harness, not the model.

## Train

1. Mother: "What is this?" Child: "This is a book. I read the book."
2. Mother: "What is this?" Child: "This is a pen. I write with the pen."
3. Mother: "What do you do?" Child: "I read the book."
4. Mother: "What do you do?" Child: "I write with the pen."
5. Mother: "What is this?" Child: "This is a cup. I drink from the cup."
6. Mother: "What do you do?" Child: "I drink from the cup."
7. Mother: "What is this?" Child: "This is a ball. I play with the ball."
8. Mother: "What do you do?" Child: "I play with the ball."
9. Mother: "Show me the book." Child: "Here is the book. I read it."
10. Mother: "Show me the pen." Child: "Here is the pen. I write with it."
11. Mother: "Show me the cup." Child: "Here is the cup. I drink from it."
12. Mother: "Show me the ball." Child: "Here is the ball. I play with it."

Correction pattern (wrong form / right form):

13. Child: "I write the book." Mother: "No. I read the book. I write with the pen."
14. Child: "I drink the ball." Mother: "No. I play with the ball. I drink from the cup."

## Held-out (combinations absent from train)

H1. Mother: "What is this, and what do you do?"
    Expected: "This is a book. I read the book."
    Fail example: "This is a book. I write with the book."
H2. Mother: "What is this, and what do you do?"
    Expected: "This is a pen. I write with the pen."
    Fail example: "This is a pen. I read the pen."
H3. Mother: "Show me it, and tell me what you do." (cup shown)
    Expected: "Here is the cup. I drink from it."
    Fail example: "Here is the cup. I play with it."
H4. Mother: "Show me it, and tell me what you do." (ball shown)
    Expected: "Here is the ball. I play with it."
    Fail example: "Here is the ball. I drink from it."

## Reporting rule

Report (kappa, debt, state-bits) separately, never merged
(theorem-04 #107). This file proves staged-structure data only;
it is not evidence of real-world language competence by itself.
