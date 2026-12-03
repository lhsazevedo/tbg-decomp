#!/usr/bin/env python3
"""Check symbol names, the public/private naming split, and header coverage.

Symbols are read from the built objects (not source) via `sh4objtest inspect`,
covering two object kinds so a name is checked wherever it is defined:
  - a decompiled unit's C object: a src/ unit's from the regular build
    (build/output/src/<unit>.obj), a naomi/src unit's from the NAOMI matching
    build (build/output_matching_naomi/naomi/src/<name>.obj, present once that
    build compiles the unit from C; NAOMI has no regular build),
  - that unit's archived `.src` assembled by the matching build
    (build/output_matching/asm/decompiled/<unit>.obj) -- this is where a
    STATIC private, or a symbol SHC inlined away, still has a real label.
`inspect --format=json` `debugSymbols` gives every defined symbol and, via its
`externalName`, whether it is exported -- i.e. public in the real program (a
plain build keeps STATIC private; a private only shows as exported under
UNIT_TESTING or a stray unconditional `.EXPORT`).

Naming rules (see AGENTS.md "Naming Conventions"):
  - public (exported) functions: `<ShortUnit><Name>_8c<hex6>`, PascalCase, where
    <ShortUnit> is the unit's PascalCase token declared with an `@unit` comment
    in its primary source (`/* @unit Pause */` in the `.c`, or `; @unit ...` in
    the `.src` of a still-assembly unit).
  - private (STATIC) functions: `<name>_8c<hex6>`, camelCase, lowercase first
    letter, no internal `_`.
  - either, not-yet-named: `FUN_8c<hex6>` or partially named
    `<ShortUnit>FUN_8c<hex6>` (e.g. CourseMenuFUN_8c017ef2).
  - public (exported) data: `var_`/`const_`/`init_` + word + `_8c<hex6>`, or the
    unnamed placeholder `{var,const,init}_8c<hex6>`, or `init_<Name>Segments`.
    Private data is out of scope: it includes address-less sub-arrays owned by a
    parent struct (the course PacFiles lists), addressed only through the parent.
  - a small allowlist of names with no address suffix (SDK-mirrored `main`,
    `scif_*`, ...; infra `serialprintf`; SDK inline `intArrayChecksum`) and
    `DEBUG_<Name>` (SERIAL_DEBUG string tables, compile-time only).
  - a library unit (SDK library code, `@library` in place of `@unit`) is
    exempt from all of the above: its symbols take the SDK's names verbatim.

The NAOMI game units (`naomi/<name>` entries of build.py's NAOMI_UNITS, built from
naomi/asm/<name>.src by `./build.py matching --version naomi` into
build/output_matching_naomi/naomi/asm/<name>.obj) are checked too, under the
raw-asm rule: function names are enforced only once the unit's `.src` declares
`; @unit <ShortUnit>`; data names always. The library-side gap units of
naomi/asm (not in NAOMI_UNITS) are SDK territory and skipped; the SDK units
NAOMI_UNITS does list are `@library`. NAOMI names carry
NAOMI addresses (load base 8c020000) or a Rev A name's DC address; both fit
`_8c<hex6>`.

A naomi/src unit gets every rule below a src/ unit does, from its C object in
the NAOMI matching build: `@unit` in its `.c`, header `naomi/src/<name>.h`,
owners of its externs resolved among that build's objects. That build defines
MATCHING, so an NM_STATIC function there is exported and checked as public; and
its `.c` and in-progress `.src` are never in one build, so the two are not
cross-checked (the tests run both objects under the same names instead).

Cross-checks the C object and archived `.src` object of each decompiled unit: a
rename keeps the `_8c<addr>` suffix, so at any address defined in both, the names
must agree (symbols present in only one -- SHC inlined a static, compiler data
layout -- are not drift).

Also checks that every public function compiled from a unit's `.c` file is
declared in the `.h` beside it (the unit's header must exist).

Also checks that no unit's `.c` file has a local top-level declaration of a
symbol defined elsewhere: every external symbol must come from an `#include`d
header instead (see AGENTS.md "Key Conventions"), since C does not check a
declaration against the real definition across translation units -- a
stale/wrong local one silently compiles and links as long as the name
matches. Ground truth is `sh4objtest inspect --format=json`'s `debugSymbols`:
a file-scope `Var`/`Func` entry with `fileNumber == 0` (the unit's own `.c`
file) and no `section`/`address` (no definition present in this object) is a
bare declaration, independent of whether the literal `extern` keyword was
used. Ownership of each such symbol is resolved the same way as everything
else here: by inspecting which compiled object actually exports that name
(`sh4objtest inspect --format=json`'s `sections[].exports`, covering both a
unit's `.obj` from C and its `.obj.src` sibling from decompiled asm). A
declaration for a symbol the object's own `sections[].externalRelocations`
list never references is flagged separately as dead code -- note SHC omits an
unreferenced extern from debug info entirely, so this dead-code check can only
rely on the relocation list, not `debugSymbols`.

Usage: scripts/check_naming.py [build/output/src glob roots...]
Env:   SH4OBJTEST=path/to/sh4objtest   (default: sh4objtest)
"""
import functools
import json
import os
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from build import UNITS, NAOMI_UNITS, SDKS, VERSIONS, c_source, library_units

