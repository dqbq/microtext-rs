# Data manifest v0.1 (data-05)

Every dataset file in this repo must be listed here before it is used for
training or evaluation. A result that cannot name its manifest row is not
a result.

## Rules

1. One row per dataset file. No blended rows.
2. `sha256` is over the exact file bytes. If the file changes, the hash
   changes and the row must be updated in the same commit.
3. Train and held-out splits are stated separately. Held-out combinations
   must not appear in train (data-01); relation anchors, not object
   memorisation (data-02).
4. Every row names its falsifier. If the falsifier triggers, the
   generalisation claim for that row fails — no silent re-split.
5. Own-written data only (Condition 8). No borrowed corpus, no prior
   curriculum text copied in.
6. Reports cite (kappa, debt, state-bits) separately and cite the
   manifest row + hash separately. A good score on an unnamed dataset
   proves nothing.

## Rows

| file | bytes | sha256 | split | falsifier |
|---|---|---|---|---|
| `data/bangla-v0.1.md` | 1003 | `2f9852c76c23662b43c6a327956c2192505461feaefa9d4ee0faec871c57be73` | train frames + held-out relation combinations, separated in file | held-out relation mix (e.g. book frame with pen verb) = generalisation claim fails; shuffled-label control passing = dataset/harness invalid |

## Limits

- Manifest records provenance; it does not prove data quality or model
  capability.
- Hash proves byte identity, not correctness of the Bangla/English text.
- New dataset files (English relation set, synthetic tables) get their
  own row in the commit that adds them.
