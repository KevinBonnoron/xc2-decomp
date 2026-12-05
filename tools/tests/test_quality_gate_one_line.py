"""The function extents of the quality gate: a definition written on one line (`X() : a(0) {}`, with or without a
member-initialiser list) ends at its closing brace, so a change to it is not read together with the next function.

python3 -m unittest discover -s tools/tests"""
import os
import subprocess
import sys
import tempfile
import unittest

TOOLS = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
DUPLICATES = "functions share a block of statements"

# Four statements, each longer than the gate's triviality limit, so that three copies are reported.
BLOCK = [
    "m_state = computeState(m_owner, 1);",
    "m_result = combineResults(m_state, m_extra);",
    "notifyOwner(m_owner, m_result);",
    "m_flags = finishFlags(m_result, m_state);",
]


def git(root, *args):
    return subprocess.run(["git", "-C", root, *args], check=True, capture_output=True, text=True).stdout


def function(name, body):
    return f"void {name}() {{\n" + "".join(f"  {line}\n" for line in body) + "}\n\n"


class OneLineDefinitionTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = self.tmp.name
        git(self.root, "init", "-q", "-b", "main")
        git(self.root, "config", "user.email", "ci@example.com")
        git(self.root, "config", "user.name", "ci")
        # the gate greps the tree for destructor definitions and fails when there is none
        self.write("src/base.cpp", "Base::~Base() {}\n")
        # the block is already written out in two functions; a third copy would be reported
        self.write("src/others.cpp", function("Other1::method", BLOCK) + function("Other2::method", BLOCK))
        self.writes = 0

    def write(self, path, content):
        full = os.path.join(self.root, path)
        os.makedirs(os.path.dirname(full), exist_ok=True)
        with open(full, "w") as f:
            f.write(content)

    def gate_after_changing(self, before, after, next_function):
        """Commit `before` followed by `next_function`, change `before` into `after`, return the gate output."""
        self.writes += 1
        path = f"src/new{self.writes}.cpp"
        self.write(path, before + "\n" + next_function)
        git(self.root, "add", "-A")
        git(self.root, "commit", "-q", "-m", "base")
        self.write(path, after + "\n" + next_function)
        git(self.root, "add", "-A")
        git(self.root, "commit", "-q", "-m", "change")
        proc = subprocess.run([sys.executable, "-I", os.path.join(TOOLS, "quality_gate.py"), "HEAD~1", "HEAD"],
                              cwd=self.root, capture_output=True, text=True)
        self.assertEqual(proc.stderr, "")
        self.assertIn("problem(s)", proc.stdout)
        return proc.stdout

    def test_a_changed_one_line_constructor_is_not_read_with_the_next_function(self):
        out = self.gate_after_changing("X::X() : a(0), b(1) {}", "X::X() : a(0), b(2) {}", function("X::next", BLOCK))
        self.assertNotIn(DUPLICATES, out)
        self.assertIn("0 problem(s)", out)

    def test_the_forms_of_one_line_definitions_end_at_their_brace(self):
        forms = [
            ("X::X() {}", "X::X() { }"),
            ("X::X() : a{0} {}", "X::X() : a{1} {}"),
            ("X::X() : a{0}, b(1) {}", "X::X() : a{0}, b(2) {}"),
            ("int X::get() const {}", "int X::get() const { }"),
            ("X::~X() {}", "X::~X() { }"),
        ]
        for before, after in forms:
            with self.subTest(form=before):
                out = self.gate_after_changing(before, after, function("X::next", BLOCK))
                self.assertNotIn(DUPLICATES, out)

    def test_a_constructor_over_several_lines_still_holds_its_body(self):
        before = "X::X()\n    : a{0}\n{\n" + "".join(f"  {line}\n" for line in BLOCK) + "}\n"
        out = self.gate_after_changing(before, before.replace("a{0}", "a{1}"), function("X::next", ["return;"]))
        self.assertIn("3 functions share a block of statements", out)


if __name__ == "__main__":
    unittest.main()
