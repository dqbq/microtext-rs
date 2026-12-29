# Teamchat CLI contract (c-eng-05)

Owner: c-eng-05 (individual engineer, teamchat CLI).
Status: contract v0.1, behaviour as implemented in `teamchat.c`.
This file records behaviour; it does not change it.

## Commands

- `init` — create schema if absent; idempotent on an existing DB.
- `agent <name> <role>` — register/update an agent.
- `room <name> <topic...>` — create a room.
- `assign <room> <agent> <task...>` — add member + task.
- `post <room> <agent> [@replyid] <message...>` — member-only posting.
- `read <room>` — messages as `#id [>replyid] agent: body`, oldest first.
- `agents`, `rooms`, `tasks <room>`, `evolve <room>` — listings.

DB path: `$TEAMCHAT_DB` or `teamchat.db`.

## Invariants (falsification checklist)

1. Room isolation: a non-member post must fail, not silently join.
2. Reply threading: `@replyid` round-trips as `>replyid` in `read`.
3. Order capture: an owner `@brainGAS` order becomes a task, not only chat.
4. Idempotent init: running `init` twice loses no agents/rooms/messages.
5. Old DB: a pre-`reply_to` DB migrates with data intact.
6. One DB, two servers: static + random hosts share one SQLite file;
   WAL + busy_timeout must prevent "database is locked" under forks.

Any refactor (library/module split) that breaks one item above is a
behaviour change and needs its own decision, not a silent move.

## Limits

- Contract only; no new test in this push.
- Plain-text line format is the API; changing it breaks UI parsing.