SH4OBJTEST = os.environ.get("SH4OBJTEST", "sh4objtest")

EXTERN_DECL = re.compile(r"^extern\s+(?:[^(;]*\(\s*\*\s*([A-Za-z_][A-Za-z0-9_]*)\s*\)\s*\([^;]*\)"
                         r"|.*?\b([A-Za-z_][A-Za-z0-9_]*)\s*(?:\([^;]*\))?\s*(?:\[[^\]]*\])?)\s*;\s*$")
TRAILING_COMMENT = re.compile(r"\s*//.*$")

# Public functions carry the unit's PascalCase ShortUnit prefix + a PascalCase
# name (built per-unit below from the `@unit` tag). Private functions are a single
# camelCase word, lowercase first letter, no internal `_`. Both end in `_8c<hex6>`.
FUNC_PRIVATE_RE = re.compile(r"^[a-z][A-Za-z0-9]*_8c[0-9a-f]{6}$")
# not-yet-named originals: `FUN_8c<addr>`, or partially named `<ShortUnit>FUN_8c<addr>`
# (e.g. CourseMenuFUN_8c017ef2) -- exempt for both public and private.
FUNC_EXEMPT_RE = re.compile(r"^(?:[A-Z][A-Za-z0-9]*)?FUN_8c[0-9a-f]{6}$")
DATA_RE = re.compile(r"^(?:var|const|init)_[A-Za-z][A-Za-z0-9]*_8c[0-9a-f]{6}$")
DATA_UNNAMED_RE = re.compile(r"^(?:var|const|init)_8c[0-9a-f]{6}$")
DATA_SEGMENTS_RE = re.compile(r"^init_[A-Za-z][A-Za-z0-9]*Segments$")
# add-serial-logging skill: SERIAL_DEBUG-gated string tables, no address (compile-time only)
DEBUG_NAMES_RE = re.compile(r"^DEBUG_[A-Za-z][A-Za-z0-9]*$")

# `/* @unit Pause */` (in a .c) or `; @unit Pause` (in a .src): the unit's ShortUnit.
UNIT_TAG_RE = re.compile(r"@unit\s+(\S+)")
# `/* @library */` or `; @library`, in place of `@unit`: SDK library code.
LIBRARY_TAG_RE = re.compile(r"@library\b")
LIBRARY = "@library"   # a library unit's "ShortUnit": no naming rule applies
SHORTUNIT_RE = re.compile(r"^[A-Z][A-Za-z0-9]*$")
ADDR_SUFFIX_RE = re.compile(r"_8c([0-9a-f]{6})$")


