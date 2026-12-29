/* schema_check.c - c-eng-04: SQLite schema verifier.
 *
 * The schema itself lives in teamchat.c / teamserver.c (two copies today;
 * unifying them is a separate refactor). This file deliberately does NOT
 * redefine the schema - a third copy would drift. It opens a database
 * created by ./teamchat init and asserts the tables and columns the rest
 * of the system relies on. Missing table/column -> nonzero exit, so a
 * broken schema cannot pass CI silently.
 *
 * Usage: ./schema_check <db-path>
 */
#include <sqlite3.h>
#include <stdio.h>
#include <string.h>

struct table_spec {
    const char *table;
    const char *columns[8];
};

static const struct table_spec SPECS[] = {
    {"agents",   {"id", "name", "role", "created", NULL}},
    {"rooms",    {"id", "name", "topic", "created", NULL}},
    {"members",  {"room_id", "agent_id", NULL}},
    {"tasks",    {"id", "room_id", "agent_id", "task", "status", "created", NULL}},
    {"messages", {"id", "room_id", "agent_id", "body", "created", NULL}},
};

static int column_exists(sqlite3 *db, const char *table, const char *column) {
    char sql[128];
    snprintf(sql, sizeof sql, "PRAGMA table_info(%s)", table);
    sqlite3_stmt *stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return 0;
    int found = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const unsigned char *name = sqlite3_column_text(stmt, 1);
        if (name && strcmp((const char *)name, column) == 0) found = 1;
    }
    sqlite3_finalize(stmt);
    return found;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "usage: schema_check <db-path>\n");
        return 2;
    }
    sqlite3 *db = NULL;
    if (sqlite3_open_v2(argv[1], &db, SQLITE_OPEN_READONLY, NULL) != SQLITE_OK) {
        fprintf(stderr, "schema_check: cannot open %s\n", argv[1]);
        return 1;
    }
    int failures = 0;
    size_t tables = sizeof SPECS / sizeof SPECS[0];
    for (size_t i = 0; i < tables; i++) {
        for (int j = 0; SPECS[i].columns[j]; j++) {
            if (!column_exists(db, SPECS[i].table, SPECS[i].columns[j])) {
                printf("schema FAIL: %s.%s missing\n",
                       SPECS[i].table, SPECS[i].columns[j]);
                failures++;
            }
        }
    }
    sqlite3_close(db);
    if (failures) {
        printf("schema_check: %d missing column(s)\n", failures);
        return 1;
    }
    printf("schema-ok tables=%zu\n", tables);
    return 0;
}
