#!/usr/bin/env python3
"""List C forms that build the same PS1 bytes and do the wrong thing natively.

    python3 tools/native/native-forms.py out.tsv [--native] [src/x.c ...]

Run it on the host, not in the build container: it needs libclang
(/usr/lib/libclang.so, the Arch `clang` package) and `bin/str`. With no files
it reads every C file under src/ except src/pc/; `--native` keeps the files
that CMakeLists.txt builds natively.

Each file is parsed twice. The PS1 parse (mipsel, include/psxsdk) and the
native parse (i386, PSY-Z headers, __psyz) give each record type two layouts.
A record whose size or field offsets differ is a *differing* record: every
GPU primitive differs, since PSY-Z's tag is 8 bytes, and so does any struct
that holds one. Then the native parse is searched for:

    A  a cast of a pointer to a differing record to a raw pointer or integer
       ((u8*)prim + 0x28, (u_long*)buffer + 0x3C);
    B  a computed address cast to a pointer to a differing record
       ((LINE_F4*)((u8*)zone + 0x9800));
    C  a raw pointer moved by a constant equal to the PS1 size of a differing
       record (p = (u8*)p + 0x40 after a DR_ENV);
    X  a multiply or shift by such a size inside address arithmetic
       (count * 0x28 for POLY_GT3 packets);
    M  memcpy, memset or bcopy with such a size;
    L  a pointer cut to 24 bits for a hand-written ordering-table link;
    O  an ordering-table entry for addPrim, AddPrim or AddPrims reached
       through a pointer to words (&((u_long*)ot)[z], (u32*)ot + z, &ot[z]
       with u_long** ot): a PSY-Z entry has 8 bytes, so the step lands
       between entries; or an entry loaded as a link (addPrim(ot[z], p)
       with u_long** ot), which natively reads 4 bytes of an 8-byte entry;
    U  a local that clang says is read before it is set;
    F  a call that passes fewer arguments than the function's definition
       in the same file takes (a K&R declaration lets it compile): on the
       PS1 the rest stay in a0-a3 from the caller, natively they are
       whatever the stack holds.

A hit is a lead, not a verdict. Most C and X hits step through file data whose
format is fixed, and many A hits store a pointer as an integer. Fixes keep the
PS1 bytes (sizeof, &array[i], a typed member) or go under PLATFORM_PSYZ.
docs/native/native-forms.md has the triage of 2026-10-27.
"""
import os
import pathlib
import re
import subprocess
import sys

import clang.cindex as ci

ci.Config.set_library_file('/usr/lib/libclang.so')
K = ci.CursorKind
T = ci.TypeKind
BO = ci.BinaryOperator
COPY = {'memcpy', 'memmove', 'bcopy', 'memset', 'bzero', '__builtin_memcpy', '__builtin_memset'}
LINK = re.compile(r'\((u32|u_long|s32|long|unsigned long)\)\s*&?\s*[A-Za-z_][\w>.\[\]-]*\s*&\s*0x(00)?FFFFFF\b')
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
# tools/psyz is a submodule that only the main tree checks out; a unit clone
# reads the main tree's copy.
PSYZ = os.environ.get('FF7_PSYZ_INCLUDE', os.path.join(REPO, 'tools/psyz/psyz/include'))
if not os.path.isdir(PSYZ):
    PSYZ = str(pathlib.Path(__file__).resolve().parents[2] / 'tools/psyz/psyz/include')
# libclang finds its own headers (stddef.h) only through the driver's resource dir.
RES = subprocess.run(['clang', '-print-resource-dir'], capture_output=True, text=True).stdout.strip()


def args(cfg, d):
    if cfg == 'ps1':
        return ['--target=mipsel-unknown-linux-gnu', '-m32', '-nostdinc', '-Iinclude',
                '-Iinclude/psxsdk', '-I' + d, '-DUSE_INCLUDE_ASM', '-DFF7_STR', '-Wno-everything']
    return ['--target=i386-linux-gnu', '-m32', '-resource-dir', RES, '-Iinclude', '-Isrc/pc',
            '-I' + PSYZ, '-I' + d, '-DSKIP_ASM=1', '-DNON_MATCHINGS',
            '-DFF7_STR', '-DPLATFORM_PSYZ', '-D__psyz', '-fcommon', '-Wno-everything',
            '-Wuninitialized', '-Wsometimes-uninitialized']


def rec_name(decl, tdmap):
    if decl.spelling and '(' not in decl.spelling and 'unnamed' not in decl.spelling:
        return decl.spelling
    loc = decl.location
    return tdmap.get((str(loc.file), loc.line, loc.column))


