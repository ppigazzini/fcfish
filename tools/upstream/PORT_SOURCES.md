# The oracle, and where the port started

This page is about building the reference binary the differential gates compare
against, and about one historical SHA. **The live pin is
[`UPSTREAM_BASE`](UPSTREAM_BASE)**, which `upstream_oracle.sh` reads; `./build.sh
sync-status` is what checks it against official-stockfish/Stockfish `master`.

## There is one reference tree, not two

The one tree pinned here is `../Stockfish`. `../zfish` is neither pinned nor
fcfish's port source, which is what [README.md](README.md) and
[AGENTS.md](../../AGENTS.md) say too.

fcfish was first ported FROM zfish, and **that relationship is over.** fcfish
ports from `../mcfish`, its C23 sibling — the one tree it carries a range from —
and [`mcfish_port.py`](mcfish_port.py) replays that range, taking its base from the
newest `Port mcfish <sha>.` line on HEAD rather than from a pin file. zfish,
`../rfish` and `../Stockfish`'s own `refish` branch are peers: none is a source,
none is pinned here, and `sync-status` mentions none of them. The sweeps run in BOTH
directions and the log does not say which. [README.md](README.md) carries those
rules and the evidence behind each one; do not re-derive them from this page.

There is no pin table here: a second copy of a number that already lives in
`UPSTREAM_BASE` is a number that can disagree with it, and did.

## Rebuilding the oracle

[`upstream_oracle.sh`](upstream_oracle.sh) archives the commit out of the golden's
object store, builds it into `../.upstream-oracle`, and installs it only if it benches
the `Bench:` upstream declares at or before that commit (a `--patch` build skips the
check). The golden's working tree and HEAD are not touched.
Every port shares the directory, and `--prune` deletes the builds of other commits.

The oracle is built at `ARCH=x86-64-sse41-popcnt` with `COMP=clang`. That
is correct for **node counts**, which are compiler-independent. An **instruction or
cost ratio** also needs the same toolchain on both sides: comparing a gcc-built oracle
against a clang-built fcfish measures the compilers. Set `ORACLE_ARCH` for the tier,
and see `FCFISH_ARCH` in [`../../build.sh`](../../build.sh) for holding
the ISA tier constant too.

## Where a port's decisions are written down

Not here. Each sync's pin-advance commit carries the whole range — what landed, what
had no counterpart, and why — because a hand-maintained register beside the code is
the thing that rots. `git log --grep='chore(upstream)'` finds
them, and `git log --grep=zfish --grep=rfish --grep=refish` finds what each sibling
sweep took and what it measured and refused.

A part of an upstream commit that needed nothing here is recorded there too. A
commit half-ported and silently is how a port stops being one.

## The one SHA on this page

fcfish's port began at Stockfish `ebcea3efe` (*VVLTC parameters tweak*,
2026-07-16). It is written short on purpose: `docs_cite.sh` matches a backticked
7–12 digit token, and a 40-character spelling would be checked by nothing. It is
kept as provenance. It is not an object in this repository: `cite-check` finds it
in the golden checkout `../Stockfish` and counts it among the citations resolved in
a sibling, one of [`docs_cite.sh`](../docs_cite.sh)'s four tiers.
