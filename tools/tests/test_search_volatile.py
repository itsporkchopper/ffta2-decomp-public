import unittest

from tools import search


def model():
    # Variant generation is pure; no compiler or scoring workers are needed.
    result = search.Search.__new__(search.Search)
    result.func = "subject"
    result.asr = True
    return result


class VolatileVariantTests(unittest.TestCase):
    def test_fifo_commands_keep_their_count_and_order_through_typedefs(self):
        prefixes = [
            ('#include "types.h"\n', "vu32"),
            ("typedef volatile unsigned int Port;\n", "Port"),
            ('#include "types.h"\ntypedef vu32 Port;\n'
             "typedef Port Register;\n", "Register"),
            ("", "volatile unsigned int"),
        ]
        for prefix, type_name in prefixes:
            with self.subTest(type_name=type_name):
                commands = [f"*({type_name} *)0x4000470 = tx;",
                            f"*({type_name} *)0x4000470 = ty;",
                            f"*({type_name} *)0x4000470 = 0;"]
                source = prefix + "void subject(unsigned int tx, unsigned int ty)\n{\n"
                source += "\n".join("    " + line for line in commands) + "\n}\n"
                variants = model().mutations(source) + model().moves(source)
                for candidate, description in variants:
                    actual = [line.strip() for line in candidate.splitlines()
                              if "0x4000470" in line]
                    self.assertEqual(actual, commands, description)

    def test_named_volatile_reads_are_not_inlined_twice(self):
        for type_name in ("vu32", "volatile unsigned int"):
            with self.subTest(type_name=type_name):
                source = ('#include "types.h"\n'
                          f"void subject({type_name} *port, unsigned int *out)\n"
                          "{\n    unsigned int t;\n    t = *port;\n"
                          "    *out = t + t;\n}\n")
                for candidate, description in model().mutations(source):
                    # One pointer declaration and exactly one volatile read.
                    self.assertEqual(candidate.count("*port"), 2, description)

    def test_named_volatile_read_modify_write_is_not_split(self):
        source = ('#include "types.h"\n'
                  "void subject(vu32 *port)\n{\n"
                  "    *port |= 0x10001;\n}\n")
        for candidate, description in model().mutations(source):
            self.assertEqual(candidate.count("*port"), 2, description)

    def test_global_volatile_store_is_not_duplicated(self):
        source = ("volatile unsigned int port;\n"
                  "void subject(unsigned int x)\n{\n    port = x;\n}\n")
        for candidate, description in model().mutations(source):
            self.assertEqual(candidate.count("port = x;"), 1, description)

    def test_uninitialized_declarations_can_still_be_reordered(self):
        source = ('#include "types.h"\n'
                  "void subject(vu32 *port)\n{\n"
                  "    unsigned int a;\n    unsigned int b;\n"
                  "    a = 1;\n    b = 2;\n    *port = a + b;\n}\n")
        self.assertTrue(any("unsigned int b;\n    unsigned int a;" in candidate
                            for candidate, _ in model().moves(source)))

    def test_initialized_declarations_keep_volatile_read_order(self):
        source = ('#include "types.h"\nextern vu32 first, second;\n'
                  "void subject(u32 *out)\n{\n"
                  "    u32 a = first;\n    u32 b = second;\n"
                  "    *out = a + b;\n}\n")
        for candidate, description in model().moves(source):
            self.assertLess(candidate.index("u32 a = first;"),
                            candidate.index("u32 b = second;"), description)

    def test_array_bound_reads_keep_their_volatile_order(self):
        source = ('#include "types.h"\n'
                  "void subject(vu32 *first, vu32 *second)\n{\n"
                  "    u32 a[*first];\n    u32 b[*second];\n}\n")
        for candidate, description in model().moves(source):
            self.assertLess(candidate.index("u32 a[*first];"),
                            candidate.index("u32 b[*second];"), description)

    def test_declarations_do_not_hide_other_volatile_statements(self):
        source = ('#include "types.h"\nextern vu32 first, second;\n'
                  "void subject(void)\n{\n"
                  "    u32 a; first;\n    u32 b; second;\n}\n")
        for candidate, description in model().moves(source):
            self.assertLess(candidate.index("u32 a; first;"),
                            candidate.index("u32 b; second;"), description)

    def test_nonvolatile_store_and_scalar_searches_remain_available(self):
        source = ('#include "types.h"\n'
                  "void subject(u32 *out, u32 x)\n{\n"
                  "    u32 a;\n    u32 b;\n    *out = x;\n"
                  "    a = 1;\n    b = 2;\n}\n")
        self.assertTrue(any(candidate.count("*out = x;") == 2
                            for candidate, _ in model().mutations(source)))
        self.assertTrue(any("b = 2;\n    a = 1;" in candidate
                            for candidate, _ in model().moves(source)))


if __name__ == "__main__":
    unittest.main()