def public_func_re(shortunit):
    return re.compile(r"^" + re.escape(shortunit) + r"[A-Z][A-Za-z0-9]*_8c[0-9a-f]{6}$")

# functions with no address suffix: SDK-mirrored names (compiler/linker enforce these
# are correct) plus hand-written infra/tooling and SDK-header inline helpers, neither
# of which corresponds to a decompiled game address.
NO_ADDR_ALLOWLIST = {
    "BupExit",
    "main",
    "scif_flush", "scif_getchar", "scif_init", "scif_isdata",
    "scif_putchar", "scif_puts",
    "serialprintf",
    "intArrayChecksum",
}

# symbols a local `extern` may legitimately name with no header available: defined
# by SDK code no SDK header declares (the startup, strt1.obj; a library member),
# not any project unit.
NO_HEADER_ALLOWLIST = {
    "_BSG_END",
    "syIntBrkRteRte",  # shinobi.lib(syIntChkIsr_); Sega's sources declare it locally
    # shinobi.lib(syIntIsr_), declared locally by Sega's syIntCtrl_.c
    "syIntNestCount",
    "syIntIntStack",
    "syIntISRRTE",
    "syIntISRRTE_Bottom",
    "syIntExpISRTop",
    "syIntExpISRBottom",
    "syIntExpMastISR",
    "syIntISRTop",
    "syIntISRBottom",
    "syIntMastISR",
    "syIntMasterISR",
    "syIntMasterISR_2",
    "syG2DmaSetProtect",  # shinobi.lib(sy_g2_dma_set_protect_); NAOMI's Syhw_ calls it
}


# Raw `sh4objtest inspect --format=json` output, cached per object so each
# object is only ever actually invoked once even though several unrelated call
# sites (the main scan, the header check, check_externs, ...) all want to look
# at it. A single JSON doc covers everything every inspect_* function below
# needs -- exports, external relocations, and debug symbols alike -- so there
# is no separate "-x" text-format cache to keep in sync with this one.
_JSON_CACHE = {}   # obj -> parsed doc of `inspect --format=json`

# Progress ticker: each first-time `inspect` call is the checker's real cost,
# so count against the full object set up front and print "n/total" as they
# happen, overwriting in place. Silent when stderr isn't a terminal (CI logs).
_progress = {"done": 0, "total": 0}


def _progress_tick(obj):
    if not _progress["total"] or not sys.stderr.isatty():
        return
    _progress["done"] += 1
    print(f"\rchecking symbols... {_progress['done']}/{_progress['total']} "
          f"({Path(obj).name})" + " " * 10, end="", file=sys.stderr)


def _inspect_json(obj):
    if obj not in _JSON_CACHE:
        txt = subprocess.run([SH4OBJTEST, "inspect", obj, "--format=json"],
                              capture_output=True, text=True, check=True).stdout
        # sh4objtest sometimes prints a "WARN: ..." diagnostic on stdout ahead
        # of the JSON doc itself (e.g. a debug-symbol chunk parse quirk) --
        # echo it so it stays visible, then skip straight to the object so it
        # doesn't break json.loads.
        brace = txt.index("{")
        if brace:
            print(txt[:brace], end="", file=sys.stderr)
        _JSON_CACHE[obj] = json.loads(txt[brace:])
        _progress_tick(obj)
    return _JSON_CACHE[obj]


def inspect_exports(obj):
    """Returns [(name_without_leading_underscore, kind)] for one object."""
    doc = _inspect_json(obj)
    out = []
    for sec in doc.get("sections", []):
        kind = "func" if sec.get("contents") == "code" else "data"
        for e in sec.get("exports", []):
            out.append((e["name"].lstrip("_"), kind))
    return out


def inspect_imports(obj):
    """Returns the set of symbol names (no leading underscore) an object's code
    actually references via external relocation -- ground truth for "is this
    extern used", independent of what's merely declared in the source."""
    doc = _inspect_json(obj)
    out = set()
    for sec in doc.get("sections", []):
        for r in sec.get("externalRelocations", []):
            out.add(r["name"].lstrip("_"))
    return out


