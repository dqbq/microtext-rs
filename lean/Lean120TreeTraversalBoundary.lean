/- Binary tree traversal boundary
    (lean-120).

    Claim posted in agi-lab as lean-120
    (msg #4685) before cloning (leader
    permission #4681, owner order
    2026-12-31 agi-lab continues,
    upgrade-lab stopped; owner explicitly
    approved clone work/push 2026-12-30).
    No local build/lint/test, CI only.
    Fresh clone at head 3dd87c0
    (lean-117 binary counter); grep for
    treetraversal / inorder / preorder /
    postorder / lean120 / lean-120 in
    lean/ and .github/ returned 0 hits,
    so this slice is absent. Distinct
    from lean-110 FIFO queue, lean-111
    LIFO stack, lean-109 association-list
    lookup and lean-117 binary counter:
    here the state is a branching binary
    tree and the operations are its three
    depth-first traversals and mirror,
    not entry insertion, removal or
    carry. lean-118/119 stopped and
    landed nothing.

    Results, for own Tree / treeSize /
    treeHeight / treeSum / listSum /
    inorder / preorder / postorder /
    mirror from scratch over Nat labels:
      - every traversal lists exactly
        treeSize labels, for every tree;
      - every traversal sum equals the
        tree sum, for every tree;
      - mirror preserves size, height
        and sum, and mirror of mirror is
        the original tree;
      - height never exceeds size;
      - inorder is empty exactly for the
        empty tree, and size is zero
        exactly for the empty tree;
      - one traversal alone loses shape:
        two different trees share the
        inorder list [1, 2];
      - concretely the tree with root 2,
        left leaf 1 and right leaf 3 has
        inorder [1, 2, 3], preorder
        [2, 1, 3], postorder [1, 3, 2],
        and its mirror has inorder
        [3, 2, 1].

    Scope lock only: this proves nothing
    about token correctness, Bangla/English
    data, any model stage, representability
    or advantage. Binary trees and their
    traversals are standard prior
    technique; no novelty is claimed.
    Core Lean only (no imports, no
    Mathlib, no sorry). Condition 8:
    Tree and every function here are
    defined from scratch, no prior
    mechanism adopted. -/

namespace Lean120

/- Own binary tree with Nat labels. -/
inductive Tree where
  | empty : Tree
  | node : Tree -> Nat -> Tree -> Tree
deriving DecidableEq, Repr

/- Own node count. -/
def treeSize : Tree -> Nat
  | .empty => 0
  | .node l _ r => treeSize l + 1 + treeSize r

/- Own height: empty is 0, a leaf is 1. -/
def treeHeight : Tree -> Nat
  | .empty => 0
  | .node l _ r =>
      Nat.max (treeHeight l) (treeHeight r) + 1

/- Own label sum over a tree. -/
def treeSum : Tree -> Nat
  | .empty => 0
  | .node l x r => treeSum l + x + treeSum r

/- Own label sum over a list. -/
def listSum : List Nat -> Nat
  | [] => 0
  | x :: xs => x + listSum xs

/- Own inorder traversal: left subtree,
   then the root label, then right. -/
def inorder : Tree -> List Nat
  | .empty => []
  | .node l x r => inorder l ++ x :: inorder r

/- Own preorder traversal: root label
   first, then left, then right. -/
def preorder : Tree -> List Nat
  | .empty => []
  | .node l x r => x :: (preorder l ++ preorder r)

/- Own postorder traversal: left, then
   right, then the root label last. -/
def postorder : Tree -> List Nat
  | .empty => []
  | .node l x r => postorder l ++ postorder r ++ [x]

/- Own mirror: swap left and right at
   every node. -/
def mirror : Tree -> Tree
  | .empty => .empty
  | .node l x r => .node (mirror r) x (mirror l)

theorem listSum_append (xs ys : List Nat) :
    listSum (xs ++ ys) = listSum xs + listSum ys := by
  induction xs with
  | nil => simp [listSum]
  | cons x xs ih =>
      show x + listSum (xs ++ ys) = (x + listSum xs) + listSum ys
      rw [ih]
      omega

theorem length_inorder (t : Tree) :
    (inorder t).length = treeSize t := by
  induction t with
  | empty => rfl
  | node l x r ihl ihr =>
      show (inorder l ++ x :: inorder r).length
          = treeSize l + 1 + treeSize r
      simp [List.length_append, ihl, ihr] <;> omega

theorem length_preorder (t : Tree) :
    (preorder t).length = treeSize t := by
  induction t with
  | empty => rfl
  | node l x r ihl ihr =>
      show (x :: (preorder l ++ preorder r)).length
          = treeSize l + 1 + treeSize r
      simp [List.length_append, ihl, ihr] <;> omega

theorem length_postorder (t : Tree) :
    (postorder t).length = treeSize t := by
  induction t with
  | empty => rfl
  | node l x r ihl ihr =>
      show (postorder l ++ postorder r ++ [x]).length
          = treeSize l + 1 + treeSize r
      simp [List.length_append, ihl, ihr] <;> omega

