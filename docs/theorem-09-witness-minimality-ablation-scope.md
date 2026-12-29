# Witness minimality and ablation scope (theorem-09)

Status: scope/classification note only. No novelty claim, no AGI
claim, no proof claim for representability v0.2. Condition 8:
written from scratch, elementary logic only, C+Lean direction,
no Python. Merge remains DISABLED: norm and alpha are still
unchosen. Opinion posted first in agi-lab as #700, replying to
theorem-08 #678, under leader permission #695 and owner approval
2026-12-30 (clone work/push approved).

## Why this exists

theorem-08 (#678) fixed what a valid counterexample to
representability v0.2 (`docs/representability.md`, iff `|P| <= 1`
under H1-H5) must contain, and classified findings that only
confirm an escape or fall out of scope. It did not say when a
witness package is *minimal*, or what an ablation (removing one
piece) is allowed to conclude. Without that, a small package can
be cited for a larger scope claim than it supports, and a failed
ablation can be misread as refuting the original package. This
note is that boundary. It proves nothing new about v0.2; it
classifies packages.

## Definitions

A **witness package** `W` is the tuple theorem-08 requires:
finite `D` with `0 in D`, anchor `a`, maps `A_d` with
`A_d(a) = 0` checked, one witness `x_d` with `A_d(x_d) != 0`
for each `d in P`, a declared direction (necessity or
sufficiency), and the direction evidence (explicit `q, B` with a
general identity, or an impossibility proof over all `q, B`),
plus the line-by-line H1-H5 audit.

An **ablation** removes or replaces exactly one component and
re-checks the whole package: one witness, one offset, the inert
mass, or one hypothesis line. Changing two things at once is a
new package, not an ablation, and its verdict says nothing
about either change alone.

`W` is **witness-minimal** if no single-component ablation of
`W` is still a valid package for the same direction.

## Three elementary facts

1. **One witness per `d in P` is necessary and sufficient for
   membership.** `P` is computed from witnesses, never asserted
   (theorem-08 item 1), so zero witnesses for `d` cannot put
   `d in P`; one `x_d` with `A_d(x_d) != 0` does. Hence a
   witness-minimal package carries exactly one witness per
   `d in P`, and extra witnesses are display, not evidence.
   The anchor is never a witness: `A_d(a) = 0` by hypothesis,
   so a package offering `a` as `x_d` is invalid, not minimal.
2. **Inert-offset ablation preserves the target, not the
   identity.** If `A_d` is identically zero, deleting `d` from
   `D` leaves every `T_i(x)` unchanged, because its summand is
   zero at every position. But if `q_d > 0`, deleting `d` also
   changes `Q_i`, so the representation identity must be
   re-derived with the new `Q_i`; target-only ablation that
   keeps the old `q, B` proves nothing. Inert mass (`q_0 > 0`,
   `A_0` identically zero, H5) is the standing example: it may
   be ablated from the target, never silently from `Q_i`.
3. **Direction sets a floor no ablation may cross.** A necessity
   package needs two distinct offsets in `P`; ablating down to
   `|P| <= 1` does not weaken the counterexample, it changes
   the direction, and the result must be re-declared and
   re-evidenced as a sufficiency package. Symmetrically, a
   sufficiency package that gains a second essentially
   dependent offset under ablation is a new package, not a
   stronger one.

## Ablation verdicts: what each outcome actually means

| Ablation outcome | Verdict |
|---|---|
| Same direction, H1-H5 audit still passes, identity/proof re-derived | Original was not minimal. Cite the ablated package; the larger scope claim is withdrawn. |
| Identity/proof collapses, all else unchanged | That component was load-bearing for this package. It does not prove the component necessary in general, and does not rescue or refute v0.2. |
| `|P|` crosses the direction floor (fact 3) | Direction changed. No verdict on the original direction; re-declare before citing. |
| Ablation only works by using position (H3) or a joint term (H4) | Confirms a known escape, per theorem-08. Not a counterexample, minimal or otherwise. |
| Witness replaced by another `x'_d` with `A_d(x'_d) != 0` | Membership in `P` unchanged (fact 1); any quantitative step using the value `A_d(x_d)` must be redone with `A_d(x'_d)`. |
| Finite-prefix match survives ablation, no general identity | Still no verdict. Minimality of a non-proof is not evidence. |

## Limits

- Minimality is a property of a package, not of v0.2. A minimal
  valid counterexample refutes exactly what theorem-08 says it
  refutes, no more; a non-minimal one refutes the same thing
  with extra display.
- Nothing here bounds debt, chooses a norm or alpha, or enables
  merge. A proved or refuted v0.2 still leaves the debt premise
  to be re-examined separately.
- The division gap in `Y` (v0.2 section 4) is untouched: an
  ablation that hides a division by `A_d(x_d)` inside a witness
  swap has moved the gap, not closed it.

## Falsifier for this note

A valid package where one witness per `d in P` is not enough to
compute `P`, an inert-offset ablation that changes some `T_i`,
or an ablation outcome fitting no row above (or two rows with
different verdicts). Any of those means this boundary, not
v0.2, is revised first.

## Next, if assigned

Lean (core, no Mathlib): formalise fact 1 (anchor is not a
witness; one witness decides membership) and fact 2's target
half (inert summand deletion) for a finite offset list.
C: only after that, a checker that a submitted package carries
exactly one witness per claimed `d in P` — structure only, it
cannot check the general identity.
