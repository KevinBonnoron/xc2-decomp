"""The duplicate check skips a function in which a change only renames names, and judges any other change as before.

python3 -m unittest discover -s tools/tests"""
import unittest

import test_quality_gate_release as release
from test_quality_gate_release import BLOCK, DUPLICATES, git


class RenameTest(unittest.TestCase):
    setUp = release.ReleaseIdiomTest.setUp
    write = release.ReleaseIdiomTest.write
    gate = release.ReleaseIdiomTest.gate

    def change(self, before, after):
        """Commit three copies of `before`, replace them with three copies of `after` and return the gate's output."""
        self.gate([before] * 3)
        self.base = git(self.root, "rev-parse", "HEAD").strip()
        return self.gate([after] * 3)

    def test_a_renamed_constant_and_member_are_not_a_change(self):
        before = BLOCK + ["m_mode = MODE_LINEAR;"]
        after = [line.replace("m_state", "m_unknown10") for line in BLOCK] + ["m_mode = MODE_UNKNOWN_1; // Inferred role: linear."]
        self.assertNotIn(DUPLICATES, self.change(before, after))

    def test_an_added_statement_is_a_change(self):
        self.assertIn(DUPLICATES, self.change(BLOCK, BLOCK + ["m_mode = MODE_LINEAR;"]))

    def test_a_changed_number_is_a_change(self):
        self.assertIn(DUPLICATES, self.change(BLOCK, [BLOCK[0].replace("1", "2")] + BLOCK[1:]))

    def test_another_called_function_is_a_change(self):
        self.assertIn(DUPLICATES, self.change(BLOCK, [line.replace("computeState", "computeOther") for line in BLOCK]))

    def test_a_name_replaced_in_one_place_only_is_a_change(self):
        after = [BLOCK[0].replace("m_owner", "m_other")] + BLOCK[1:]
        self.assertIn(DUPLICATES, self.change(BLOCK, after))

    def test_a_changed_member_initialiser_is_a_change(self):
        text = "".join(f"void Class{i}::method() {{\n" + "".join(f"  {line}\n" for line in BLOCK) + "}\n\n" for i in range(2))
        for value in ("0", "1"):
            self.write("src/new.cpp", text + f"Class2::Class2() : m_mode({value}) {{\n" + "".join(f"  {line}\n" for line in BLOCK) + "}\n")
            git(self.root, "add", "-A")
            git(self.root, "commit", "-q", "-m", "change")
        self.assertIn(DUPLICATES, release.subprocess.run([release.sys.executable, "-I", release.os.path.join(release.TOOLS, "quality_gate.py"), "HEAD~1", "HEAD"],
                                                         cwd=self.root, capture_output=True, text=True).stdout)

    def test_two_names_merged_into_one_are_a_change(self):
        after = [line.replace("m_extra", "m_state") for line in BLOCK]
        self.assertIn(DUPLICATES, self.change(BLOCK, after))


if __name__ == "__main__":
    unittest.main()