def layouts(tu):
    tdmap = {}
    for c in tu.cursor.walk_preorder():
        if c.kind == K.TYPEDEF_DECL:
            u = c.underlying_typedef_type.get_canonical()
            if u.kind == T.RECORD:
                d = u.get_declaration()
                tdmap.setdefault((str(d.location.file), d.location.line, d.location.column), c.spelling)
    recs = {}
    for c in tu.cursor.walk_preorder():
        if c.kind in (K.STRUCT_DECL, K.UNION_DECL) and c.is_definition():
            name = rec_name(c, tdmap)
            if not name:
                continue
            fields = [(f.spelling, c.type.get_offset(f.spelling))
                      for f in c.get_children() if f.kind == K.FIELD_DECL and f.spelling]
            recs.setdefault(name, (c.type.get_size(), fields))
    return recs, tdmap


def differs(a, b):
    fb = dict(b[1])
    for n, o in a[1]:
        if fb.get(n) != o:
            return f'{n} at {o // 8}, natively {(fb.get(n) or -8) // 8}; size {a[0]}, natively {b[0]}'
    if a[0] != b[0]:
        return f'size {a[0]}, natively {b[0]}'
    return None


def strip(c):
    while c is not None and c.kind in (K.UNEXPOSED_EXPR, K.PAREN_EXPR):
        ch = list(c.get_children())
        if len(ch) != 1:
            break
        c = ch[0]
    return c


def stripcasts(c):
    while c is not None and c.kind in (K.UNEXPOSED_EXPR, K.PAREN_EXPR, K.CSTYLE_CAST_EXPR):
        ch = [x for x in c.get_children() if x.kind != K.TYPE_REF]
        if not ch:
            break
        c = ch[-1]
    return c


def rec_of(ty, tdmap):
    ty = ty.get_canonical()
    if ty.kind == T.POINTER:
        p = ty.get_pointee().get_canonical()
    elif ty.kind in (T.CONSTANTARRAY, T.INCOMPLETEARRAY):
        p = ty.get_array_element_type().get_canonical()
    else:
        return None
    return rec_name(p.get_declaration(), tdmap) if p.kind == T.RECORD else None


def untyped(ty):
    ty = ty.get_canonical()
    return ty.kind == T.POINTER and ty.get_pointee().get_canonical().kind != T.RECORD


def const_val(c):
    toks = [t.spelling for t in c.get_tokens()]
    if not toks or 'sizeof' in toks:
        return None
    expr = []
    for t in toks:
        if t[0].isdigit():
            expr.append(t.rstrip('uUlL'))
        elif t in ('+', '-', '*', '(', ')', '<<', '>>', '|', '&'):
            expr.append(t)
        else:
            return None
    try:
        v = eval(' '.join(expr), {})
    except BaseException:
        return None
    return v if isinstance(v, int) else None


INTS = (T.INT, T.UINT, T.LONG, T.ULONG, T.SHORT, T.USHORT, T.CHAR_S, T.SCHAR, T.UCHAR, T.CHAR_U, T.LONGLONG,
        T.ULONGLONG, T.VOID)


def word_ptr(ty):
    """A pointer to (or an array of) words: integers, or pointers, which are
    4 bytes in the 32-bit build (u_long** ot)."""
    ty = ty.get_canonical()
    if ty.kind == T.POINTER:
        el = ty.get_pointee().get_canonical()
    elif ty.kind in (T.CONSTANTARRAY, T.INCOMPLETEARRAY):
        el = ty.get_array_element_type().get_canonical()
    else:
        return False
    return el.kind in INTS or el.kind == T.POINTER


def link_read(e):
    """True when e loads an entry of a table of pointers (ot[i] with u_long**
    ot): the PS1 reads the entry's link word and adds after the packet it
    names. Natively that word is the tag of an 8-byte entry."""
    e = strip(e)
    if e is not None and e.kind == K.CSTYLE_CAST_EXPR:
        e = stripcasts(e)
    if e is None or e.kind != K.ARRAY_SUBSCRIPT_EXPR:
        return False
    base = strip(list(e.get_children())[0])
    bt = base.type.get_canonical()
    if bt.kind == T.POINTER:
        el = bt.get_pointee().get_canonical()
    elif bt.kind in (T.CONSTANTARRAY, T.INCOMPLETEARRAY):
        el = bt.get_array_element_type().get_canonical()
    else:
        return False
    return el.kind == T.POINTER


