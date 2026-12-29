/* c-eng-03: structural checker for data-09 stable-id dialogue rows.
 *
 * Own code from scratch (Condition 8, libc only, no crates/Python).
 * Opinion #703 in agi-lab, leader permission #695.
 *
 * Why: data-09 verdict #687 asked whether the next slice should be a C
 * checker for id/tag structure. Prose pairing rules do not stop a row
 * being silently renumbered, retagged, or dropped; this locks the
 * current file shape in CI: ids d09-001..d09-012 sequential and unique,
 * lang in {bn,en}, combination in {seen,heldout,negative}, every row
 * has a non-empty prompt and response around "=>", and the counts are
 * total=12 seen=6 heldout=4 negative=2 bn=6 en=6.
 *
 * Scope limit: structure only. This proves nothing about Bangla
 * correctness (owner-unreviewed), whether a heldout row truly crosses
 * unseen combinations, or any model quality. No novelty claim.
 * Adding rows must update the locked counts here in the same change.
 */
#include <assert.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 4096

static void trim(char *s) {
    size_t n = strlen(s);
    while (n > 0 && isspace((unsigned char)s[n - 1])) s[--n] = '\0';
    size_t i = 0;
    while (s[i] && isspace((unsigned char)s[i])) i++;
    if (i > 0) memmove(s, s + i, strlen(s + i) + 1);
}

int main(int argc, char **argv) {
    const char *path = argc > 1 ? argv[1]
                                : "data/stable-id-dialogue-v0.1-data09.md";
    FILE *f = fopen(path, "r");
    assert(f != NULL);

    char line[MAX_LINE];
    int total = 0, seen = 0, heldout = 0, negative = 0, bn = 0, en = 0;
    int expected_id = 1;

    while (fgets(line, sizeof line, f) != NULL) {
        if (strncmp(line, "d09-", 4) != 0) continue;

        /* Split into id | lang | combination | prompt => response. */
        char *p1 = strchr(line, '|');
        assert(p1 != NULL);
        char *p2 = strchr(p1 + 1, '|');
        assert(p2 != NULL);
        char *p3 = strchr(p2 + 1, '|');
        assert(p3 != NULL);
        *p1 = *p2 = *p3 = '\0';
        char *id = line, *lang = p1 + 1, *combo = p2 + 1, *rest = p3 + 1;
        trim(id); trim(lang); trim(combo);

        /* Id: exactly d09-NNN, sequential from 001 (hence unique). */
        assert(strlen(id) == 7);
        assert(isdigit((unsigned char)id[4]));
        assert(isdigit((unsigned char)id[5]));
        assert(isdigit((unsigned char)id[6]));
        int num = atoi(id + 4);
        assert(num == expected_id);
        expected_id++;

        if (strcmp(lang, "bn") == 0) bn++;
        else if (strcmp(lang, "en") == 0) en++;
        else assert(0 && "lang must be bn or en");

        if (strcmp(combo, "seen") == 0) seen++;
        else if (strcmp(combo, "heldout") == 0) heldout++;
        else if (strcmp(combo, "negative") == 0) negative++;
        else assert(0 && "combination must be seen/heldout/negative");

        char *arrow = strstr(rest, "=>");
        assert(arrow != NULL);
        *arrow = '\0';
        char *prompt = rest, *response = arrow + 2;
        trim(prompt); trim(response);
        assert(prompt[0] != '\0');
        assert(response[0] != '\0');

        total++;
    }
    fclose(f);

    printf("c-eng-03 stable-id check: total=%d seen=%d heldout=%d "
           "negative=%d bn=%d en=%d\n",
           total, seen, heldout, negative, bn, en);
    assert(total == 12);
    assert(seen == 6 && heldout == 4 && negative == 2);
    assert(bn == 6 && en == 6);
    assert(seen + heldout + negative == total);
    assert(bn + en == total);
    printf("stable_id_check_ceng03: ALL ASSERTS PASS\n");
    return 0;
}
