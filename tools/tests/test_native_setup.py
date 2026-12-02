"""Native setup must check the linker inputs before installing dependencies."""
import os
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]


class NativeSetupTest(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name)
        self.commands = self.root / "commands"
        self.commands.mkdir()
        self.setup = self.root / "tools/native/setup.sh"
        self.setup.parent.mkdir(parents=True)
        shutil.copyfile(ROOT / "tools/native/setup.sh", self.setup)
        (self.commands / "dirname").symlink_to(shutil.which("dirname"))
        for name in ("clang", "cmake", "ninja", "python3"):
            self.command(name, "exit 0\n")

        # Model a Homebrew SDL directory independently of its pkg-config entry.
        (self.root / "brew/opt/sdl3").mkdir(parents=True)
        self.command("brew", 'printf "%s\\n" "${0%/*}/../brew"\n')
        venv = self.root / "extern/native-venv/bin"
        venv.mkdir(parents=True)
        python = venv / "python"
        python.write_text(
            "#!/bin/sh\n"
            'if [ "$1" = -m ]; then : > pip-called; else printf "2.22\\n"; fi\n'
        )
        python.chmod(0o755)

    def command(self, name, body):
        path = self.commands / name
        path.write_text("#!/bin/sh\n" + body)
        path.chmod(0o755)

    def run_setup(self):
        return subprocess.run(
            ["/bin/sh", self.setup], env=dict(os.environ, PATH=str(self.commands)),
            text=True, capture_output=True,
        )

    def test_missing_pkg_config_fails_before_install(self):
        result = self.run_setup()
        self.assertNotEqual(result.returncode, 0, result.stdout)
        self.assertIn("MISSING pkg-config", result.stderr)
        self.assertFalse((self.root / "pip-called").exists())

    def test_sdl_must_be_resolvable_by_pkg_config(self):
        self.command("pkg-config", "exit 1\n")
        result = self.run_setup()
        self.assertNotEqual(result.returncode, 0, result.stdout)
        self.assertIn("MISSING SDL3", result.stderr)
        self.assertFalse((self.root / "pip-called").exists())

    def test_present_dependencies_allow_install(self):
        self.command("pkg-config", 'printf "3.4.18\\n"\n')
        result = self.run_setup()
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("SDL3 3.4.18", result.stdout)
        self.assertTrue((self.root / "pip-called").exists())