def word_step(e):
    """True when e reaches an address by indexing or adding to a pointer to
    words, or by integer arithmetic cast to a pointer."""
    e = strip(e)
    if e is None:
        return False
    if e.kind == K.CSTYLE_CAST_EXPR:
        inner = stripcasts(e)
        if inner is not None and inner.kind == K.BINARY_OPERATOR and inner.binary_operator in (BO.Add, BO.Sub):
            return True
        return word_step(inner)
    if e.kind == K.UNARY_OPERATOR and toktext(e).startswith('&'):
        ch = [strip(x) for x in e.get_children()]
        if ch and ch[0].kind == K.ARRAY_SUBSCRIPT_EXPR:
            return word_ptr(list(ch[0].get_children())[0].type)
        return False
    if e.kind == K.BINARY_OPERATOR and e.binary_operator in (BO.Add, BO.Sub):
        return any(word_ptr(x.type) for x in e.get_children())
    return False


def toktext(c):
    return ''.join(t.spelling for t in c.get_tokens())


def scan(f, mirror, rows):
    d = os.path.dirname(f)
    m = os.path.join(mirror, f)
    os.makedirs(os.path.dirname(m), exist_ok=True)
    with open(f, 'rb') as src, open(m, 'wb') as dst:
        subprocess.run([os.path.join(REPO, 'bin/str')], stdin=src, stdout=dst, check=True)
    lines = open(m, encoding='latin-1').read().split('\n')
    idx = ci.Index.create()
    tp = idx.parse(m, args('ps1', d))
    tn = idx.parse(m, args('nat', d))
    for cfg, tu in (('PS1', tp), ('native', tn)):
        for dg in tu.diagnostics:
            if dg.severity >= ci.Diagnostic.Fatal:
                print(f'{f}: {cfg} parse stopped: {dg.spelling}', file=sys.stderr)
    lp, _ = layouts(tp)
    ln, tdn = layouts(tn)
    diff = {n: r for n, v in lp.items() if n in ln for r in [differs(v, ln[n])] if r}
    sizes = {}
    for n in diff:
        sizes.setdefault(lp[n][0], []).append(n)

    def add(c, kind, what, note):
        rows.append((f, c.location.line, kind, what, note, lines[c.location.line - 1].strip()[:160]))

    def size_hit(c, kind, nbytes):
        if nbytes in sizes and nbytes >= 8:
            add(c, kind, '/'.join(sizes[nbytes][:4]), f'{nbytes} bytes')

    otlines = set()

    def ot_hit(c, a):
        if c.location.line in otlines:
            return
        if word_step(a):
            otlines.add(c.location.line)
            add(c, 'O', 'OT_TYPE', 'an 8-byte entry natively')
        elif link_read(a):
            otlines.add(c.location.line)
            add(c, 'O', 'OT_TYPE', 'an entry read as a link: OT_ENTRY_LINK')

    def visit(c, anc):
        here = c.location.file and str(c.location.file) == m
        if here and c.kind == K.CSTYLE_CAST_EXPR and rec_of(c.type, tdn) == 'P_TAG':
            # addPrim(ot, p) expands to setaddr(p, getaddr(ot)), setaddr(ot, p)
            ch = [x for x in c.get_children() if x.kind != K.TYPE_REF]
            if ch and toktext(ch[-1]).startswith('(') and 'addPrim' in lines[c.location.line - 1]:
                ot_hit(c, ch[-1])
        if here and c.kind == K.CALL_EXPR and c.referenced is not None and c.referenced.kind == K.FUNCTION_DECL:
            fd = c.referenced.get_definition()
            if fd is not None:
                want = len(list(fd.get_arguments()))
                got = len(list(c.get_arguments()))
                if got < want:
                    add(c, 'F', c.spelling, f'{got} of {want} arguments; the rest are a0-a3 on the PS1')
        if here and c.kind == K.CALL_EXPR and c.spelling in ('AddPrim', 'AddPrims'):
            a = list(c.get_arguments())
            if a:
                ot_hit(c, a[0])
        if here and c.kind == K.CSTYLE_CAST_EXPR:
            ch = [x for x in c.get_children() if x.kind != K.TYPE_REF]
            st = c.extent.start
            # A cast written in this file starts with '('; one from a macro
            # expansion starts at the macro's name.
            written = (st.file and str(st.file) == m and
                       lines[st.line - 1][st.column - 1:st.column] == '(')
            if ch and written:
                s = strip(ch[-1])
                srec, drec = rec_of(s.type, tdn), rec_of(c.type, tdn)
                if drec not in ('P_TAG', 'P_CODE', 'OT_TYPE'):
                    if srec in diff and drec != srec:
                        add(c, 'A', srec, diff[srec])
                    elif drec in diff and srec != drec and s.kind in (K.BINARY_OPERATOR, K.INTEGER_LITERAL):
                        add(c, 'B', drec, diff[drec])
        elif here and c.kind in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR):
            op = c.binary_operator
            ch = list(c.get_children())
            if len(ch) == 2 and op == BO.Assign:
                rhs = stripcasts(ch[1])
                if rhs is not None and rhs.kind == K.BINARY_OPERATOR and rhs.binary_operator in (BO.Add, BO.Sub):
                    a, b = list(rhs.get_children())
                    if (toktext(stripcasts(a)) == toktext(ch[0]) and untyped(a.type)
                            and untyped(stripcasts(a).type)):
                        v = const_val(b)
                        if v is not None:
                            ps = a.type.get_canonical().get_pointee().get_size()
                            size_hit(c, 'C', abs(v) * (ps if ps > 0 else 1))
            elif len(ch) == 2 and op in (BO.AddAssign, BO.SubAssign):
                if untyped(ch[0].type) and untyped(stripcasts(ch[0]).type):
                    v = const_val(ch[1])
                    if v is not None:
                        ps = ch[0].type.get_canonical().get_pointee().get_size()
                        size_hit(c, 'C', abs(v) * (ps if ps > 0 else 1))
            elif len(ch) == 2 and op in (BO.Mul, BO.Shl):
                ptrctx = any(a.type.get_canonical().kind == T.POINTER and
                             a.kind in (K.CSTYLE_CAST_EXPR, K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR)
                             for a in anc[-4:])
                for k in ch:
                    v = const_val(k)
                    if v is not None and ptrctx:
                        size_hit(c, 'X', v if op == BO.Mul else (1 << v if 0 <= v < 31 else 0))
        elif here and c.kind == K.CALL_EXPR and c.spelling in COPY:
            for a in c.get_arguments():
                v = const_val(a)
                if v is not None:
                    size_hit(c, 'M', v)
        for ch in c.get_children():
            visit(ch, anc + [c])

    for top in tn.cursor.get_children():
        if top.location.file and str(top.location.file) == m and top.kind == K.FUNCTION_DECL:
            visit(top, [])
    for dg in tn.diagnostics:
        if dg.location.file and str(dg.location.file) == m and 'uninitialized' in dg.option:
            rows.append((f, dg.location.line, 'U', '', dg.spelling[:120], lines[dg.location.line - 1].strip()[:160]))
    # A link in the PS1 branch of a PLATFORM_PSYZ test is the PS1 code; skip it.
    stack = []
    for n, line in enumerate(open(f, encoding='latin-1').read().split('\n'), 1):
        t = line.strip()
        if t.startswith('#if'):
            stack.append({'#ifdef PLATFORM_PSYZ': True, '#ifndef PLATFORM_PSYZ': False}.get(t.split('//')[0].strip()))
        elif t.startswith('#else') and stack and stack[-1] is not None:
            stack[-1] = not stack[-1]
        elif t.startswith('#endif') and stack:
            stack.pop()
        elif LINK.search(line) and False not in stack:
            rows.append((f, n, 'L', '', '24-bit link', t[:160]))


def native_files():
    out = []
    for line in open(os.path.join(REPO, 'CMakeLists.txt')):
        line = line.strip()
        if line.startswith('src/') and line.endswith('.c') and not line.startswith('src/pc/'):
            out.append(line)
    return out


def main():
    argv = sys.argv[1:]
    out = argv.pop(0)
    native = '--native' in argv
    files = [a for a in argv if a != '--native']
    os.chdir(REPO)
    if not files:
        files = sorted(os.path.join(dp, n) for dp, _, ns in os.walk('src') for n in ns
                       if n.endswith('.c') and not dp.startswith('src/pc'))
    if native:
        keep = set(native_files())
        files = [f for f in files if f in keep]
    mirror = os.path.join(os.path.dirname(os.path.abspath(out)), 'native-forms-mirror')
    rows = []
    for f in files:
        scan(f, mirror, rows)
    with open(out, 'w') as o:
        for r in rows:
            o.write('\t'.join(map(str, r)) + '\n')
    counts = {}
    for r in rows:
        counts[r[2]] = counts.get(r[2], 0) + 1
    print(f'{len(files)} files, {len(rows)} hits: ' + ' '.join(f'{k} {counts[k]}' for k in sorted(counts)))


if __name__ == '__main__':
    main()
