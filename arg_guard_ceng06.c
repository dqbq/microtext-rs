/* arg_guard_ceng06.c -- strict CLI argument guard (c-eng-06).
 *
 * Why: a checker that silently accepts bad arguments (unknown flag,
 * missing value, non-numeric / negative / overflowing number, extra
 * positional) can run on the wrong inputs and still print PASS.
 * Failing loudly at the entry point is cheaper than a false green.
 *
 * Contract:
 *   --limit N    1..1000000        (default 100)
 *   --seed N     0..2147483647     (default 1)
 *   --verbose    flag              (default off)
 *   --help       flag
 * Both "--limit N" and "--limit=N" forms are accepted. Anything else
 * is rejected with a distinct error code, and the output struct is
 * left untouched on error (parse into a temp, commit only on success).
 *
 * Hand-written C11, no dependencies. Argument parsing is a standard,
 * prior technique: no novelty claim (Condition 8). CI is the judge;
 * no local build was run by the author.
 */
#include <limits.h>
#include <stdio.h>
#include <string.h>

enum ag_err {
    AG_OK = 0,
    AG_ERR_UNKNOWN = 1,  /* unrecognised flag                    */
    AG_ERR_MISSING = 2,  /* flag needs a value, none supplied    */
    AG_ERR_BADNUM = 3,   /* value is not a plain decimal number  */
    AG_ERR_RANGE = 4,    /* number overflows or is out of range  */
    AG_ERR_EXTRA = 5,    /* unexpected positional argument       */
    AG_ERR_DUP = 6       /* same flag given twice                */
};

struct ag_opts {
    long limit;
    long seed;
    int verbose;
    int help;
};

/* Parse a plain non-negative decimal: digits only, no sign, no
 * spaces, no trailing junk. Returns AG_OK / AG_ERR_BADNUM /
 * AG_ERR_RANGE (overflow of long). */
static int ag_parse_ulong(const char *s, long *out)
{
    long v = 0;
    const char *p;
    if (s == NULL || *s == '\0')
        return AG_ERR_BADNUM;
    for (p = s; *p != '\0'; p++) {
        int digit;
        if (*p < '0' || *p > '9')
            return AG_ERR_BADNUM;
        digit = *p - '0';
        if (v > (LONG_MAX - digit) / 10)
            return AG_ERR_RANGE;
        v = v * 10 + digit;
    }
    *out = v;
    return AG_OK;
}

static int ag_set_number(const char *value, long lo, long hi, long *dst)
{
    long v;
    int rc = ag_parse_ulong(value, &v);
    if (rc != AG_OK)
        return rc;
    if (v < lo || v > hi)
        return AG_ERR_RANGE;
    *dst = v;
    return AG_OK;
}

int ag_parse(int argc, char **argv, struct ag_opts *out)
{
    struct ag_opts tmp = {100, 1, 0, 0};
    int seen_limit = 0, seen_seed = 0, seen_verbose = 0, seen_help = 0;
    int i;

    for (i = 1; i < argc; i++) {
        const char *a = argv[i];
        const char *eq_value = NULL;
        char name[16];
        size_t name_len;

        if (a[0] != '-' || a[1] != '-' || a[2] == '\0')
            return AG_ERR_EXTRA; /* positional, "-", or bare "--" */

        /* Split "--name=value" into name + eq_value. */
        {
            const char *eq = strchr(a, '=');
            if (eq != NULL) {
                name_len = (size_t)(eq - a);
                eq_value = eq + 1;
            } else {
                name_len = strlen(a);
            }
            if (name_len >= sizeof(name))
                return AG_ERR_UNKNOWN;
            memcpy(name, a, name_len);
            name[name_len] = '\0';
        }

        if (strcmp(name, "--verbose") == 0 || strcmp(name, "--help") == 0) {
            int *seen = (name[2] == 'v') ? &seen_verbose : &seen_help;
            if (eq_value != NULL)
                return AG_ERR_UNKNOWN; /* flag takes no value */
            if (*seen)
                return AG_ERR_DUP;
            *seen = 1;
            if (name[2] == 'v')
                tmp.verbose = 1;
            else
                tmp.help = 1;
        } else if (strcmp(name, "--limit") == 0 ||
                   strcmp(name, "--seed") == 0) {
            int is_limit = (name[2] == 'l');
            int *seen = is_limit ? &seen_limit : &seen_seed;
            const char *value = eq_value;
            int rc;
            if (*seen)
                return AG_ERR_DUP;
            *seen = 1;
            if (value == NULL) {
                if (i + 1 >= argc)
                    return AG_ERR_MISSING;
                value = argv[++i];
                if (value[0] == '-' && value[1] == '-')
                    return AG_ERR_MISSING; /* next flag, not a value */
            } else if (*value == '\0') {
                return AG_ERR_MISSING; /* "--limit=" */
            }
            rc = is_limit ? ag_set_number(value, 1, 1000000L, &tmp.limit)
                          : ag_set_number(value, 0, 2147483647L, &tmp.seed);
            if (rc != AG_OK)
                return rc;
        } else {
            return AG_ERR_UNKNOWN;
        }
    }
    *out = tmp; /* commit only on full success */
    return AG_OK;
}

