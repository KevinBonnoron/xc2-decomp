"""The duplicate rules of the quality gate compare statements in one spelling: grouping parentheses, `this->`, the
function's own class qualifier, `== true` / `!= false` and the operand order of a commutative operation do not hide a
copied block, while a non-commutative operation keeps its order.

python3 -m unittest discover -s tools/tests"""
import os
import subprocess
import sys
import tempfile
import unittest

TOOLS = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
DUPLICATES = "3 functions share a block of statements"

# Five statements: the runs of four that the gate compares both hold the second and third, which the disguises change.
BLOCK = [
    "m_state = computeState(m_owner, 1);",
    "m_result = combineResults(m_state, m_base + m_extra);",
    "if (m_ready) {",
    "notifyOwner(m_owner, m_result);",
    "}",
    "m_flags = finishFlags(m_result, m_state);",
]


def git(root, *args):
    return subprocess.run(["git", "-C", root, *args], check=True, capture_output=True, text=True).stdout


def function(name, body):
    return f"void {name}() {{\n" + "".join(f"  {line}\n" for line in body) + "}\n\n"


class NormalisedDuplicateTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = self.tmp.name
        git(self.root, "init", "-q", "-b", "main")
        git(self.root, "config", "user.email", "ci@example.com")
        git(self.root, "config", "user.name", "ci")
        # the gate greps the tree for destructor definitions and fails when there is none
        self.write("src/base.cpp", "Base::~Base() {}\n")
        self.write("src/others.cpp", function("Other1::method", BLOCK) + function("Other2::method", BLOCK))
        git(self.root, "add", "-A")
        git(self.root, "commit", "-q", "-m", "base")

    def write(self, path, content):
        full = os.path.join(self.root, path)
        os.makedirs(os.path.dirname(full), exist_ok=True)
        with open(full, "w") as f:
            f.write(content)

    def gate_with(self, name, body):
        self.write("src/new.cpp", function(name, body))
        git(self.root, "add", "-A")
        git(self.root, "commit", "-q", "-m", "change")
        proc = subprocess.run([sys.executable, "-I", os.path.join(TOOLS, "quality_gate.py"), "HEAD~1", "HEAD"],
                              cwd=self.root, capture_output=True, text=True)
        self.assertEqual(proc.stderr, "")
        return proc.stdout

    def test_disguised_copies_are_still_reported(self):
        disguises = {
            "parentheses": [l.replace("= combineResults(", "= (combineResults(").replace(");", "));") if i == 1 else l
                            for i, l in enumerate(BLOCK)],
            "doubled parentheses": [l.replace("m_base + m_extra", "((m_base + m_extra))") for l in BLOCK],
            "operand order": [l.replace("m_base + m_extra", "m_extra + m_base") for l in BLOCK],
            "this": [l.replace("m_result = ", "this->m_result = ") for l in BLOCK],
            "bool literal": [l.replace("if (m_ready)", "if (m_ready == true)") for l in BLOCK],
        }
        for label, body in disguises.items():
            with self.subTest(disguise=label):
                self.assertIn(DUPLICATES, self.gate_with("Copy::method", body))

    def test_own_class_qualifier_is_ignored(self):
        body = [l.replace("combineResults(", "Copy::combineResults(") for l in BLOCK]
        self.assertIn(DUPLICATES, self.gate_with("Copy::method", body))

    def test_a_non_commutative_operation_keeps_its_order(self):
        base = [l.replace("m_base + m_extra", "m_base - m_extra") for l in BLOCK]
        self.write("src/others.cpp", function("Other1::method", base) + function("Other2::method", base))
        git(self.root, "add", "-A")
        git(self.root, "commit", "-q", "-m", "subtraction")
        body = [l.replace("m_base - m_extra", "m_extra - m_base") for l in BLOCK]
        self.assertNotIn(DUPLICATES, self.gate_with("Copy::method", body))


if __name__ == "__main__":
    unittest.main()