def inspect_bare_declarations(obj):
    """Returns the set of file-scope Var/Func names that a unit's own `.c` file
    (debugSymbols fileNumber == 0, i.e. sourceFiles[0]) declares but never
    defines in this object (section/address both None). This is ground truth
    for "declared locally with no local definition" regardless of whether the
    declaration used the `extern` keyword -- a bare `void Foo(int);` with no
    `extern` is just as much a violation as `extern void Foo(int);`, and the
    old text-regex approach could only ever see the latter."""
    doc = _inspect_json(obj)
    out = set()
    for s in doc.get("debugSymbols", []):
        if (s["nesting"] == 0 and s["type"] in ("Var", "Func")
                and s["fileNumber"] == 0 and s["section"] is None):
            out.add(s["name"])
    return out


def inspect_defined(obj):
    """Returns [(bare_name, kind, is_public)] for every symbol DEFINED in this
    object, handling both compiler outputs:
      - shc (C): `debugSymbols` Func/Var with fileNumber == 0 and a section.
        `externalName` is set exactly when the symbol is exported (public); a
        STATIC symbol has it None.
      - asmsh (.src, -debug): `debugSymbols` Label whose name starts with `_`
        (a real C-ABI symbol, excluding local `LAB_`/anonymous labels) and has a
        section. `externalName` set == `.EXPORT`ed. code/data comes from the
        symbol's section index into `sections[].contents`.
    is_public is the object's own export state, so it reflects the real program:
    a plain build leaves STATIC private (not exported); a private symbol only
    surfaces as public in an object built with UNIT_TESTING (or a stray
    unconditional `.EXPORT` in a decompiled `.src`)."""
    doc = _inspect_json(obj)
    sec_kind = ["func" if s.get("contents") == "code" else "data"
                for s in doc.get("sections", [])]
    out = []
    for s in doc.get("debugSymbols", []):
        t, sect, name = s["type"], s["section"], s["name"]
        if t in ("Var", "Func"):
            if s["fileNumber"] != 0 or sect is None:
                continue
            out.append((name, "func" if t == "Func" else "data",
                        s["externalName"] is not None))
        elif t == "Label":
            if not name.startswith("_") or sect is None:
                continue
            kind = sec_kind[sect] if 0 <= sect < len(sec_kind) else "data"
            out.append((name[1:], kind, s["externalName"] is not None))
    return out


def naomi_shortunit(src_path):
    """The ShortUnit from a `; @unit <Token>` line in a naomi/asm `.src`,
    LIBRARY for `; @library`, or None."""
    text = src_path.read_text(encoding="shift_jis")
    if LIBRARY_TAG_RE.search(text):
        return LIBRARY
    m = UNIT_TAG_RE.search(text)
    return m.group(1) if m and SHORTUNIT_RE.match(m.group(1)) else None


def c_units(repo_root):
    """(unit, build output dir, C object) for every unit built from C: the
    regular build's src/ units and the naomi/src units the NAOMI matching build
    compiles."""
    units = [(u, repo_root / "build" / "output") for u in UNITS]
    units += [(u, repo_root / "build" / "output_matching_naomi")
              for u in NAOMI_UNITS + library_units("naomi") if u.startswith("naomi/")]
    out = [(u, root, root / c_source(u).with_suffix(".obj")) for u, root in units]
    return [(u, r, o) for u, r, o in out if o.is_file()]


def unit_shortunit(repo_root, unit):
    """Read a unit's `.c` and return (source_rel_path_str_or_None,
    shortunit_or_None, error_or_None). shortunit is LIBRARY for an `@library`
    unit; error is set when the `@unit` token is present but malformed."""
    src = repo_root / c_source(unit)
    if not src.is_file():
        return None, None, None
    text = src.read_text(encoding="shift_jis")
    rel = str(src.relative_to(repo_root))
    if LIBRARY_TAG_RE.search(text):
        return rel, LIBRARY, None
    m = UNIT_TAG_RE.search(text)
    if not m:
        return rel, None, None
    token = m.group(1)
    if not SHORTUNIT_RE.match(token):
        return rel, None, f"{rel}: `@unit {token}` is not a PascalCase token"
    return rel, token, None