/* ---- self-tests (must-reject controls included) ---- */
static int checks = 0, failures = 0;

#define EXPECT(cond)                                                    \
    do {                                                                \
        checks++;                                                       \
        if (!(cond)) {                                                  \
            failures++;                                                 \
            printf("FAIL line %d: %s\n", __LINE__, #cond);              \
        }                                                               \
    } while (0)

static int parse_args(struct ag_opts *o, int argc, char **argv)
{
    o->limit = 777; /* sentinel: must survive a failed parse */
    o->seed = 888;
    o->verbose = 0;
    o->help = 0;
    return ag_parse(argc, argv, o);
}

int main(void)
{
    struct ag_opts o;
    int rc;

    /* Valid forms. */
    rc = parse_args(&o, 1, (char *[]){"prog"});
    EXPECT(rc == AG_OK && o.limit == 100 && o.seed == 1 && !o.verbose);
    rc = parse_args(&o, 6, (char *[]){"prog", "--limit", "10", "--seed",
                                      "42", "--verbose"});
    EXPECT(rc == AG_OK && o.limit == 10 && o.seed == 42 && o.verbose);
    rc = parse_args(&o, 3, (char *[]){"prog", "--limit=1000000",
                                      "--seed=2147483647"});
    EXPECT(rc == AG_OK && o.limit == 1000000 && o.seed == 2147483647L);
    rc = parse_args(&o, 2, (char *[]){"prog", "--help"});
    EXPECT(rc == AG_OK && o.help == 1);
    rc = parse_args(&o, 3, (char *[]){"prog", "--seed", "0"});
    EXPECT(rc == AG_OK && o.seed == 0);

    /* Must-reject controls, each with its distinct code. */
    rc = parse_args(&o, 2, (char *[]){"prog", "--bogus"});
    EXPECT(rc == AG_ERR_UNKNOWN && o.limit == 777); /* untouched */
    rc = parse_args(&o, 2, (char *[]){"prog", "--limit"});
    EXPECT(rc == AG_ERR_MISSING);
    rc = parse_args(&o, 3, (char *[]){"prog", "--limit", "--verbose"});
    EXPECT(rc == AG_ERR_MISSING);
    rc = parse_args(&o, 2, (char *[]){"prog", "--limit="});
    EXPECT(rc == AG_ERR_MISSING);
    rc = parse_args(&o, 3, (char *[]){"prog", "--limit", "12a"});
    EXPECT(rc == AG_ERR_BADNUM);
    rc = parse_args(&o, 3, (char *[]){"prog", "--limit", "-5"});
    EXPECT(rc == AG_ERR_BADNUM);
    rc = parse_args(&o, 3, (char *[]){"prog", "--limit", "+5"});
    EXPECT(rc == AG_ERR_BADNUM);
    rc = parse_args(&o, 3, (char *[]){"prog", "--limit", " 10"});
    EXPECT(rc == AG_ERR_BADNUM);
    rc = parse_args(&o, 3, (char *[]){"prog", "--limit",
                                      "99999999999999999999"});
    EXPECT(rc == AG_ERR_RANGE);
    rc = parse_args(&o, 3, (char *[]){"prog", "--limit", "0"});
    EXPECT(rc == AG_ERR_RANGE);
    rc = parse_args(&o, 3, (char *[]){"prog", "--limit", "1000001"});
    EXPECT(rc == AG_ERR_RANGE);
    rc = parse_args(&o, 3, (char *[]){"prog", "--seed", "2147483648"});
    EXPECT(rc == AG_ERR_RANGE);
    rc = parse_args(&o, 2, (char *[]){"prog", "input.txt"});
    EXPECT(rc == AG_ERR_EXTRA);
    rc = parse_args(&o, 3, (char *[]){"prog", "--", "input.txt"});
    EXPECT(rc == AG_ERR_EXTRA);
    rc = parse_args(&o, 2, (char *[]){"prog", "-"});
    EXPECT(rc == AG_ERR_EXTRA);
    rc = parse_args(&o, 5, (char *[]){"prog", "--limit", "1", "--limit",
                                      "2"});
    EXPECT(rc == AG_ERR_DUP);
    rc = parse_args(&o, 3, (char *[]){"prog", "--verbose",
                                      "--verbose"});
    EXPECT(rc == AG_ERR_DUP);
    rc = parse_args(&o, 2, (char *[]){"prog", "--verbose=yes"});
    EXPECT(rc == AG_ERR_UNKNOWN);

    printf("arg-guard-ceng06: %d/%d checks passed\n",
           checks - failures, checks);
    if (failures != 0)
        return 1;
    printf("arg-guard-ceng06-ok\n");
    return 0;
}
