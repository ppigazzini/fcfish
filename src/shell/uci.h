// Own the UCI protocol transport and the command dispatch: read a line, route it,
// and print every byte the engine puts on the wire. The engine SESSION lives in
// engine.c (engine.h); this file holds no engine state of its own.
//
// This is the only zone that touches stdio. The engine emits through the sink this
// file installs via engine_set_output, which is what lets a gate drive a search and
// read its output without a subprocess.
//
// Upstream: uci.h:40 (class UCIEngine).

#ifndef FCFISH_UCI_H
#define FCFISH_UCI_H

// Read commands from stdin until `quit` or EOF. Handle ARGC/ARGV as a single
// command first, so `fcfish bench` and `fcfish "go depth 5"` work non-interactively.
void uci_loop(int argc, char **argv);

#endif  // FCFISH_UCI_H
