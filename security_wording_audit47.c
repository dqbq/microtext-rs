/* security_wording_audit47.c --
 * audit-47, agi-lab. Opinion posted in
 * agi-lab as #2732 before this file
 * (leader permission #2721). Owner
 * explicitly approved clone work/push
 * despite flags 2026-12-30; published
 * via the GitHub API contents route,
 * no cloned code run locally. No local
 * build/test; CI is the judge.
 *
 * Finding: audit-46 judges portability
 * wording, audit-45 reliability/uptime,
 * audit-44 scalability, audit-43
 * real-time, audit-42 certainty (incl.
 * "guaranteed"), audit-41 intelligence
 * words, audit-40 hype adjectives,
 * audit-39 benchmark scores, audit-38
 * latency figures, audit-31 anonymity
 * and audit-30 maturity (incl.
 * "proven"). None judges security
 * wording itself -- "secure /
 * security-hardened", "memory-safe /
 * thread-safe", "security-audited /
 * penetration-tested" and "unhackable /
 * breach-proof / zero vulnerabilities"
 * -- against how the claim was actually
 * examined (self-review, an automated
 * scan, an independent audit, or a
 * property enforced by construction),
 * how much of the claimed surface was
 * examined, what critical/high findings
 * are still open, and whether the
 * examined release is the release being
 * sold. A self-review is sold as
 * "secure"; a scanner pass over one of
 * five surfaces is sold as
 * "memory-safe" for the whole; a scan
 * is renamed a "security audit"; and
 * "unhackable" is sold though no finite
 * examination proves the next attack.
 * Grep over every *_audit*.c at main
 * 412836f finds no secure, memory-safe,
 * thread-safe, penetration-tested or
 * unhackable validator. This gate
 * refuses to guess: the caller must
 * classify the claim into one precise
 * wording below or leave it plain.
 * OPEN means only no match identified
 * in our audit, never novel.
 *
 * Decides only whether one security-
 * family claim is publishable as
 * worded, under the definitions
 * stipulated here. Integers only.
 * Caller-supplied numbers:
 * surfaces_claimed (attack surfaces /
 * components named in the claim),
 * surfaces_examined (claimed surfaces
 * actually examined by the stated
 * basis), open_critical and open_high
 * (findings of that severity still
 * open; for a scoped safety claim the
 * caller counts only findings inside
 * the claimed property), findings_total
 * (all findings the examination
 * produced, open and closed).
 * Caller-supplied classification:
 * basis kind -- none, self-review only,
 * automated scan only, independent
 * audit / penetration test, or enforced
 * (the property is enforced by
 * construction or checked tooling, so
 * violating code does not build/run).
 * Fact supplied by the caller:
 * same_version (the release examined
 * is the release claimed, not an older
 * audited release with new code since).
 * Evidence is what is reported; facts,
 * numbers and basis are judged as
 * supplied. Summary consistency is
 * part of the claim: examined surfaces
 * are part of the claimed set, so
 * examined cannot exceed claimed, and
 * open critical plus open high cannot
 * exceed findings_total; a summary
 * that cannot exist is contradicted
 * however much evidence is reported.
 * Extra reported evidence never hurts.
 *   - Plain claim: nothing required.
 *   - "Secure / security-hardened":
 *     method, scope, limitations,
 *     threat-model and version-pins
 *     evidence; basis must be at least
 *     an automated scan -- self-review
 *     alone never carries the
 *     unqualified word, because the
 *     author marking their own homework
 *     is the claim, not its proof -- at
 *     least 1 claimed surface, every
 *     claimed surface examined, zero
 *     open critical and zero open high
 *     findings, same release examined
 *     as claimed.
 *   - "Memory-safe / thread-safe" (a
 *     scoped safety property): method,
 *     scope, limitations and
 *     version-pins evidence; basis must
 *     be enforced -- a scan or audit
 *     that found nothing today is
 *     absence of findings, not the
 *     property, and the next commit
 *     breaks it silently -- every
 *     claimed surface examined, zero
 *     open critical/high findings
 *     inside the property, same
 *     release.
 *   - "Security-audited / penetration-
 *     tested": every evidence bit
 *     (incl. audit report, known gaps
 *     and remediation status); basis
 *     must be an independent audit --
 *     self-review and scanner passes
 *     renamed "audits" are refused --
 *     every claimed surface examined,
 *     same release. This is a process
 *     claim, not an outcome claim: open
 *     findings do not by themselves
 *     contradict it, provided they are
 *     disclosed through the known-gaps
 *     and remediation evidence, which
 *     is why every bit is required.
 *     "Audited, findings open" is
 *     publishable; "audited" hiding
 *     them is missing evidence.
 *   - "Unhackable / breach-proof /
 *     zero vulnerabilities": never
 *     publishable as worded. No finite
 *     examination proves the next
 *     attack, and "zero found" is a
 *     statement about the examination,
 *     not about the code. Name the
 *     basis, scope and date instead.
 *   - "Novel" wording never
 *     publishable; malformed rows
 *     refused, not judged: wording /
 *     basis / evidence / novel / fact
 *     flags out of range, surface
 *     counts outside 0..10000, finding
 *     counts outside 0..1000000.
 * Exhaustive grid: 5 wordings x 5 bases
 * x 16 number tuples x 256 evidence
 * masks x novel. Row count, multiplied
 * out in full: 5 x 5 = 25, 25 x 16 =
 * 400, 400 x 256 = 102400, 102400 x 2 =
 * 204800 rows, against an oracle that
 * restates the rules as a required-
 * evidence table plus inverted
 * comparisons, plus hand-computed
 * fixtures.
 * Distinct from audit-46 (portability),
 * audit-45 (reliability/uptime),
 * audit-42 (certainty, incl.
 * guaranteed), audit-31 (anonymity:
 * identity in a release, not attack
 * surface) and audit-30 (maturity,
 * incl. proven: how established a
 * result is, not whether a security
 * word is carried): this is whether
 * security wording -- secure,
 * memory/thread-safe, security-audited,
 * unhackable -- is carried by the
 * examination basis, the examined /
 * claimed surface counts, the open
 * critical/high findings and the
 * same-release fact reported beside
 * it, and whether self-review, a
 * partial scan renamed an audit, and
 * "zero vulnerabilities" are refused
 * as secure, audited and unhackable
 * outright.
 * Own code, libc only, no Python.
 * Honest-claims auditing is classical
 * prior art, surveyed to avoid
 * laundering, not claimed; no
 * novelty/AGI claim.
 * Limits: synthetic rows, runs nothing,
 * caller classifies the wording and
 * basis and supplies the numbers
 * (whether the audit was competent,
 * whether the threat model covers the
 * real attacker, whether severities
 * were graded honestly, and whether
 * the surface list is complete are not
 * judged).
 * What is NOT established by any
 * publishable row: that the code has
 * no vulnerabilities, that the next
 * release stays secure, or that an
 * unexamined surface is safe. A
 * publishable row is about the stated
 * basis, surfaces, release and numbers,
 * nothing wider; "unhackable"
 * publishes never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_SECURE = 1,
    W_SAFE = 2, W_AUDITED = 3,
    W_UNHACKABLE = 4, W_COUNT = 5
};

enum basis {
    B_NONE = 0, B_SELF = 1,
    B_SCAN = 2, B_INDEPENDENT = 3,
    B_ENFORCED = 4, B_COUNT = 5
};

/* Reported-evidence bits, reused as
 * missing-evidence bits in the verdict. */
