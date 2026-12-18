import sys
import ast
import unittest
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from compile import Compiler

class TideTests(unittest.TestCase):
    def encode(self,script):
        c=Compiler()
        c.block(ast.parse(script).body)
        c.emit('STOP')
        return c.code

    def test_little_endian(self):
        self.assertEqual(self.encode("x = 513"),bytes([1,1,2,3,2,0,0,0,0]))

    def test_branch_targets(self):
        code=self.encode("if keys:\n x = 1\nelse:\n x = 2")
        for pc in range(0,len(code),3):
            if code[pc] in (11,12):
                addr=int.from_bytes(code[pc+1:pc+3],'little')
                self.assertLess(addr,len(code))
                self.assertEqual(addr%3,0)

    def test_no_host_calls(self):
        with self.assertRaises(SyntaxError):
            self.encode("print(1)")

    def test_literal_bound(self):
        with self.assertRaises(OverflowError):
            self.encode("x = 65536")

if __name__=='__main__':
    unittest.main()

