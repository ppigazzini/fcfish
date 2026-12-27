# Where each golden came from

A golden is not automatically a reference. When it is regenerated from fcfish, it
is a **photograph of fcfish** — and it will pin a defect exactly as faithfully as it
pins correct behaviour, after which the gate passes *because* the engine is wrong.

That is not hypothetical here. `board.golden` and `errors.golden` were both
generated from fcfish and both pinned real divergences for as long as they existed:

- `board.golden` recorded a `d` output with **no `Checkers:` line**, which upstream
  always prints, and recorded fcfish silently accepting the illegal move `b4b6`
  and continuing.
- `errors.golden` recorded three invalid FENs each producing an identical start
  position and **no diagnostic at all**, where upstream names a reason and exits 1.

Both gates were green throughout.

## The audit, not this table, is the claim

A table asserting each golden's provenance would be **a claim no tool checks**.
`./build.sh golden-update` drives fcfish, so a resync that reaches for it quietly
converts oracle-derived goldens back into self-photographs while such a table goes
on saying otherwise. During the c5aef2bf1 sync that happened to six of the eight
goldens then in this directory.

`./build.sh golden-audit` ([`upstream_golden_audit.sh`](upstream_golden_audit.sh))
is the check. It drives the same `cases/*.uci` scripts through a **pristine upstream
build** and diffs the result against the committed golden, so the provenance is
re-derived on demand instead of remembered:

```
./build.sh golden-audit
  golden-audit: <n> agree, 0 differ, 0 missing, 1 not upstream's
  golden-audit: every golden matches what upstream itself produces
```

**Every golden a `cases/*.uci` script produces is upstream's own bytes**, `handshake`
excepted on one line and `numarefused` as a whole (both below); `signature.golden`, `tb_cursed.golden`'s node legs and
the gitignored `instr_budget.golden` are fcfish's own numbers, and `tb.golden` has
its own oracle regenerator (below). Standing the audit up found a real divergence on
its first run:
fcfish emitted the `go` line's processor and thread info strings only on the search
path, because the perft arm returned from inside the argument loop — so `go perft`
was missing two lines upstream prints. `chess960` and `perft` were green over that
for as long as it existed, because both were photographs.

**LOCAL**: the audit needs the pinned upstream tree and a built oracle, which a CI
clone of this repo alone does not carry. The `fcfish upstream check` workflow runs
it when dispatched, since that lane already clones the golden and builds the oracle.

## Regenerating one

Use `./build.sh golden-audit --write`. It writes what upstream produced, so the
golden it leaves behind is adjudicated by construction:

```sh
./build.sh golden-audit --write        # every case that differs
./build.sh golden-audit --write perft  # just this one
```

Then run `./build.sh golden` and read what it says: a golden re-derived from the
oracle turns red exactly where fcfish still has to change to match, which is the
information the regeneration exists to produce.

`./build.sh golden-update` drives **fcfish**, and refuses (exit 2) unless
`FCFISH_GOLDEN_UPDATE_FROM_FCFISH=1` is set. It is for a case upstream cannot be
driven through, and `numarefused` is the only one. Reaching for it in a resync is what
put six self-photographs in this directory.

`tb.golden` has its own regenerator, `./build.sh tb-update`, which runs the oracle
and refuses without the full 3-man set — there is no fcfish-derived path to it.

## `hashfail`: an upstream defect the golden outlived

`hashfail` drives `setoption name Hash value 999999` — a 976 GB table no host here
can back. fcfish prints upstream's own line on stderr and exits 1, which is what
the golden records and what the oracle produced when the case was written
(mcfish `64878c36`).

Between upstream `7ab49b9b` and `5cae0fab` the oracle **segfaulted** on it and the
audit read `hashfail` as differing with `exit=139`, because
`aligned_large_pages_alloc_with_hint` returned its mmap helper's result directly
and a failed `mmap` returns `MAP_FAILED` — the pointer value -1, which is truthy.
It was entered in the size registry, advised with `madvise` before any check, and
reached `TranspositionTable::resize`, whose null test saw a non-null pointer; the
first write to the table faulted. `5cae0fab` maps `MAP_FAILED` to `nullptr` before
the registry insert and moves the `madvise` behind the check, so the oracle prints
and exits 1 again and the audit agrees. fcfish does not reproduce it: its
`map_large_aligned` tests `MAP_FAILED` and returns `NULL`.