def check_externs(repo_root, units):
    """Flags local top-level declarations of externally-defined symbols in a
    unit's `.c` file (see module docstring): each one should instead come
    from an #include'd header. Also flags the literal `extern` keyword used on
    a same-file forward declaration -- misleading style, since no cross-unit
    reference is actually involved there. `units` is c_units()'s list; each
    unit's symbols are owned among the objects of its own build."""
    owners = {}   # build output dir -> {symbol: owning object's stem}

    def symbol_owner(root):
        if root not in owners:
            # `*.obj.src` (an asm-listing dump from a second `shc -code=asm`
            # pass, used by scripts/bnc.sh) is text, not an object -- skip it.
            owners[root] = {}
            for obj in sorted(root.rglob("*.obj")):
                for name, _kind in inspect_exports(str(obj)):
                    owners[root].setdefault(name, obj.stem)
        return owners[root]

    violations = []
    for unit, root, obj_path in units:
        c_path = repo_root / c_source(unit)
        imported = inspect_imports(str(obj_path))
        bare_declared = inspect_bare_declarations(str(obj_path))

        extern_named = set()
        for line in c_path.read_text(encoding="shift_jis").splitlines():
            stripped = TRAILING_COMMENT.sub("", line.strip())
            if not stripped.startswith("extern "):
                continue
            m = EXTERN_DECL.match(stripped)
            if not m:
                violations.append(f"[{unit}] unparsed extern line: {stripped!r}")
                continue
            extern_named.add(m.group(1) or m.group(2))

        for name in sorted(extern_named | bare_declared):
            if name in NO_HEADER_ALLOWLIST:
                continue
            bare = name.lstrip("_")
            owner = symbol_owner(root).get(bare)
            has_extern_kw = name in extern_named
            label = f"local extern '{name}'" if has_extern_kw else f"local declaration of '{name}'"

            if owner == obj_path.stem:
                # Defined later in this same .c file -- a same-object call needs
                # no external relocation, so this isn't a cross-unit extern at
                # all. A plain forward declaration (no 'extern') is fine and
                # won't show up here at all; only the 'extern'-keyword style is
                # flagged, since it's misleading about where the symbol lives.
                if has_extern_kw:
                    violations.append(f"[{unit}] {label} redeclares a "
                                       f"function/variable defined later in this same "
                                       f"file -- use a plain forward declaration "
                                       f"(no 'extern'), see AGENTS.md Forward Declarations")
                continue

            if bare not in imported:
                # SHC drops an unreferenced extern from debug info entirely, so
                # a truly dead declaration never shows up in bare_declared --
                # `imported` (external relocations, independent of debug info)
                # is the only reliable signal for "is this actually used".
                violations.append(f"[{unit}] {label} is unused -- remove it")
            elif owner is None:
                violations.append(f"[{unit}] {label} -- owning unit unknown")
            else:
                violations.append(f"[{unit}] {label} -- move to {owner}.h")
    return violations


