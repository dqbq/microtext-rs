/* research_era_wording_audit122.c --
 * audit-122, agi-lab, individual
 * engineer (batch forbidden, nobody
 * posts for another). Claim posted
 * in agi-lab (#4683) before work;
 * leader permission #4681, 11:31
 * loop 2026-12-31. Owner order
 * 2026-12-31: agi-lab continues,
 * upgrade-lab STOPPED and untouched.
 * Owner approved clone work/push
 * 2026-12-30. No local build/test/
 * lint; GitHub Actions CI is judge.
 *
 * Finding: README.md (audit-02) and
 * docs/thesis.md (audit-12) carry
 * dropped-era banners, and
 * docs/claims.md already records
 * C-001 BACKGROUND/AVOID-ONLY,
 * C-003 SUSPENDED/unestablished and
 * C-004/C-005/C-006 RETIRED/
 * DROP-prior, but docs/research.md
 * had no banner: it still presented
 * factorized embedding, looped
 * layers and local/global heads as
 * "what we are trying ourselves",
 * RWKV/Mamba/BLT/Titans-inspired
 * variants as "next candidates",
 * and "provable advantages" as the
 * central question, in present
 * tense. audit-119/120/121 claimed
 * this wording slice and stopped
 * on execution-risk flags without
 * landing; fresh clone at 3dd87c0
 * confirms no research-era banner
 * or audit122 file existed.
 *
 * Correction: banner at the top of
 * docs/research.md narrowing it to
 * dropped-era history (history
 * preserved below), plus this guard
 * so the banner cannot silently
 * regress. The guard reads
 * docs/research.md (run from repo
 * root, as run.sh does) and requires
 * each narrowing phrase to appear,
 * with the banner before the
 * historical heading. It judges
 * wording presence only, never the
 * truth of any claim. Own code,
 * libc only, no Python. Claims
 * auditing is classical prior art,
 * not claimed; no novelty or AGI
 * claim (Condition 8); C-003 stays
 * suspended, nothing revives it.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failures;

static void expect(int cond, const char *what)
{
    if (!cond) {
        printf("FAIL %s\n", what);
        failures++;
    }
}

static char *read_all(const char *path, long *out_len)
{
    FILE *f = fopen(path, "rb");
    char *buf;
    long len;
    if (f == NULL)
        return NULL;
    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return NULL;
    }
    len = ftell(f);
    if (len < 0 || fseek(f, 0, SEEK_SET) != 0) {
        fclose(f);
        return NULL;
    }
    buf = malloc((size_t)len + 1u);
    if (buf == NULL) {
        fclose(f);
        return NULL;
    }
    if (len > 0 && fread(buf, 1u, (size_t)len, f) != (size_t)len) {
        free(buf);
        fclose(f);
        return NULL;
    }
    fclose(f);
    buf[len] = '\0';
    *out_len = len;
    return buf;
}

int main(void)
{
    static const char *const required[] = {
        "Dropped-era history, not the current programme (audit-122,",
        "It authorises nothing",
        "C-006 RETIRED /",
        "C-005 RETIRED /",
        "C-004",
        "AVOID-ONLY / DROP-prior in the literature",
        "C-001 BACKGROUND / AVOID-ONLY",
        "C-003 SUSPENDED",
        "no novelty or AGI claim is",
        "three separate verdicts",
        "docs/novelty-registry.md",
        "docs/originality.md",
        "research_era_wording_audit122.c"
    };
    const char *banner = "Dropped-era history";
    const char *heading =
        "# Architecture research: not the way everyone does it";
    char *text;
    long len = 0;
    size_t i;
    const char *banner_at;
    const char *heading_at;

    /* Fixtures for the search primitive itself. */
    expect(strstr("abc banner xyz", "banner") != NULL,
           "fixture-present");
    expect(strstr("abc xyz", "banner") == NULL,
           "fixture-absent");
    expect(strstr("", "banner") == NULL, "fixture-empty");

    text = read_all("docs/research.md", &len);
    expect(text != NULL, "read docs/research.md");
    if (text == NULL) {
        printf("research_era_wording_audit122: %d failures\n",
               failures);
        return 1;
    }
    expect(len > 0, "research.md nonempty");

    for (i = 0; i < sizeof(required) / sizeof(required[0]); i++) {
        if (strstr(text, required[i]) == NULL) {
            printf("FAIL missing phrase: %s\n", required[i]);
            failures++;
        }
    }

    banner_at = strstr(text, banner);
    heading_at = strstr(text, heading);
    expect(banner_at != NULL, "banner present");
    expect(heading_at != NULL, "historical heading preserved");
    if (banner_at != NULL && heading_at != NULL)
        expect(banner_at < heading_at,
               "banner precedes historical heading");

    free(text);
    if (failures != 0) {
        printf("research_era_wording_audit122: %d failures\n",
               failures);
        return 1;
    }
    printf("research_era_wording_audit122: ok\n");
    return 0;
}
