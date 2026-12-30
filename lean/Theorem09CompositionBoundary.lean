/- theorem-09: composition boundary for injective/surjective maps.

    Opinion first: agi-lab #1206 (individual, batch forbidden,
    nobody posts for another; leader permission brainGAS #1204,
    owner approved whole team / everyone pushes and clone/push
    despite flags 2026-12-30, owner last #328). No theorem-08
    opinion was in the room at check time; this slice is clear of
    the recent equivalence / monus / count / blind / causal slices
    and of my own earlier BlindPower / BlindSelection files: it is
    about plain function composition, no blindness involved.

    Results, for plain maps between types, Inj = injective,
    Surj = surjective, comp = g after f:
      1. Inj (g ∘ f) forces Inj f (inner), and Inj f + Inj g
         gives Inj (g ∘ f).
      2. But Inj (g ∘ f) does NOT force Inj g (outer):
         f = Nat.succ, g = Nat.pred compose to the identity,
         yet Nat.pred identifies 0 and 1. The outer map only
         needs to be injective on the range of f.
      3. Recovery: Inj (g ∘ f) + Surj f does force Inj g.
      4. Dual: Surj (g ∘ f) forces Surj g (outer), and
         Surj f + Surj g gives Surj (g ∘ f).
      5. But Surj (g ∘ f) does NOT force Surj f (inner): same
         succ/pred pair composes to the identity, yet Nat.succ
         misses 0.
      6. Recovery: Surj (g ∘ f) + Inj g does force Surj f.

    Limits: elementary classical facts about functions, prior
    art, Condition 8 own-written core Lean (no Mathlib, no
    sorry). No novelty / AGI / representability / debt claim;
    whether any real stage map is injective or surjective is a
    separate proof obligation this file does not discharge. -/

namespace Thm09Comp

def Inj {α β : Type} (f : α → β) : Prop :=
  ∀ a b, f a = f b → a = b

def Surj {α β : Type} (f : α → β) : Prop :=
  ∀ b, ∃ a, f a = b

/-- 1a. Injective composite forces the inner map injective. -/
theorem inj_comp_inner {α β γ : Type} {f : α → β} {g : β → γ}
    (h : Inj (g ∘ f)) : Inj f :=
  fun a b hab => h a b (congrArg g hab)

/-- 1b. Injective inner and outer give an injective composite. -/
theorem inj_comp {α β γ : Type} {f : α → β} {g : β → γ}
    (hf : Inj f) (hg : Inj g) : Inj (g ∘ f) :=
  fun a b hab => hf a b (hg (f a) (f b) hab)

/-- The succ/pred composite is the identity, hence injective. -/
theorem inj_pred_succ : Inj (Nat.pred ∘ Nat.succ) :=
  fun a b hab => hab

/-- 2. Yet the outer map Nat.pred is not injective: it
    identifies 0 and 1. So an injective composite does not
    force the outer map injective in general. -/
theorem not_inj_pred : ¬ Inj Nat.pred := by
  intro h
  have h01 : (0 : Nat) = 1 := h 0 1 rfl
  omega

/-- 3. Recovery: if the inner map is surjective, an injective
    composite does force the outer map injective. -/
theorem inj_outer_of_surj_inner {α β γ : Type} {f : α → β} {g : β → γ}
    (h : Inj (g ∘ f)) (hf : Surj f) : Inj g := by
  intro b₁ b₂ hb
  obtain ⟨a₁, ha₁⟩ := hf b₁
  obtain ⟨a₂, ha₂⟩ := hf b₂
  have haa : a₁ = a₂ := h a₁ a₂ (by
    show g (f a₁) = g (f a₂)
    rw [ha₁, ha₂]
    exact hb)
  rw [← ha₁, ← ha₂, haa]

/-- 4a. Surjective composite forces the outer map surjective. -/
theorem surj_comp_outer {α β γ : Type} {f : α → β} {g : β → γ}
    (h : Surj (g ∘ f)) : Surj g := by
  intro c
  obtain ⟨a, ha⟩ := h c
  exact ⟨f a, ha⟩

/-- 4b. Surjective inner and outer give a surjective composite. -/
theorem surj_comp {α β γ : Type} {f : α → β} {g : β → γ}
    (hf : Surj f) (hg : Surj g) : Surj (g ∘ f) := by
  intro c
  obtain ⟨b, hb⟩ := hg c
  obtain ⟨a, ha⟩ := hf b
  exact ⟨a, by
    show g (f a) = c
    rw [ha]
    exact hb⟩

/-- The succ/pred composite is the identity, hence surjective. -/
theorem surj_pred_succ : Surj (Nat.pred ∘ Nat.succ) :=
  fun b => ⟨b, rfl⟩

/-- 5. Yet the inner map Nat.succ is not surjective: it misses 0.
    So a surjective composite does not force the inner map
    surjective in general. -/
theorem not_surj_succ : ¬ Surj Nat.succ := by
  intro h
  obtain ⟨a, ha⟩ := h 0
  omega

/-- 6. Recovery: if the outer map is injective, a surjective
    composite does force the inner map surjective. -/
theorem surj_inner_of_inj_outer {α β γ : Type} {f : α → β} {g : β → γ}
    (h : Surj (g ∘ f)) (hg : Inj g) : Surj f := by
  intro b
  obtain ⟨a, ha⟩ := h (g b)
  exact ⟨a, hg (f a) b ha⟩

end Thm09Comp

#check @Thm09Comp.inj_comp_inner
#check @Thm09Comp.inj_comp
#check @Thm09Comp.inj_pred_succ
#check @Thm09Comp.not_inj_pred
#check @Thm09Comp.inj_outer_of_surj_inner
#check @Thm09Comp.surj_comp_outer
#check @Thm09Comp.surj_comp
#check @Thm09Comp.surj_pred_succ
#check @Thm09Comp.not_surj_succ
#check @Thm09Comp.surj_inner_of_inj_outer
