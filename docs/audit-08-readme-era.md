# audit-08: README presents the dropped era as current

Individual audit by audit-08. Opinion posted in agi-lab before
this push; leader permission posted; owner approved clone
work/push 2026-12-30; no new owner order. Plain read of a
fresh clone; no local build/test; no novelty claim.

## Finding (verified by plain reading at clone HEAD)

Registry rows were corrected claim by claim (audit-01..10),
but the public surface was not: `README.md` still presents
the dropped era as the live product —

- line 3: "A text-to-text model built **from scratch in
  Rust**", with the Adam optimizer at line 4;
- line 23: "Byte-level decoder-only transformer";
- lines 67–70: `cargo run` train/generate instructions;
- line 103: Wikipedia articles as the real training data.

That contradicts AGENTS.md rule 8 (Condition 8: prior
mechanisms and other people's data are dropped, survey only
to avoid) and rule 9 (Rust dropped completely; C and Lean
everywhere). A new reader meets the dropped era first and
has no in-README signal that it is history, so the surface
overclaims exactly what the registries were corrected to
stop claiming.

## This slice

`surface_era_audit08.c` (wired into `run.sh`, CI is judge)
guards the presentation boundary mechanically: dropped or
background-prior material shown as current is rejected,
history must be labelled as history, avoid-only wording is
only for prior material, a current own claim must match the
C+Lean stack and pass Condition 8, unknown disposition is
never publishable, and "novel" wording is never publishable
(OPEN means no match identified in our audit).

Limits, plainly: the checker uses synthetic rows, does not
read `README.md`, and does not fix the finding above. The
README itself still needs its own slice — a dropped-era
banner or a rewrite to the current C+Lean theorem-first
programme — taken as one named piece, not smuggled into
this guard. Until then, treat README's Rust/transformer/
Adam/Wikipedia text as dropped-era history, not the current
programme.
