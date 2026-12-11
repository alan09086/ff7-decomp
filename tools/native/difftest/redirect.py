#!/usr/bin/env python3
"""Generate native recorders and redirect body-object definitions and references.

The body compiler must disable inlining and IPA. Each renamed definition is
weak; the generated recorder is strong, including for same-file calls.
"""
import pathlib
import subprocess
import sys

manifest = pathlib.Path(__file__).with_name("stubs.def")
rows = [line.split() for line in manifest.read_text().splitlines() if line and not line.startswith("#")]
# A callee can have different call-site arities in separate source files.
# Preserve the established recorder names when the arity is unique.
counts = {}
source_counts = {}
for source, symbol, count in rows:
    count = int(count)
    if not 0 <= count <= 12:
        sys.exit(f"invalid argument count: {symbol}")
    key = source, symbol
    if key in source_counts and source_counts[key] != count:
        sys.exit(f"conflicting argument counts in {source}: {symbol}")
    source_counts[key] = count
    counts.setdefault(symbol, set()).add(count)


def recorder(symbol, count):
    suffix = f"_{count}" if len(counts[symbol]) > 1 else ""
    return f"dt_stub_{symbol}{suffix}"


if sys.argv[1] == "generate":
    print('#include "difftest.h"')
    seen = set()
    for source, symbol, count in rows:
        count = int(count)
        key = symbol, count
        if key in seen:
            continue
        seen.add(key)
        params = ", ".join(f"uint32_t a{i}" for i in range(count)) or "void"
        values = ", ".join(f"a{i}" for i in range(count)) or "0"
        print(f"uint64_t {recorder(symbol, count)}({params}) {{")
        print(f"    const uint32_t args[CALL_MAX_ARGS] = {{{values}}};")
        print(f'    return calls_native("{symbol}", args);')
        print("}")
else:
    source, obj = sys.argv[1:3]
    # Extracted entry points can also be stubbed callees in another object.
    entries = set(sys.argv[3:])
    for row_source, symbol, count in rows:
        if row_source == source and symbol not in entries:
            name = recorder(symbol, int(count))
            subprocess.run(["objcopy", f"--redefine-sym={symbol}={name}",
                            f"--weaken-symbol={name}", obj], check=True)