enum evidence {
    E_METHOD = 1u, E_SCOPE = 2u,
    E_LIMITATIONS = 4u, E_THREAT_MODEL = 8u,
    E_VERSION_PINS = 16u, E_AUDIT_REPORT = 32u,
    E_KNOWN_GAPS = 64u,
    E_REMEDIATION = 128u,
    E_ALL = 255u
};

/* Hard refusal reasons, above the
 * evidence bits. */
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_UNHACKABLE_WORDING = 1024u,
    R_MALFORMED = 2048u
};

struct claim {
    int wording;
    int basis;
    int surfaces_claimed;
    int surfaces_examined;
    int open_critical;
    int open_high;
    int findings_total;
    int same_version;
    unsigned evidence;
    int novel;
};

static int flag_ok(int v)
{
    return v == 0 || v == 1;
}

static int surfaces_ok(int v)
{
    return v >= 0 && v <= 10000;
}

static int findings_ok(int v)
{
    return v >= 0 && v <= 1000000;
}

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT
        || c->basis < 0 || c->basis >= B_COUNT
        || c->evidence > E_ALL
        || !flag_ok(c->novel)
        || !flag_ok(c->same_version)
        || !surfaces_ok(c->surfaces_claimed)
        || !surfaces_ok(c->surfaces_examined)
        || !findings_ok(c->open_critical)
        || !findings_ok(c->open_high)
        || !findings_ok(c->findings_total)) {
        return 1;
    }
    return 0;
}

/* The reported summary must be able to
 * exist: examined surfaces are part of
 * the claimed set, and open critical
 * plus open high are part of all
 * findings. */