The episode is the reason the rule at the top of this page is worth its space. For
that window the golden was **right and the oracle was wrong**, so the one
correct action was to leave the golden alone: re-deriving it from the oracle would
have pinned a crash, and `golden-update` — which drives fcfish — would have pinned
fcfish's own answer as if nothing had been checked. Neither is adjudication. When
the audit reports a case as DIFFERS, find out which side is wrong before touching
either file; sometimes the answer is that upstream is, and the gate stays red until
upstream fixes it.

## `handshake`: the one legitimate substitution

`handshake` is derived from the oracle and then has exactly one line rewritten,
because exactly one line cannot be compared: fcfish is not named Stockfish, and
`normalize` rewrites the *banner* but not `id name`. Every other line — the option
order, every type, default and bound, the blank line upstream emits before the
first option — is upstream's own bytes. The audit performs the same substitution.

The substitution is the whole exception, and it must stay one `sed` on one
anchored line. Widen it and the gate stops comparing the option table, which is
the only thing it exists to compare. It is a **substitution and not a drop** on
purpose: the line's absence is still a diff.

## `numarefused`: the one case that is not upstream's

A `NumaPolicy` that names no usable topology is refused here, and the session goes on
under the policy accepted last. Upstream ends the process on it since `bdd7e18ed`, so
no script that sends one can be driven through the oracle. The case says so in its
first line, `# not upstream's: `, and the audit reports it without comparing it.

Upstream at `288d1d9fd` still answered the script, and its output is this golden but for
the defect that `bdd7e18ed` ends: each `Using` line after a refused value carried
` with NUMA node thread binding`, because the pool read that value back from the option.

## What `normalize` hides, and why that is dangerous

`normalize` drops no line. It elides the volatile fields (time, nps, the totals'
timing), replaces the identity banner, and keeps a line but elides its value where
the value is the machine (the toolchain, the processor list, the NUMA binding
suffix) or a declared gap: the NUMA `Network replica` line keeps its line and loses
its backing word, because fcfish holds the net in process memory and says
`Local memory.` where upstream maps it system-wide. That elision is the only thing
keeping the gap out of the goldens, so when replication lands, delete its
substitution from `normalize` FIRST and let the gate go red. A filter that outlives
its gap silently stops comparing real output; `./build.sh golden` already fails if
fcfish stops printing the line at all.

The audit shares `normalize` with the gate rather than restating it: both source
[`lib/normalize.sh`](lib/normalize.sh), the one definition. A second copy would
drift from the first exactly when it matters — when a gap closes and its
substitution must go. Sourcing a shared file cannot go stale the way a `sed`
extraction out of `build.sh` would, and the audit refuses to run if the file
defines no `normalize`.

## Driving the oracle: a case containing `go` needs pauses

The audit feeds each script to the oracle **line by line, with a settle after every
`go`**, and that is not incidental. fcfish waits a bounded search out before `quit`
and before every command that changes state or prints (`src/shell/uci.c` calls
`engine_end_search`; `setoption` stops the search instead), so the gate itself may
pipe a whole script in at once; upstream searches on another thread, and a piped
`go` is cut short by the next command and yields a depth-1 stub — so the comparison
records a truncated search on upstream's side and reads as a divergence.

This produced a false result here once already: `search` appeared to differ from the
oracle by two lines and was recorded as a self-photograph, when driving the oracle
properly shows it is byte-identical.

**A case whose `go` is UNBOUNDED cannot be represented here, and the failure looks
like an engine bug.** The two halves of the comparison drive differently on purpose:
the audit feeds the oracle line by line with a settle after each `go`, because
upstream searches on another thread; `./build.sh golden` pipes the whole script at
fcfish, because it does not need one. For a BOUNDED `go depth N` that asymmetry is
invisible — `engine_end_search` waits a bounded search out. For an unbounded one
(`go infinite`, or a `go mate N` with no other limit) the oracle gets its settle and
finishes while fcfish is stopped by the immediately following `quit`, so the golden
records a full search and the gate produces `nodes 0` and an empty `pv`.

That is the harness, not a divergence: driven with a settle, fcfish produces the
oracle's bytes exactly. Keep a case's `go` bounded — `go depth 5 mate 1` still
exercises the mate limit, stopping at depth 1 — or the case is not answerable by
this pair of drivers.

The other rig detail is **cwd**. Every gate runs fcfish from `resources/`, where
the net lives: fcfish embeds no net, so run from elsewhere it loads none unless a
copy sits beside the binary, and every evaluation-bearing case differs for a reason
that is not a divergence. The audit
runs the oracle from `resources/` too, so a relative path in a case resolves in the
same directory on both sides; the oracle itself embeds its default net.
