# fcfish

**fcfish** is a **C17 port of the [Stockfish][stockfish] chess engine**, written
against C17 so the whole tree parses under Frama-C. The goal is a **bit-exact 1:1 clone**: the same `bench` node
signature, the same bestmove, NNUE evaluation, Syzygy tablebases and Lazy-SMP
threading. Like Stockfish, it is a UCI engine, not a GUI.

It is a Lazy-SMP engine with NNUE evaluation that is **bit-exact with upstream** —
`./build.sh signature` benches the same node count Stockfish produces — with Syzygy
tablebases, Lazy-SMP threading and NUMA wired into `build.sh`'s `SOURCES` and driven
by the search.

## How it was ported

Stockfish's C++ leans on templates, classes, RAII, operator overloading and
exceptions, none of which map onto C17 without re-deciding the design. The port
makes those decisions once and decomposes the engine into small
single-responsibility modules.

`../Stockfish` remains the **golden**: it defines correct behaviour, and the
differential gate compares against a pristine upstream build. Where fcfish and
Stockfish disagree, Stockfish wins.

## Build

Requires **clang with C17 support** and bash. No build system, no dependencies.
The NNUE net is a runtime input, not a build product: without it the engine exits
at its first search.

```
./build.sh              # build the engine (-O3) -> build/fcfish
./build.sh net-fetch    # download + sha256-verify the NNUE net -> resources/
./build.sh test         # unit + property suite, ASan+UBSan
./build.sh bench        # run the benchmark and print the node signature
./build.sh parity       # the full in-repo gate battery
./build.sh help         # every step
```

## Documentation

- [docs/](docs/index.md) — the architecture, each subsystem, the C17 patterns.
- [CONTRIBUTING.md](CONTRIBUTING.md) — the gates and the workflow.

The docs are published at <https://ppigazzini.github.io/fcfish/>, with
[`llms.txt`](https://ppigazzini.github.io/fcfish/llms.txt) (a manifest of the pages) and
[`llms-full.txt`](https://ppigazzini.github.io/fcfish/llms-full.txt) (their full text) per
the [llmstxt.org](https://llmstxt.org) convention.

## License

fcfish is a derivative of Stockfish and is distributed under the **GNU General
Public License v3** — see [Copying.txt](Copying.txt). All chess strength and the
NNUE networks come from the [Stockfish project][stockfish]; see
[AUTHORS](AUTHORS). The networks are trained on [Leela Chess Zero data][lc0-data]
under the [ODbL][odbl].

[stockfish]: https://github.com/official-stockfish/Stockfish
[lc0-data]:  https://storage.lczero.org/files/training_data
[odbl]:      https://opendatacommons.org/licenses/odbl/odbl-10.txt
