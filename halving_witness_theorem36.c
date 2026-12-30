/* theorem-36 finite witness: Nat halving boundary.
   half(n) = n/2 floor; 2*half(n) <= n < 2*half(n)+2, remainder
   in {0,1}, n = 2*half(n) + n%2; half(2k)=half(2k+1)=k,
   half(n+2)=half(n)+1; monotone, half(n)<=n with equality iff
   n=0, half(n)=0 iff n<=1; parity lost (half 2 = half 3, not
   injective), not additive (half(1+1)=1 > 0), additive gap <= 1.
   Exhaustive window n,a,b in 0..64. Classical prior art,
   Condition 8, no novelty/AGI claim. */
#include <stdio.h>
#include <stdlib.h>

static long checks = 0;
static void expect(int cond, const char *what) {
    checks++;
    if (!cond) {
        fprintf(stderr, "halving-theorem36 FAIL: %s\n", what);
        exit(1);
    }
}
static int half(int n) { return n / 2; }

int main(void) {
    long singles = 0, pairs = 0, gap_one = 0, gap_zero = 0;
    int n, a, b;
    for (n = 0; n <= 64; n++) {
        singles++;
        expect(2 * half(n) <= n, "2*half <= n");
        expect(n < 2 * half(n) + 2, "n < 2*half+2");
        expect(n - 2 * half(n) <= 1, "remainder <= 1");
        expect(n == 2 * half(n) + n % 2, "reconstruction");
        expect(half(n + 2) == half(n) + 1, "half(n+2)");
        expect(half(n) <= n, "half <= n");
        expect((half(n) == n) == (n == 0), "half=n iff n=0");
        expect((half(n) == 0) == (n <= 1), "half=0 iff n<=1");
        expect((half(n) > 0) == (n >= 2), "half>0 iff n>=2");
        if (n % 2 == 0) expect(half(n) == n / 2, "even exact");
    }
    for (n = 0; n <= 32; n++) {
        expect(half(2 * n) == n, "half(2k)=k");
        expect(half(2 * n + 1) == n, "half(2k+1)=k");
    }
    for (a = 0; a <= 64; a++)
    for (b = 0; b <= 64; b++) {
        int gap;
        pairs++;
        if (a <= b) expect(half(a) <= half(b), "monotone");
        gap = half(a + b) - (half(a) + half(b));
        expect(gap == 0 || gap == 1, "additive gap in {0,1}");
        if (gap == 1) gap_one++; else gap_zero++;
        /* gap is 1 exactly when both inputs are odd */
        expect((gap == 1) == (a % 2 == 1 && b % 2 == 1),
               "gap=1 iff both odd");
    }
    expect(singles == 65, "single count");
    expect(pairs == 4225, "pair count");
    expect(gap_one + gap_zero == pairs, "gap partition");
    expect(gap_one == 32L * 32L, "gap-one count is odd pairs");
    expect(half(2) == half(3) && half(2) != 2, "parity lost");
    expect(half(1 + 1) == 1 && half(1) + half(1) == 0,
           "not additive");
    expect(half(0) == 0 && half(1) == 0 && half(7) == 3,
           "named witnesses");
    printf("halving_witness_theorem36 ok singles=%ld pairs=%ld "
           "gap_one=%ld gap_zero=%ld checks=%ld\n",
           singles, pairs, gap_one, gap_zero, checks);
    return 0;
}
