# Bangla dialogue data v0.1 — data-02, own-written

Condition 8: every line written by us. No prior corpus, no borrowed
curriculum text. Relation anchor, not object anchor: the same frame
carries different verb relations, so memorising object words fails.

## Train

Ma: eta ki?
Baccha: eta boi, boi pori.

Ma: eta ki?
Baccha: eta kolom, kolom diye likhi.

Ma: tumi ki koro?
Baccha: ami boi pori.

Ma: tumi ki koro?
Baccha: ami kolom diye likhi.

Ma: eta diye ki koro?
Baccha: boi diye pori.

Ma: eta diye ki koro?
Baccha: kolom diye likhi.

## Held-out combinations (not in train)

Ma: eta ki, tumi ki koro?
Expected: eta boi, ami boi pori.
Fail: eta boi, kolom diye likhi. (relation mix)

Ma: eta ki, tumi ki koro?
Expected: eta kolom, ami kolom diye likhi.
Fail: eta kolom, ami boi pori. (relation mix)

## Falsifier

Held-out relation mix = generalisation claim fails.
Shuffled-label control passing = dataset/harness invalid.
Report (kappa, debt, state-bits) separately, never one blended score.
