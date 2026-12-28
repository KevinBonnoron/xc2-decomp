"""The inline assembly rule of the quality gate catches every form of the statement and ignores the ".asm" file extension.

python3 -m unittest discover -s tools/tests"""
import importlib.util
import os
import unittest

PATH = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "quality_gate.py")
spec = importlib.util.spec_from_file_location("quality_gate", PATH)
quality_gate = importlib.util.module_from_spec(spec)
spec.loader.exec_module(quality_gate)
RULE = dict(quality_gate.FORBIDDEN)["inline asm"]


class InlineAsmTest(unittest.TestCase):
    def test_every_form_of_the_statement_is_reported(self):
        for line in ('asm("brk #1");', 'asm volatile("nop");', 'asm goto("b %l0" :::: label);', "asm", "asm {", 'asm volatile(".inst 0xe7ffdefe");', '__asm__ __volatile__("nop");', '__asm("nop");',
                     'register u64 value asm("x0");'):
            self.assertTrue(RULE.search(line), line)

    def test_the_file_extension_is_not_reported(self):
        for line in ('asmName += ".asm";', 'asmName.format("%s.asm", packName.c_str());', "GfComAsm *asmObj = getAsm();", '#include "gf/object/component/animation/gf_com_asm.h"'):
            self.assertFalse(RULE.search(line), line)


if __name__ == "__main__":
    unittest.main()
