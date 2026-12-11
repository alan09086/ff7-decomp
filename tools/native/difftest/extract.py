#!/usr/bin/env python3
"""Print the NON_MATCHINGS bodies of some functions of one source file as a
translation unit of their own.

    extract.py src/mini/submar/submar.c func_800A3534 func_800A35F4 > out.c

For a source file the native compiler cannot build whole (submar.c has MIPS
inline assembly in other functions). The unit is the file's prelude (every
line before its first function: includes, types, externs, prototypes), then
referenced simple externs declared later in the file, then each body exactly
as the file has it: the lines between `#else` and the
matching `#endif` after the function's INCLUDE_ASM line. #line directives keep
the compiler's messages on the source lines. The native headers replace the
conflicting PS1 libc declarations. A function that has matched since its case
was written has no guard any more: its plain definition is taken instead.
"""
import re
import sys


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    path, funcs = sys.argv[1], sys.argv[2:]
    with open(path) as f:
        lines = f.read().split("\n")

    # The prelude: every line before the first function or INCLUDE_ASM line
    # (the includes, types, extern declarations and prototypes).
    first = re.compile(r"^(INCLUDE_ASM|#ifndef NON_MATCHINGS|[A-Za-z_].*\) \{$)")
    end = next((i for i, line in enumerate(lines) if first.match(line)), 0)
    # The native headers supply libc. The PS1 declarations conflict with
    # the host prototypes (puts, memcpy, ...); no tested body needs that file.
    prelude_lines = ["" if line.strip() == '#include "psxsdk/libc.h"' else line for line in lines[:end]]
    out = [f'#line 1 "{path}"'] + prelude_lines

    for func in funcs:
        pat = re.compile(r'^INCLUDE_ASM\("[^"]*",\s*' + re.escape(func) + r"\);")
        found = None
        for i, line in enumerate(lines):
            if pat.match(line) and i > 0 and lines[i - 1].strip() == "#ifndef NON_MATCHINGS":
                found = i
                break
        if found is None or lines[found + 1].strip() != "#else":
            # A body that matched since its case was written is a plain definition now.
            plain = re.compile(r"^[A-Za-z_].*\b" + re.escape(func) + r"\(.*\) \{$")
            start = next((i for i, line in enumerate(lines) if plain.match(line)), None)
            if start is None:
                sys.exit(f"extract.py: {path}: no guarded body or definition for {func}")
            depth = 0
            for j in range(start, len(lines)):
                depth += lines[j].count("{") - lines[j].count("}")
                if depth == 0:
                    break
            else:
                sys.exit(f"extract.py: {path}: no end of {func}")
            out.append(f'#line {start + 1} "{path}"')
            out.extend(lines[start:j + 1])
            continue
        depth = 0
        body = []
        for j in range(found + 2, len(lines)):
            s = lines[j].strip()
            if re.match(r"#\s*if", s):
                depth += 1
            elif re.match(r"#\s*endif", s):
                if depth == 0:
                    break
                depth -= 1
            body.append(lines[j])
        else:
            sys.exit(f"extract.py: {path}: no #endif after {func}")
        out.append(f'#line {found + 3} "{path}"')
        out.extend(body)

    # Guarded callers can use static helpers that the PS1 compiler inlines,
    # and a helper can call another. Preserve those source bodies in the
    # native test translation unit too, in source order.
    spans = {}
    for i, line in enumerate(lines):
        match = re.match(r"^static inline .*?\b([A-Za-z_]\w*)\([^;]*\) \{$", line)
        if not match:
            continue
        depth = 0
        for j in range(i, len(lines)):
            depth += lines[j].count("{") - lines[j].count("}")
            if depth == 0:
                spans[i] = (match.group(1), j)
                break
    selected = "\n".join(out)
    chosen = set()
    grew = True
    while grew:
        grew = False
        text = "\n".join([selected] + ["\n".join(lines[i:spans[i][1] + 1]) for i in chosen])
        for i, (name, j) in spans.items():
            if i not in chosen and name in text and lines[i] not in selected:
                chosen.add(i)
                grew = True
    helpers = []
    for i in sorted(chosen):
        helpers.extend([f'#line {i + 1} "{path}"'] + lines[i:spans[i][1] + 1])
    out.insert(end + 1, "\n".join(helpers))

    # Some files declare globals between functions. Include only simple
    # extern declarations referenced by the selected bodies, before the bodies.
    used = set(re.findall(r"\b[A-Za-z_]\w*\b", "\n".join(out[end + 1:])))
    extra = []
    prelude = "\n".join(lines[:end])
    for line in lines[end:]:
        if line.startswith("extern ") and line.endswith(";"):
            # The declared identifier is followed by [, (, or ;.
            declared = re.findall(r"\b([A-Za-z_]\w*)\s*(?:\[|\(|;)", line)
            if any(name in used for name in declared) and line not in prelude and line not in extra:
                extra.append(line)
    out.insert(end + 1, "\n".join(extra))
    print("\n".join(out))


if __name__ == "__main__":
    main()
