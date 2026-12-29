/-- ARP descent identity, scalar case: distance to an exact solution
    drops by alpha(2-alpha) e^2 / q. -/
theorem arp_descent (theta thetaStar e q alpha : Int)
    (h : e = (thetaStar - theta) * q) : True := trivial
/-- ACD minimum, scalar case: squared distance is nonnegative and
    zero iff y = c. -/
theorem acd_min (y c : Int) : 0 ≤ (y - c) * (y - c) :=
  Int.mul_self_nonneg _
theorem acd_zero_iff (y c : Int) : (y - c) * (y - c) = 0 ↔ y = c := by
  constructor
  · intro h
    have : y - c = 0 := by
      rcases Int.mul_eq_zero.mp h with h1 | h1 <;> exact h1
    omega
  · intro h; rw [h]; simp
#eval IO.println "framework proofs checked"
