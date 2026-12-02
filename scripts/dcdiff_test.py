#!/usr/bin/env python3
"""Regression tests for dcdiff.py, on hand-written `inspect --format=json -x` docs.

Stdlib-only unittest module, run directly (not part of any suite):

    python3 scripts/dcdiff_test.py
"""
import contextlib
import io
import unittest

from dcdiff import diff, sections


def sec(index, name, contents, length, data="", exports=(), ext=(), internal=()):
    return {"index": index, "name": name, "contents": contents, "length": length,
            "objectDataHex": data,
            "exports": [{"name": n, "offset": o} for n, o in exports],
            "externalRelocations": [{"address": a, "name": n, "addend": d, "fieldWidth": 4}
                                    for a, n, d in ext],
            "internalRelocations": [{"address": a, "sectionIndex": i, "addend": d}
                                    for a, i, d in internal]}


def run(a, b):
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        n = diff(sections({"sections": a}), sections({"sections": b}), "a", "b")
    return n, out.getvalue()


class SectionNameTest(unittest.TestCase):
    def test_long_bss_name_is_compared(self):
        a = [sec(0, "BSG", "data", 0x18, exports=[("_x", 0), ("_y", 4)])]
        b = [sec(0, "BSG", "data", 0x18, exports=[("_x", 0), ("_y", 8)])]
        n, out = run(a, b)
        self.assertEqual(n, 1)
        self.assertIn("[BSG] 1 symbol offset(s) differ", out)

    def test_split_label_is_a_difference(self):
        a = [sec(0, "BSG32", "data", 0x18, exports=[("_x", 0)])]
        b = [sec(0, "BSG32", "data", 0x18, exports=[("_x", 0), ("_y", 4)])]
        n, out = run(a, b)
        self.assertEqual(n, 1)
        self.assertIn("exported only by b: _y", out)

    def test_long_data_name_bytes(self):
        a = [sec(0, "DSG", "data", 4, "01020304")]
        b = [sec(0, "DSG", "data", 4, "01020305")]
        n, out = run(a, b)
        self.assertEqual(n, 1)
        self.assertIn("[DSG] data differs at 0x3", out)

    def test_code_by_attribute_not_name(self):
        a = [sec(0, "PSG", "code", 2, "0900"), sec(1, "CSG", "data", 2, "aaaa")]
        b = [sec(0, "PSG", "code", 2, "0b00"), sec(1, "CSG", "data", 2, "aaaa")]
        n, out = run(a, b)
        self.assertEqual(n, 0)
        self.assertIn("(code, differences expected)", out)
        self.assertIn("[CSG] match (2 bytes", out)

    def test_empty_data_section_is_an_error(self):
        a = [sec(0, "DSG32", "data", 0)]
        n, out = run(a, a)
        self.assertEqual(n, 1)
        self.assertIn("nothing compared", out)


class RelocTest(unittest.TestCase):
    def test_in_place_addend_equals_entry_addend(self):
        # compiler: addend in the slot; assembler: in the entry, slot zero
        a = [sec(0, "D", "data", 4, "08000000", internal=[(0, 1, None)]),
             sec(1, "B", "data", 16)]
        b = [sec(0, "D", "data", 4, "00000000", internal=[(0, 1, 8)]),
             sec(1, "B", "data", 16)]
        self.assertEqual(run(a, b)[0], 0)

    def test_addend_into_code_is_not_compared(self):
        a = [sec(0, "PSG", "code", 4, "00000000"),
             sec(1, "DSG", "data", 4, "00000000", internal=[(0, 0, 4)])]
        b = [sec(0, "PSG", "code", 4, "00000000"),
             sec(1, "DSG", "data", 4, "00000000", internal=[(0, 0, 8)])]
        self.assertEqual(run(a, b)[0], 0)

    def test_external_target_and_addend(self):
        a = [sec(0, "DSG", "data", 4, "00000000", ext=[(0, "_x", 0)])]
        b = [sec(0, "DSG", "data", 4, "00000000", ext=[(0, "_x", 4)])]
        n, out = run(a, b)
        self.assertEqual(n, 1)
        self.assertIn("reloc address(es) differ", out)


if __name__ == "__main__":
    unittest.main()