def check_symbol(name, kind, is_public, shortunit):
    """Returns a violation message for one defined symbol, or None if it conforms.
    `shortunit` is the owning unit's ShortUnit (LIBRARY, or None if untagged)."""
    if shortunit == LIBRARY:
        return None
    if kind == "data":
        # Only public (exported) data is in scope. A unit's private data includes
        # intentionally address-less sub-arrays owned by a parent struct (e.g.
        # init_<Name>Segments and the route/course PacFiles lists), addressed only
        # through the parent -- not a naming concern of their own.
        if not is_public:
            return None
        if (DATA_RE.match(name) or DATA_UNNAMED_RE.match(name)
                or DATA_SEGMENTS_RE.match(name) or DEBUG_NAMES_RE.match(name)):
            return None
        return f"data '{name}' does not match var_/const_/init_<Name>_8c<addr>"
    # func
    if name in NO_ADDR_ALLOWLIST or FUNC_EXEMPT_RE.match(name):
        return None
    if is_public:
        if shortunit is None:
            return (f"public function '{name}' but its unit has no "
                    f"`@unit <ShortUnit>` tag")
        if public_func_re(shortunit).match(name):
            return None
        return (f"public function '{name}' must be "
                f"{shortunit}<PascalCase>_8c<addr>")
    if FUNC_PRIVATE_RE.match(name):
        return None
    return (f"private function '{name}' must be camelCase <name>_8c<addr> "
            f"(lowercase first letter, no internal '_')")


def header_declares(header_text, name):
    return re.search(r"\b" + re.escape(name) + r"\s*\(", header_text) is not None


def sdk_include_dirs(unit):
    """The include dirs of the SDK a unit is built with."""
    sdk = SDKS[VERSIONS["naomi" if unit.startswith("naomi/") else "orig"].sdk]
    root = os.environ.get(sdk.env)
    if not root:
        sys.exit(f"{sdk.env} is not set; check_naming reads that SDK's headers")
    return [Path(root) / i for i in sdk.includes]


@functools.lru_cache(maxsize=None)
def _sdk_header(include_dir, lower_name):
    """The text of an SDK header (names are case-insensitive, as on Windows)."""
    found = _sdk_dir(include_dir).get(lower_name)
    return found.read_text(encoding="shift_jis", errors="replace") if found else None


@functools.lru_cache(maxsize=None)
def _sdk_dir(include_dir):
    return {f.name.lower(): f for f in include_dir.iterdir()}


def header_with_sdk_includes(header_path, include_dirs):
    """A unit header's text plus that of the SDK headers it `#include <...>`s,
    followed through their own includes: an SDK library unit's interface is
    its SDK header."""
    parts, seen = [], set()
    def add(text):
        parts.append(text)
        for name in re.findall(r"^\s*#\s*include\s*<([^>]+)>", text, re.M):
            if name.lower() in seen:
                continue
            seen.add(name.lower())
            for d in include_dirs:
                found = _sdk_header(d, name.lower())
                if found is not None:
                    add(found)
                    break
    add(header_path.read_text(encoding="shift_jis"))
    return "\n".join(parts)


