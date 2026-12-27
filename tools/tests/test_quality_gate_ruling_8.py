"""A function whose comment cites ruling 8 of docs/decisions.md may repeat the statements of another one: it is listed for
the reviewer and not reported. The comment only covers its own function.

python3 -m unittest discover -s tools/tests"""
import unittest

import test_quality_gate_release as release
from test_quality_gate_release import BLOCK, DUPLICATES

CITED = ["// Ruling 8: written out; as a helper 84 of 90 instructions."] + BLOCK


class RulingEightTest(release.ReleaseIdiomTest):
    def write(self, path, content):
        super().write(path, content.replace("void Class0::method() {\n  // ABOVE", "// Repeats Class1::method (ruling 8).\nvoid Class0::method() {"))

    def test_functions_which_all_cite_the_ruling_are_listed(self):
        out = self.gate([CITED] * 3)
        self.assertNotIn(DUPLICATES, out)
        self.assertEqual(out.count("on purpose: Ruling 8: written out; as a helper 84 of 90 instructions."), 3)
        self.assertIn("0 problem(s)", out)

    def test_a_copy_without_the_comment_is_still_reported(self):
        out = self.gate([CITED, CITED, BLOCK])
        self.assertIn(DUPLICATES, out)
        self.assertIn("1 problem(s)", out)

    def test_the_comment_directly_above_counts(self):
        out = self.gate([["// ABOVE"] + BLOCK, CITED, CITED])
        self.assertIn("0 problem(s)", out)

    def test_another_ruling_does_not_count(self):
        self.assertIn(DUPLICATES, self.gate([["// Ruling 80, rulings 8."] + BLOCK] * 3))

    def test_the_word_in_a_string_does_not_count(self):
        self.assertIn(DUPLICATES, self.gate([['print("ruling 8");'] + BLOCK] * 3))

    def test_a_block_repeated_inside_one_function(self):
        self.assertIn("the same block repeats", self.gate([BLOCK * 3]))
        self.assertIn("0 problem(s)", self.gate_fresh([["// Ruling 8: three blocks."] + BLOCK * 3]))

    def test_the_forbidden_patterns_are_still_reported(self):
        self.assertIn("goto", self.gate([CITED + ["goto end;"]]))


if __name__ == "__main__":
    unittest.main()
