"""viewcensus.py on a small synthetic tree."""
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))
import viewcensus  # noqa: E402


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w") as f:
        f.write(text)


class ViewCensus(unittest.TestCase):
    def test_counts_objects_not_locals(self):
        with tempfile.TemporaryDirectory() as root:
            write(os.path.join(root, "src/main/A.c"),
                  "typedef struct { u8 p[4]; u32 x; } V;\n"
                  "void A(void *arg) { ((V *)gThing)->x = 1; ((V *)Foo_Get())->x = 2;"
                  " ((V *)arg)->x = 3; V *v = Foo_Get(); }\n")
            write(os.path.join(root, "src/main/B.c"),
                  "typedef struct W { u32 y; } W;\n"
                  "void B(void) { ((W *)&gThing)->y = 0; }\n")
            files, uses = viewcensus.census(root)
            self.assertEqual(len(files["gThing"]), 2)
            self.assertEqual(uses["Foo_Get()"], 2)
            self.assertNotIn("arg", files)


if __name__ == "__main__":
    unittest.main()
