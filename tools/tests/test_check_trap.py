"""check compares clang's brk #1 as the word the game's compiler emits for a trap, and nothing else.

python3 -m unittest discover -s tools/tests"""
import os
import struct
import sys
import tempfile
import unittest

os.environ.setdefault("XC2_SYSROOT", tempfile.gettempdir())
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import check  # noqa: E402

RET, BRK_0, BRK_2 = 0xD65F03C0, 0xD4200000, 0xD4200040


def words(*values):
    return bytearray(struct.pack(f"<{len(values)}I", *values))


class TrapTest(unittest.TestCase):
    def test_brk_1_becomes_the_trap_of_the_game(self):
        code = words(RET, 0xD4200020, RET, 0xD4200020)
        check.use_game_trap(code)
        self.assertEqual(code, words(RET, 0xE7FFDEFE, RET, 0xE7FFDEFE))

    def test_other_instructions_are_untouched(self):
        for word in (RET, BRK_0, BRK_2, 0xE7FFDEFE):
            code = words(word)
            check.use_game_trap(code)
            self.assertEqual(code, words(word))


if __name__ == "__main__":
    unittest.main()