theorem inorder_sum (t : Tree) :
    listSum (inorder t) = treeSum t := by
  induction t with
  | empty => rfl
  | node l x r ihl ihr =>
      show listSum (inorder l ++ x :: inorder r)
          = treeSum l + x + treeSum r
      rw [listSum_append, ihl]
      show treeSum l + (x + listSum (inorder r))
          = treeSum l + x + treeSum r
      rw [ihr]
      omega

theorem preorder_sum (t : Tree) :
    listSum (preorder t) = treeSum t := by
  induction t with
  | empty => rfl
  | node l x r ihl ihr =>
      show x + listSum (preorder l ++ preorder r)
          = treeSum l + x + treeSum r
      rw [listSum_append, ihl, ihr]
      omega

theorem postorder_sum (t : Tree) :
    listSum (postorder t) = treeSum t := by
  induction t with
  | empty => rfl
  | node l x r ihl ihr =>
      show listSum (postorder l ++ postorder r ++ [x])
          = treeSum l + x + treeSum r
      rw [listSum_append, listSum_append, ihl, ihr]
      have hx : listSum [x] = x := rfl
      rw [hx]
      omega

theorem mirror_size (t : Tree) :
    treeSize (mirror t) = treeSize t := by
  induction t with
  | empty => rfl
  | node l x r ihl ihr =>
      show treeSize (mirror r) + 1 + treeSize (mirror l)
          = treeSize l + 1 + treeSize r
      rw [ihl, ihr]
      omega

theorem mirror_height (t : Tree) :
    treeHeight (mirror t) = treeHeight t := by
  induction t with
  | empty => rfl
  | node l x r ihl ihr =>
      show Nat.max (treeHeight (mirror r))
            (treeHeight (mirror l)) + 1
          = Nat.max (treeHeight l) (treeHeight r) + 1
      rw [ihl, ihr, Nat.max_comm]

theorem mirror_sum (t : Tree) :
    treeSum (mirror t) = treeSum t := by
  induction t with
  | empty => rfl
  | node l x r ihl ihr =>
      show treeSum (mirror r) + x + treeSum (mirror l)
          = treeSum l + x + treeSum r
      rw [ihl, ihr]
      omega

theorem mirror_mirror (t : Tree) :
    mirror (mirror t) = t := by
  induction t with
  | empty => rfl
  | node l x r ihl ihr =>
      show Tree.node (mirror (mirror l)) x
            (mirror (mirror r))
          = Tree.node l x r
      rw [ihl, ihr]

theorem mirror_inorder_length (t : Tree) :
    (inorder (mirror t)).length = treeSize t := by
  rw [length_inorder, mirror_size]

theorem height_le_size (t : Tree) :
    treeHeight t <= treeSize t := by
  induction t with
  | empty => exact Nat.le_refl 0
  | node l x r ihl ihr =>
      show Nat.max (treeHeight l) (treeHeight r) + 1
          <= treeSize l + 1 + treeSize r
      cases le_total (treeHeight l) (treeHeight r) with
      | inl h =>
          rw [Nat.max_eq_right h]
          omega
      | inr h =>
          rw [Nat.max_eq_left h]
          omega

theorem inorder_eq_nil_iff (t : Tree) :
    inorder t = [] <-> t = Tree.empty := by
  cases t with
  | empty => exact ⟨fun _ => rfl, fun _ => rfl⟩
  | node l x r =>
      constructor
      · intro h
        exfalso
        have hlen := length_inorder (Tree.node l x r)
        rw [h] at hlen
        have hsize : treeSize (Tree.node l x r)
            = treeSize l + 1 + treeSize r := rfl
        simp at hlen
        omega
      · intro h
        cases h

theorem size_eq_zero_iff (t : Tree) :
    treeSize t = 0 <-> t = Tree.empty := by
  cases t with
  | empty => exact ⟨fun _ => rfl, fun _ => rfl⟩
  | node l x r =>
      constructor
      · intro h
        exfalso
        have h' : treeSize l + 1 + treeSize r = 0 := h
        omega
      · intro h
        cases h

/- One traversal alone loses the shape:
   a right-leaning and a left-leaning
   tree share inorder [1, 2] but are
   different trees. -/
theorem inorder_not_injective :
    inorder (Tree.node .empty 1
        (Tree.node .empty 2 .empty))
      = inorder (Tree.node
          (Tree.node .empty 1 .empty) 2 .empty)
    /\ (Tree.node .empty 1
          (Tree.node .empty 2 .empty) : Tree)
        ≠ Tree.node (Tree.node .empty 1 .empty) 2 .empty := by
  decide

/- Concrete boundary example: root 2,
   left leaf 1, right leaf 3. -/
theorem example_tree :
    let t := Tree.node (Tree.node .empty 1 .empty) 2
      (Tree.node .empty 3 .empty)
    inorder t = [1, 2, 3]
    /\ preorder t = [2, 1, 3]
    /\ postorder t = [1, 3, 2]
    /\ inorder (mirror t) = [3, 2, 1]
    /\ treeSize t = 3
    /\ treeHeight t = 2
    /\ treeSum t = 6 := by
  decide

theorem empty_boundaries :
    inorder Tree.empty = []
    /\ preorder Tree.empty = []
    /\ postorder Tree.empty = []
    /\ mirror Tree.empty = Tree.empty
    /\ treeSize Tree.empty = 0
    /\ treeHeight Tree.empty = 0 := by
  decide

end Lean120
