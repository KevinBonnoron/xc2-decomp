"""The duplicate check across functions skips two runs that no helper could hold: one call repeated with other
arguments, and a run that holds the header of a `switch`. The statements around them are judged as before.

python3 -m unittest discover -s tools/tests"""
import unittest

import test_quality_gate_release as release
from test_quality_gate_release import BLOCK, DUPLICATES

OFFSETS = [f'u32 {name}Offset = uniform.getBlockOffset("{name}");' for name in ("matrix", "color", "parameter", "texture")]
OPENING = ["Accessor owner(m_menuObject->unknown18);", "Accessor listener(handleOfListener);", "switch (event.unknown00) {", "case 1: {",
           "GfMenuObject::disableInput(listener.unknown10);", "}", "}"]


class ShareableRunTest(release.ReleaseIdiomTest):
    def test_one_call_repeated_with_other_arguments_is_not_a_duplicate(self):
        self.assertNotIn(DUPLICATES, self.gate([OFFSETS] * 6))

    def test_a_different_statement_among_the_calls_is_still_a_duplicate(self):
        mixed = ["uniform.setUseUniformBlock(blockName);"] + OFFSETS[:3]
        self.assertIn(DUPLICATES, self.gate([mixed] * 6))

    def test_a_repeated_nested_call_is_still_a_duplicate(self):
        nested = [f"value{i} = combine(computeState(owner, {i}), extra);" for i in (1, 1, 1, 1)]
        self.assertIn(DUPLICATES, self.gate([nested] * 6))

    def test_an_opening_with_a_switch_is_not_a_duplicate(self):
        self.assertNotIn(DUPLICATES, self.gate([OPENING] * 6))

    def test_a_block_inside_the_switch_is_still_a_duplicate(self):
        body = OPENING[:4] + BLOCK + ["}", "}"]
        self.assertIn(DUPLICATES, self.gate([body] * 6))

    def test_one_call_repeated_inside_one_function_is_still_reported(self):
        body = [f"m_table[{i}] = lookupBone(m_skeleton, {i});" for i in range(9)]
        self.assertIn("the same block repeats", self.gate([body]))


del release.ReleaseIdiomTest  # inherited for its fixture; its own module runs its tests

if __name__ == "__main__":
    unittest.main()