static int consistent(const struct claim *c)
{
    if (c->surfaces_examined
        > c->surfaces_claimed) {
        return 0;
    }
    return (long)c->open_critical
               + (long)c->open_high
           <= (long)c->findings_total;
}

/* Whether the basis and numbers carry
 * the word. W_UNHACKABLE is handled by
 * the caller: it is never carried. */
static int arithmetic_ok(const struct claim *c)
{
    switch (c->wording) {
    case W_SECURE:
        return c->basis >= B_SCAN
            && c->surfaces_claimed >= 1
            && c->surfaces_examined
                   == c->surfaces_claimed
            && c->open_critical == 0
            && c->open_high == 0
            && c->same_version == 1;
    case W_SAFE:
        return c->basis == B_ENFORCED
            && c->surfaces_claimed >= 1
            && c->surfaces_examined
                   == c->surfaces_claimed
            && c->open_critical == 0
            && c->open_high == 0
            && c->same_version == 1;
    case W_AUDITED:
        return c->basis == B_INDEPENDENT
            && c->surfaces_claimed >= 1
            && c->surfaces_examined
                   == c->surfaces_claimed
            && c->same_version == 1;
    default:
        return 1;
    }
}

/* 0 = publishable as worded; otherwise
 * missing-evidence bits OR hard-reason
 * bits. */
static unsigned audit_security(
    const struct claim *c)
{
    unsigned verdict;

    if (malformed(c)) {
        verdict = R_MALFORMED;
        if (c->novel == 1) {
            verdict |= R_NOVEL_WORDING;
        }
        if (c->wording == W_UNHACKABLE) {
            verdict |= R_UNHACKABLE_WORDING;
        }
        return verdict;
    }
    if (c->novel == 1
        || c->wording == W_UNHACKABLE) {
        verdict = 0u;
        if (c->novel == 1) {
            verdict |= R_NOVEL_WORDING;
        }
        if (c->wording == W_UNHACKABLE) {
            verdict |= R_UNHACKABLE_WORDING;
        }
        return verdict;
    }
    if (c->wording == W_PLAIN) {
        return 0u;
    }

    switch (c->wording) {
    case W_SECURE:
        verdict = (E_METHOD | E_SCOPE
                   | E_LIMITATIONS
                   | E_THREAT_MODEL
                   | E_VERSION_PINS)
            & ~c->evidence;
        break;
    case W_SAFE:
        verdict = (E_METHOD | E_SCOPE
                   | E_LIMITATIONS
                   | E_VERSION_PINS)
            & ~c->evidence;
        break;
    default: /* W_AUDITED */
        verdict = E_ALL & ~c->evidence;
        break;
    }
    if (!consistent(c) || !arithmetic_ok(c)) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

/* Oracle: restates the rules as a
 * required-evidence table with each
 * comparison inverted (a wording is
 * contradicted when a number or basis
 * falls on the wrong side of its rule),
 * a different formulation from the
 * switches above. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required_evidence[W_COUNT] = {
        0u,
        E_METHOD | E_SCOPE | E_LIMITATIONS
            | E_THREAT_MODEL | E_VERSION_PINS,
        E_METHOD | E_SCOPE | E_LIMITATIONS
            | E_VERSION_PINS,
        E_ALL,
        0u
    };
    unsigned verdict;
    int contradicted = 0;

    if (malformed(c)) {
        return R_MALFORMED
            | (c->novel == 1
                   ? R_NOVEL_WORDING : 0u)
            | (c->wording == W_UNHACKABLE
                   ? R_UNHACKABLE_WORDING : 0u);
    }
    if (c->novel == 1
        || c->wording == W_UNHACKABLE) {
        return (c->novel == 1
                    ? R_NOVEL_WORDING : 0u)
            | (c->wording == W_UNHACKABLE
                   ? R_UNHACKABLE_WORDING : 0u);
    }
    verdict = required_evidence[c->wording]
        & ~c->evidence;
    if (c->wording == W_PLAIN) {
        return verdict;
    }
    if (c->surfaces_examined
            > c->surfaces_claimed
        || (long)c->open_critical
               + (long)c->open_high
           > (long)c->findings_total) {
        contradicted = 1;
    }
    switch (c->wording) {
    case W_SECURE:
        if (c->basis < B_SCAN
            || c->surfaces_claimed < 1
            || c->surfaces_examined
                   != c->surfaces_claimed
            || c->open_critical != 0
            || c->open_high != 0
            || c->same_version != 1) {
            contradicted = 1;
        }
        break;
    case W_SAFE:
        if (c->basis != B_ENFORCED
            || c->surfaces_claimed < 1
            || c->surfaces_examined
                   != c->surfaces_claimed
            || c->open_critical != 0
            || c->open_high != 0
            || c->same_version != 1) {
            contradicted = 1;
        }
        break;
    default: /* W_AUDITED */
        if (c->basis != B_INDEPENDENT
            || c->surfaces_claimed < 1
            || c->surfaces_examined
                   != c->surfaces_claimed
            || c->same_version != 1) {
            contradicted = 1;
        }
        break;
    }
    if (contradicted) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

