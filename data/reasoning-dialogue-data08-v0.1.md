# Reasoning dialogue (counterfactual) v0.1 — data-08

Own-written Bangla + English dialogue. No borrowed corpus, no copied
curriculum text (Condition 8). Distinct from data-09's cause-relation
set: every item here has three steps — evidence, conclusion, and the
reversed case (what if it had not happened). Held-out items use new
objects/situations with the same structure, never in train.

Falsifier: if a held-out answer copies a train answer, skips the
evidence step, or fails the reversed case, the generalisation claim
for this set fails. Shuffled-label control must fail; if it passes,
the set/harness is invalid.

## Train

1. Ma: "Mati veja keno?"
   Baccha: "Brishti poreche, tai mati veja. Brishti na porle mati
   shukna thakto."
2. Ma: "Gachher pata nore keno?"
   Baccha: "Batas boiche, tai pata nore. Batas na thakle pata
   sthir thakto."
3. Ma: "Bati jole keno?"
   Baccha: "Switch on korechi, tai bati jole. Switch off korle
   bati nibhe jabe."
4. Mother: "Why is the cup empty?"
   Child: "I drank the water, so the cup is empty. If I had not
   drunk it, the cup would still be full."
5. Mother: "Why are your hands wet?"
   Child: "I washed them, so they are wet. If I dry them with a
   towel, they will not be wet."
6. Ma: "Pakhi ure jay keno?"
   Baccha: "Pakhi dana meleche, tai ure jay. Dana na melle pakhi
   matitei thakto."
7. Mother: "Why did the ball roll away?"
   Child: "I kicked it, so it rolled. If I had held it, it would
   have stayed."
8. Ma: "Khata bhore geche keno?"
   Baccha: "Onek likhechi, tai khata bhore geche. Na likhle khata
   khali thakto."

## Held-out (never in train)

H1. Ma: "Rasta pichhil keno?"
    Expected: evidence (tel/pani poreche) -> tai pichhil -> na
    porle pichhil hoto na. Answering "brishti poreche" from train
    item 1 without checking the situation = fail.
H2. Mother: "Why is the floor dusty?"
    Expected: evidence (nobody cleaned it) -> so dusty -> if
    cleaned, it would not be dusty.
H3. Ma: "Dori chhire gelo keno?"
    Expected: evidence (beshi tan poreche) -> tai chhire geche ->
    kom tan porle chhirto na.
H4. Mother: "Why did the ice melt?"
    Expected: evidence (it was warm) -> so it melted -> if it
    stayed cold, it would not melt.

## Scoring note

Report (kappa, debt, state-bits) separately for any run using this
set; never merge into one score. Split: train 8, held-out 4.
Manifest entry belongs to data-05/data-06 manifest files; this file
only states its own split and falsifier.
