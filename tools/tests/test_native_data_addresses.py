"""Native data owners use their registered matching object placements."""
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

from tools.native import prepare


class NativeDataAddressesTest(unittest.TestCase):
    def test_registered_owner_missing_from_symbol_config_uses_object_offset(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            source = 'src/main/Storage.c'
            (root / source).parent.mkdir(parents=True)
            (root / source).write_text('int owner;')
            objects = root / 'matching'
            matching = (objects / source).with_suffix('.o')
            matching.parent.mkdir(parents=True)
            matching.touch()
            gen = root / 'gen'
            gen.mkdir()
            module = SimpleNamespace(
                sources=[source],
                symbols=[SimpleNamespace(name='interior', kind='bss', addr=0x02100010)],
                sections={'.ctor': (0x02000100, 0x02000110)},
                source_sections={source: {'.bss': (0x02100000, 0x02100020)}},
            )
            dump = SimpleNamespace(stdout='''00000004 g     O .bss 00000010 owner
0000000c g     O .bss 00000004 interior
00000000 g     O .debug_info 00000008 debug_owner
''')
            with patch.object(prepare, 'ROOT', root), patch.object(prepare, 'GEN', gen), \
                    patch.object(prepare, 'OBJECT_DIRS', [objects]), \
                    patch.object(prepare, 'load_modules', return_value=[module]), \
                    patch.object(prepare.subprocess, 'run', return_value=dump):
                program = prepare.program()
            self.assertEqual(program.absolute.get('owner'), 0x02100004)
            self.assertEqual(program.absolute['interior'], 0x02100010)
            self.assertEqual(program.object_sizes['owner'], 16)
            self.assertNotIn('debug_owner', program.absolute)


if __name__ == '__main__':
    unittest.main()