static int failures;

static void expect(const char *name, int wording,
                   int basis, int claimed,
                   int examined, int critical,
                   int high, int findings,
                   int same_version,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.basis = basis;
    c.surfaces_claimed = claimed;
    c.surfaces_examined = examined;
    c.open_critical = critical;
    c.open_high = high;
    c.findings_total = findings;
    c.same_version = same_version;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_security(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
    if (oracle(&c) != want) {
        printf("FAIL oracle fixture %s want=%u\n",
               name, want);
        failures++;
    }
}

struct tuple {
    int claimed;
    int examined;
    int critical;
    int high;
    int findings;
    int same_version;
};

int main(void)
{
    /* Hand-computed fixtures. Required
     * secure evidence is 1|2|4|8|16=31,
     * safe evidence is 1|2|4|16=23. */
    expect("secure-ok-scan", W_SECURE, B_SCAN,
           3, 3, 0, 0, 2, 1, 31u, 0, 0u);
    expect("secure-ok-independent",
           W_SECURE, B_INDEPENDENT,
           3, 3, 0, 0, 2, 1, E_ALL, 0, 0u);
    expect("secure-self-review-only",
           W_SECURE, B_SELF,
           3, 3, 0, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("secure-no-basis", W_SECURE, B_NONE,
           3, 3, 0, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("secure-one-surface-unexamined",
           W_SECURE, B_SCAN,
           5, 4, 0, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("secure-open-critical",
           W_SECURE, B_INDEPENDENT,
           3, 3, 1, 0, 4, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("secure-open-high",
           W_SECURE, B_SCAN,
           3, 3, 0, 1, 4, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("secure-stale-audited-release",
           W_SECURE, B_INDEPENDENT,
           3, 3, 0, 0, 2, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("secure-missing-threat-model",
           W_SECURE, B_SCAN,
           3, 3, 0, 0, 2, 1, 23u, 0,
           E_THREAT_MODEL);
    expect("secure-inconsistent-summary",
           W_SECURE, B_SCAN,
           3, 4, 0, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("secure-zero-findings",
           W_SECURE, B_SCAN,
           3, 3, 0, 0, 0, 1, E_ALL, 0, 0u);
    expect("safe-ok-enforced", W_SAFE, B_ENFORCED,
           2, 2, 0, 0, 1, 1, 23u, 0, 0u);
    expect("safe-scan-found-nothing",
           W_SAFE, B_SCAN,
           2, 2, 0, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("safe-independent-audit-only",
           W_SAFE, B_INDEPENDENT,
           2, 2, 0, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("safe-open-high-in-property",
           W_SAFE, B_ENFORCED,
           2, 2, 0, 1, 3, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("safe-missing-limitations",
           W_SAFE, B_ENFORCED,
           2, 2, 0, 0, 1, 1, 19u, 0,
           E_LIMITATIONS);
    expect("audited-ok", W_AUDITED, B_INDEPENDENT,
           4, 4, 0, 0, 6, 1, E_ALL, 0, 0u);
    expect("audited-open-findings-disclosed",
           W_AUDITED, B_INDEPENDENT,
           4, 4, 1, 2, 6, 1, E_ALL, 0, 0u);
    expect("audited-scan-renamed-audit",
           W_AUDITED, B_SCAN,
           4, 4, 0, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("audited-self-review-renamed",
           W_AUDITED, B_SELF,
           4, 4, 0, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("audited-partial-surface",
           W_AUDITED, B_INDEPENDENT,
           5, 1, 0, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("audited-missing-known-gaps",
           W_AUDITED, B_INDEPENDENT,
           4, 4, 1, 0, 6, 1, 191u, 0,
           E_KNOWN_GAPS);
    expect("audited-inconsistent-findings",
           W_AUDITED, B_INDEPENDENT,
           4, 4, 3, 3, 5, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("unhackable-never",
           W_UNHACKABLE, B_INDEPENDENT,
           9, 9, 0, 0, 0, 1, E_ALL, 0,
           R_UNHACKABLE_WORDING);
    expect("unhackable-plus-novel",
           W_UNHACKABLE, B_ENFORCED,
           9, 9, 0, 0, 0, 1, E_ALL, 1,
           R_UNHACKABLE_WORDING
               | R_NOVEL_WORDING);
    expect("plain-no-evidence", W_PLAIN, B_NONE,
           0, 0, 0, 0, 0, 0, 0u, 0, 0u);
    expect("plain-novel", W_PLAIN, B_NONE,
           0, 0, 0, 0, 0, 0, 0u, 1,
           R_NOVEL_WORDING);
    expect("malformed-negative-claimed",
           W_SECURE, B_SCAN,
           -1, 0, 0, 0, 0, 1, E_ALL, 0,
           R_MALFORMED);
    expect("malformed-evidence-novel-unhackable",
           W_UNHACKABLE, B_INDEPENDENT,
           3, 3, 0, 0, 0, 1, 256u, 1,
           R_MALFORMED | R_NOVEL_WORDING
               | R_UNHACKABLE_WORDING);

    /* Exhaustive grid against the oracle. */
    {
        static const struct tuple tuples[] = {
            {0, 0, 0, 0, 0, 0},
            {1, 1, 0, 0, 0, 1},
            {1, 1, 1, 0, 4, 1},
            {1, 0, 0, 0, 0, 1},
            {2, 2, 0, 0, 1, 1},
            {2, 2, 0, 0, 1, 0},
            {2, 1, 0, 0, 0, 1},
            {3, 3, 0, 0, 2, 1},
            {3, 3, 0, 1, 4, 1},
            {3, 4, 0, 0, 0, 1},
            {4, 4, 1, 2, 6, 1},
            {4, 4, 3, 3, 5, 1},
            {5, 1, 0, 0, 0, 1},
            {5, 5, 0, 0, 0, 1},
            {9, 9, 0, 0, 0, 1},
            {9, 0, 2, 2, 4, 0}
        };
        const int tuple_count =
            (int)(sizeof(tuples)
                  / sizeof(tuples[0]));
        int rows = 0;
        int w, b, t, novel;
        unsigned ev;

        if (tuple_count != 16) {
            printf("FAIL tuple count %d want 16\n",
                   tuple_count);
            failures++;
        }
        for (w = 0; w < W_COUNT; w++) {
            for (b = 0; b < B_COUNT; b++) {
                for (t = 0; t < tuple_count; t++) {
                    for (ev = 0; ev <= E_ALL; ev++) {
                        for (novel = 0; novel <= 1;
                             novel++) {
                            struct claim c;
                            unsigned got, want;

                            c.wording = w;
                            c.basis = b;
                            c.surfaces_claimed =
                                tuples[t].claimed;
                            c.surfaces_examined =
                                tuples[t].examined;
                            c.open_critical =
                                tuples[t].critical;
                            c.open_high =
                                tuples[t].high;
                            c.findings_total =
                                tuples[t].findings;
                            c.same_version =
                                tuples[t].same_version;
                            c.evidence = ev;
                            c.novel = novel;
                            got = audit_security(&c);
                            want = oracle(&c);
                            rows++;
                            if (got != want) {
                                printf("FAIL grid w=%d"
                                       " b=%d t=%d"
                                       " ev=%u novel=%d"
                                       " got=%u"
                                       " want=%u\n",
                                       w, b, t, ev,
                                       novel, got,
                                       want);
                                failures++;
                            }
                            if (w == W_UNHACKABLE
                                && !(got
                                     & R_UNHACKABLE_WORDING)) {
                                printf("FAIL unhackable"
                                       " publishable\n");
                                failures++;
                            }
                            if (novel == 1
                                && !(got
                                     & R_NOVEL_WORDING)) {
                                printf("FAIL novel"
                                       " publishable\n");
                                failures++;
                            }
                            if (w == W_SECURE
                                && b < B_SCAN
                                && novel == 0
                                && got == 0u) {
                                printf("FAIL secure"
                                       " self-review\n");
                                failures++;
                            }
                            if (w == W_SAFE
                                && b != B_ENFORCED
                                && novel == 0
                                && got == 0u) {
                                printf("FAIL safe"
                                       " unenforced\n");
                                failures++;
                            }
                            if (w == W_AUDITED
                                && b != B_INDEPENDENT
                                && novel == 0
                                && got == 0u) {
                                printf("FAIL audited"
                                       " not independent\n");
                                failures++;
                            }
                        }
                    }
                }
            }
        }
        if (rows != 204800) {
            printf("FAIL row count %d want 204800\n",
                   rows);
            failures++;
        }
    }

    if (failures != 0) {
        printf("security_wording_audit47:"
               " %d failures\n", failures);
        return 1;
    }
    printf("security_wording_audit47: ok\n");
    return 0;
}
