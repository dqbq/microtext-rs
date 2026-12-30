/* theorem-35 finite witness: Nat distance boundary.
   dist(a,b) = (a-b)+(b-a) truncated; zero iff a=b, symmetric,
   translation invariant, dist<=a+b with equality iff a=0 or b=0,
   triangle inequality with equality iff b lies between a and c
   inclusive, strict detour past the far endpoint.
   Exhaustive window a,b,c,k in 0..12. Classical prior art,
   Condition 8, no novelty/AGI claim. */
#include <stdio.h>
#include <stdlib.h>

static long checks = 0;
static void expect(int cond, const char *what) {
    checks++;
    if (!cond) {
        fprintf(stderr, "distance-theorem35 FAIL: %s\n", what);
        exit(1);
    }
}
static int dist(int a, int b) {
    int x = a > b ? a - b : 0;
    int y = b > a ? b - a : 0;
    return x + y;
}
int main(void) {
    long pairs = 0, zero_pairs = 0, triples = 0;
    long tri_eq = 0, tri_strict = 0, between = 0;
    int a, b, c, k;
    for (a = 0; a <= 12; a++)
    for (b = 0; b <= 12; b++) {
        pairs++;
        if (dist(a, b) == 0) zero_pairs++;
        expect((dist(a, b) == 0) == (a == b), "zero iff equal");
        expect((dist(a, b) > 0) == (a != b), "positive iff differ");
        expect(dist(a, b) == dist(b, a), "symmetric");
        expect(dist(0, b) == b && dist(a, 0) == a, "zero endpoint");
        if (a <= b) expect(dist(a, b) == b - a, "of_le");
        if (b <= a) expect(dist(a, b) == a - b, "of_ge");
        expect(dist(a, b) <= a + b, "le add");
        expect((dist(a, b) == a + b) == (a == 0 || b == 0),
               "eq add iff an endpoint is zero");
        for (c = 0; c <= 12; c++) {
            expect(dist(a + c, b + c) == dist(a, b),
                   "translation invariant");
        }
        for (k = 0; k <= 12; k++)
            expect((dist(a, b) <= k) == (a <= b + k && b <= a + k),
                   "le iff within k both ways");
    }
    for (a = 0; a <= 12; a++)
    for (b = 0; b <= 12; b++)
    for (c = 0; c <= 12; c++) {
        int lhs = dist(a, c), rhs = dist(a, b) + dist(b, c);
        int betw = (a <= b && b <= c) || (c <= b && b <= a);
        triples++;
        if (betw) between++;
        if (lhs == rhs) tri_eq++; else tri_strict++;
        expect(lhs <= rhs, "triangle");
        expect((lhs == rhs) == betw, "triangle eq iff between");
        if (a <= c && c < b)
            expect(lhs < rhs, "strict detour past far endpoint");
    }
    expect(pairs == 169, "pair count");
    expect(zero_pairs == 13, "zero pair count is diagonal");
    expect(triples == 2197, "triple count");
    expect(tri_eq == between, "equality count equals between count");
    expect(tri_eq + tri_strict == triples, "eq/strict partition");
    expect(dist(0, 2) == 2 && dist(3, 10) == 7 && dist(10, 3) == 7,
           "named witnesses");
    expect(dist(0, 1) < dist(0, 10) + dist(10, 1),
           "strict named detour");
    printf("distance_witness_theorem35 ok pairs=%ld zero=%ld "
           "triples=%ld tri_eq=%ld tri_strict=%ld checks=%ld\n",
           pairs, zero_pairs, triples, tri_eq, tri_strict, checks);
    return 0;
}