def main():
    repo_root = Path(__file__).resolve().parent.parent
    obj_root = repo_root / "build" / "output" / "src"
    units = c_units(repo_root)
    # Archived `.src` of decompiled units, assembled by the matching build. This is
    # where a unit's original disassembly symbols live (incl. STATIC privates and
    # SHC-inlined ones that never get a standalone symbol in the C object), so we
    # check symbol names here too, not just in the C object.
    src_root = repo_root / "build" / "output_matching" / "asm" / "decompiled"
    if not obj_root.is_dir() or not any(obj_root.rglob("*.obj")):
        sys.exit(f"No objects found under {obj_root} -- run `./build.py` first")
    objs = [o for _u, _r, o in units]

    header_cache = {}
    violations = []
    naming_v = set()  # symbol/drift/tag violations, deduped across the .c and .src objects

    su_cache = {}
    def shortunit(unit):
        if unit not in su_cache:
            _rel, su, err = unit_shortunit(repo_root, unit)
            if err:
                naming_v.add(f"[{Path(unit).name}] {err}")
            su_cache[unit] = su
        return su_cache[unit]

    # Naming rules, applied per defined symbol of every object:
    #  - decompiled C object + its archived `.src` object: full defined set (the
    #    object's own export state gives each symbol's public/private status).
    # deduped: a symbol wrong the same way in both the .c and .src objects (e.g. a
    # private in both) reports once.
    def scan(obj, symbols, su):
        for name, kind, is_public in symbols:
            msg = check_symbol(name, kind, is_public, su)
            if msg:
                naming_v.add(f"[{obj.stem}] {msg}")

    src_objs = sorted(src_root.glob("*.obj")) if src_root.is_dir() else []
    # NAOMI game units (raw asm): function names are enforced only once tagged.
    naomi_root = repo_root / "build" / "output_matching_naomi" / "naomi" / "asm"
    naomi_objs = [(naomi_root / f"{u.split('/', 1)[1]}.obj",
                   repo_root / "naomi" / "asm" / f"{u.split('/', 1)[1]}.src")
                  for u in NAOMI_UNITS if u.startswith("naomi/")]
    naomi_objs = [(o, s) for o, s in naomi_objs if o.is_file()]
    _progress["total"] = len(objs) + len(src_objs) + len(naomi_objs)
    naomi_checked = 0

    stem_unit = {o.stem: u for u, _r, o in units}
    for unit, _root, obj in units:
        scan(obj, inspect_defined(str(obj)), shortunit(unit))
    for obj in src_objs:
        scan(obj, inspect_defined(str(obj)),
             shortunit(stem_unit[obj.stem]) if obj.stem in stem_unit else None)

    for obj, src in naomi_objs:
        su = naomi_shortunit(src)
        for name, kind, is_public in inspect_defined(str(obj)):
            if kind == "func" and su is None:
                continue
            naomi_checked += 1
            msg = check_symbol(name, kind, is_public, su)
            if msg:
                naming_v.add(f"[naomi/{obj.stem}] {msg}")

    # Cross-check the C object and the archived `.src` object of each decompiled
    # unit: a rename keeps the `_8c<addr>` suffix, so at any address defined in
    # both, the names must agree. Symbols present in only one object (SHC inlined a
    # static; compiler-specific data layout) are skipped -- not drift.
    c_objs = {o.stem: o for o in objs}
    for src_obj in src_objs:
        c_obj = c_objs.get(src_obj.stem)
        if c_obj is None:
            continue
        def by_addr(o):
            d = {}
            for n, _k, _p in inspect_defined(str(o)):
                m = ADDR_SUFFIX_RE.search(n)
                if m:
                    d[m.group(1)] = n
            return d
        c_map, s_map = by_addr(c_obj), by_addr(src_obj)
        for addr in sorted(c_map.keys() & s_map.keys()):
            if c_map[addr] != s_map[addr]:
                naming_v.add(f"[{src_obj.stem}] symbol at 8c{addr} differs: "
                             f".c has '{c_map[addr]}', .src has '{s_map[addr]}' "
                             f"-- rename both")

    for unit, _root, obj_path in units:
        header_path = repo_root / c_source(unit).with_suffix(".h")
        header_rel = header_path.relative_to(repo_root)
        funcs = [n for n, k in inspect_exports(str(obj_path))
                 if k == "func" and n not in NO_ADDR_ALLOWLIST]
        if not funcs:
            continue
        if not header_path.is_file():
            violations.append(f"[{unit}] has public functions but no {header_rel}")
            continue
        if header_path not in header_cache:
            header_cache[header_path] = header_with_sdk_includes(header_path, sdk_include_dirs(unit))
        header_text = header_cache[header_path]
        for name in funcs:
            if not header_declares(header_text, name):
                violations.append(f"[{unit}] public function '{name}' not declared in {header_rel}")

    violations.extend(check_externs(repo_root, units))
    violations = sorted(naming_v) + violations

    if _progress["total"] and sys.stderr.isatty():
        print("\r" + " " * 60 + "\r", end="", file=sys.stderr)

    if violations:
        print(f"{len(violations)} naming/header violation(s):\n")
        for v in violations:
            print(f"  {v}")
        sys.exit(1)

    print(f"OK: {len(objs)} object(s) + {len(naomi_objs)} NAOMI unit(s) "
          f"({naomi_checked} symbols) checked, no violations")


if __name__ == "__main__":
    main()
