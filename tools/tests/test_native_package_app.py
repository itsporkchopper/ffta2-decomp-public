"""Exercise the macOS packager with a small executable and library."""
import os
import platform
import shutil
import signal
import subprocess
import sys
import tempfile
import time
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]


@unittest.skipUnless(
    platform.system() == "Darwin" and platform.machine() == "arm64"
    and shutil.which("pkg-config") and shutil.which("clang"),
    "requires Apple Silicon macOS and the native packaging tools",
)
class NativePackageAppTest(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory(prefix="native package ")
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name)
        for name in ("tools/native/package_app.sh", "tools/native/build_runtime.sh", "port/host/Info.plist",
                     "port/LICENSE.khdays-port", "port/THIRD_PARTY.md"):
            destination = self.root / name
            destination.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(ROOT / name, destination)

        self.binary = self.root / "build/native/ffta2-native"
        self.binary.parent.mkdir(parents=True)
        self.sdl_prefix = self.root / "SDL installation"
        self.library = self.sdl_prefix / "lib/libSDL3.0.dylib"
        self.library.parent.mkdir(parents=True)
        (self.sdl_prefix / "LICENSE.txt").write_text("Synthetic library fixture\n")
        (self.root / "sdl3.pc").write_text(
            f"prefix={self.sdl_prefix}\nlibdir=${{prefix}}/lib\nincludedir=${{prefix}}/include\n"
            "Name: SDL fixture\nDescription: Packaging test\nVersion: 3.0\n"
            'Cflags: -I"${includedir}"\n'
            'Libs: -L"${libdir}" -Wl,-rpath,"${libdir}" -lSDL3\n'
        )
        source = self.root / "fixture.c"
        source.write_text("int fixture_answer(void) { return 42; }\n")
        self.command("clang", "-arch", "arm64", "-dynamiclib", "-Xlinker",
                     "-install_name", "-Xlinker", self.library, source, "-o", self.library)
        self.library.with_name("libSDL3.dylib").symlink_to(self.library.name)
        source.write_text("int fixture_answer(void);\n"
                          "int main(void) { return fixture_answer() != 42; }\n")
        self.command("clang", "-arch", "arm64", "-Wl,-headerpad_max_install_names",
                     "-Xlinker", "-rpath", "-Xlinker", self.library.parent,
                     source, self.library, "-o", self.binary)

        self.env = dict(os.environ, PKG_CONFIG_PATH="", PKG_CONFIG_LIBDIR=str(self.root),
                        FFTA2_CODESIGN_IDENTITY="-", FFTA2_NOTARY_PROFILE="")
        self.output = self.root / "release output"
        self.package = ("sh", self.root / "tools/native/package_app.sh", self.output)
        self.build = ("sh", self.root / "tools/native/build_runtime.sh", "--fast-text")

    def prepare_runtime_sources(self):
        header = self.sdl_prefix / "include/fixture.h"
        header.parent.mkdir()
        header.write_text("int fixture_answer(void);\n")
        files = {
            "port/runtime/main.c": "#include <fixture.h>\n"
                                   "int main(void) { return fixture_answer() != 42; }\n",
            "port/runtime/gpu_compose.h": "",
            "port/host/compose.metal": "",
            "port/host/context_arm64.S": "",
            "port/host/display.c": "",
            "port/host/gameplay_overlay.m": "#include <fixture.h>\n"
                                            "#ifndef FFTA2_BUILD_FAST_TEXT\n"
                                            "#error build option missing\n"
                                            "#endif\n",
            "port/hal/hal.c": "",
            "build/native/gen/ds_functions.c": "",
            "build/native/obj/objects.txt": "build/native/obj/fixture.o\n",
        }
        for name, content in files.items():
            path = self.root / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(content)
        self.command("clang", "-arch", "arm64", "-c", self.root / "port/hal/hal.c",
                     "-o", self.root / "build/native/obj/fixture.o")

    def test_builds_and_packages_using_sdl_paths_containing_spaces(self):
        self.prepare_runtime_sources()
        self.command(*self.build, env=self.env)
        self.command(*self.package, env=self.env)
        shutil.rmtree(self.sdl_prefix)

        unpacked = self.root / "extracted package"
        self.command("ditto", "-x", "-k", self.output / "FFTA2 Native.zip", unpacked)
        app = unpacked / "FFTA2 Native.app"
        self.command("codesign", "--verify", "--deep", "--strict", app)
        executable = app / "Contents/MacOS/ffta2-native"
        load_commands = self.command("otool", "-l", executable)
        self.assertNotIn("LC_RPATH", load_commands)
        self.command(executable, env={"PATH": "/usr/bin:/bin"})

    def test_link_failure_preserves_the_previous_runtime(self):
        self.prepare_runtime_sources()
        previous = self.binary.read_bytes()
        source = self.root / "port/runtime/main.c"
        good_source = source.read_text()
        source.write_text("int missing_symbol(void);\nint main(void) { return missing_symbol(); }\n")
        result = subprocess.run(self.build, env=self.env, capture_output=True, text=True)
        self.assertNotEqual(result.returncode, 0, result.stdout)
        self.assertIn("missing_symbol", result.stderr)
        self.assertTrue(self.binary.exists(), "a failed link removed the previous runtime")
        self.assertEqual(self.binary.read_bytes(), previous)
        self.assertEqual(list(self.binary.parent.glob(".runtime-link.*")), [])
        self.command(self.binary)
        source.write_text(good_source)
        self.command(*self.build, env=self.env)
        self.command(self.binary)

    def test_shader_build_waits_for_the_native_build_directory(self):
        import fcntl

        self.prepare_runtime_sources()
        header = self.binary.parent / "runtime/compose_msl.h"
        fd = os.open(self.binary.parent, os.O_RDONLY)
        try:
            fcntl.flock(fd, fcntl.LOCK_EX)
            with subprocess.Popen((*self.build, "--shaders-only"), env=self.env,
                                  stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True) as proc:
                try:
                    with self.assertRaises(subprocess.TimeoutExpired):
                        proc.wait(timeout=0.5)
                    self.assertFalse(header.exists())
                    fcntl.flock(fd, fcntl.LOCK_UN)
                    stdout, stderr = proc.communicate(timeout=5)
                    self.assertEqual(proc.returncode, 0, stdout + stderr)
                finally:
                    if proc.poll() is None:
                        proc.kill()
        finally:
            os.close(fd)
        self.assertTrue(header.is_file())

    def test_rejects_zip_missing_the_bundled_library(self):
        command_dir = self.root / "commands"
        command_dir.mkdir()
        ditto = command_dir / "ditto"
        # Simulate an archiver that reports success but omits a signed file.
        ditto.write_text(
            "#!/bin/sh\n"
            'if [ "$1" = -c ]; then\n'
            '  /usr/bin/ditto "$@" && /usr/bin/zip -q -d "$6" "*/libSDL3.0.dylib"\n'
            "else\n"
            '  exec /usr/bin/ditto "$@"\n'
            "fi\n"
        )
        ditto.chmod(0o755)
        self.env["PATH"] = f"{command_dir}{os.pathsep}{self.env['PATH']}"

        result = subprocess.run(self.package, env=self.env, capture_output=True, text=True)
        self.assertNotEqual(result.returncode, 0, result.stdout)
        self.assertIn("libSDL3.0.dylib", result.stderr)
        self.assertEqual(list(self.output.iterdir()), [])

    def test_packages_the_arm64_slices_of_universal_inputs(self):
        source = self.root / "universal.c"
        source.write_text("int fixture_answer(void) { return 42; }\n")
        self.command("clang", "-arch", "arm64", "-arch", "x86_64", "-dynamiclib",
                     "-Wl,-install_name,@rpath/libSDL3.0.dylib", source, "-o", self.library)
        source.write_text("int fixture_answer(void);\n"
                          "int main(void) { return fixture_answer() != 42; }\n")
        self.command("clang", "-arch", "arm64", "-arch", "x86_64", "-Wl,-headerpad_max_install_names",
                     "-Xlinker", "-rpath", "-Xlinker", self.library.parent,
                     source, self.library, "-o", self.binary)
        self.command(*self.package, env=self.env)
        for image in (self.binary, self.library):
            self.assertEqual(set(self.command("lipo", "-archs", image).split()), {"arm64", "x86_64"})
        shutil.rmtree(self.sdl_prefix)

        unpacked = self.root / "universal package"
        self.command("ditto", "-x", "-k", self.output / "FFTA2 Native.zip", unpacked)
        contents = unpacked / "FFTA2 Native.app/Contents"
        executable = contents / "MacOS/ffta2-native"
        bundled_sdl = contents / "Frameworks/libSDL3.0.dylib"
        for image in (executable, bundled_sdl):
            self.assertEqual(self.command("lipo", "-archs", image).strip(), "arm64")
        self.command(executable, env={"PATH": "/usr/bin:/bin"})

    def test_rejects_an_executable_with_an_unresolved_sdl_rpath(self):
        self.command("install_name_tool", "-change", self.library,
                     "@rpath/libSDL3.0.dylib", self.binary)
        commands = self.root / "commands"
        commands.mkdir()
        editor = commands / "install_name_tool"
        editor.write_text(
            "#!/bin/sh\n"
            'if [ "$1" = -change ]; then exit 0; fi\n'
            'exec /usr/bin/install_name_tool "$@"\n'
        )
        editor.chmod(0o755)
        env = dict(self.env, PATH=f"{commands}{os.pathsep}{self.env['PATH']}")

        result = subprocess.run(self.package, env=env, capture_output=True, text=True)
        self.assertNotEqual(result.returncode, 0, result.stdout)
        self.assertIn("Unexpected dylib linkage", result.stderr)
        self.assertEqual(list(self.output.iterdir()), [])

    def test_preserves_a_dangling_output_symlink(self):
        self.output.mkdir()
        archive = self.output / "FFTA2 Native.zip"
        archive.symlink_to("reserved.zip")
        result = subprocess.run(self.package, env=self.env, capture_output=True, text=True)
        self.assertNotEqual(result.returncode, 0, result.stdout)
        self.assertEqual(os.readlink(archive), "reserved.zip")
        self.assertEqual(list(self.output.iterdir()), [archive])

    def test_preserves_artifacts_created_during_publication(self):
        commands = self.root / "commands"
        commands.mkdir()
        python = commands / "python3"
        python.write_text(
            "#!/bin/sh\n"
            'if [ "$1" = - ] && [ "$#" -eq 4 ]; then\n'
            '  if [ "$PACKAGE_COLLISION" = app ]; then\n'
            '    mkdir "$4/FFTA2 Native.app" || exit\n'
            '    target="$4/FFTA2 Native.app/marker"\n'
            '  else\n'
            '    target="$4/FFTA2 Native.zip"\n'
            '  fi\n'
            '  printf "%s" "existing artifact" > "$target" || exit\n'
            "fi\n"
            'exec "$PACKAGE_PYTHON" "$@"\n'
        )
        python.chmod(0o755)
        env = dict(self.env, PATH=f"{commands}{os.pathsep}{self.env['PATH']}", PACKAGE_PYTHON=sys.executable)
        for collision in ("app", "zip"):
            with self.subTest(collision=collision):
                output = self.root / (collision + " output")
                result = subprocess.run((*self.package[:-1], output), env=dict(env, PACKAGE_COLLISION=collision),
                                        capture_output=True, text=True)
                self.assertNotEqual(result.returncode, 0, result.stdout)
                self.assertIn("Could not publish package", result.stderr)
                artifact = output / ("FFTA2 Native." + collision)
                self.assertEqual(list(output.iterdir()), [artifact])
                marker = artifact / "marker" if collision == "app" else artifact
                self.assertEqual(marker.read_bytes(), b"existing artifact")
                marker.unlink()
                if collision == "app":
                    artifact.rmdir()
                self.command(*self.package[:-1], output, env=self.env)

    def test_cancellation_stops_zip_verification_and_releases_output(self):
        commands = self.root / "commands"
        commands.mkdir()
        waiting = self.root / "verifier pid"
        ditto = commands / "ditto"
        ditto.write_text(
            "#!/bin/sh\n"
            'if [ "$1" = -x ]; then\n'
            '  printf "%s\\n" "$$" > "$PACKAGE_WAITING"\n'
            '  exec /bin/sleep 30\n'
            "fi\n"
            'exec /usr/bin/ditto "$@"\n'
        )
        ditto.chmod(0o755)
        env = dict(self.env, PATH=f"{commands}{os.pathsep}{self.env['PATH']}", PACKAGE_WAITING=str(waiting))
        for signum in (signal.SIGTERM, signal.SIGINT, signal.SIGHUP):
            with self.subTest(signum=signum), subprocess.Popen(
                self.package, env=env, start_new_session=True,
                stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
            ) as proc:
                try:
                    deadline = time.monotonic() + 10
                    pid = ""
                    while not pid and proc.poll() is None and time.monotonic() < deadline:
                        if waiting.exists():
                            pid = waiting.read_text().strip()
                        if not pid:
                            time.sleep(0.01)
                    self.assertTrue(pid, "ZIP verification did not start")
                    waiting.unlink()
                    proc.send_signal(signum)
                    self.assertIn(proc.wait(timeout=3), (-signum, 128 + signum))
                    with self.assertRaises(ProcessLookupError):
                        os.kill(int(pid), 0)
                    self.assertEqual(list(self.output.iterdir()), [])
                finally:
                    try:
                        os.killpg(proc.pid, signal.SIGKILL)
                    except ProcessLookupError:
                        pass
        self.command(*self.package, env=self.env)

    def test_rejects_an_output_directory_held_by_another_packager(self):
        import fcntl

        self.output.mkdir()
        fd = os.open(self.output, os.O_RDONLY)
        try:
            fcntl.flock(fd, fcntl.LOCK_EX | fcntl.LOCK_NB)
            result = subprocess.run(self.package, env=self.env, capture_output=True, text=True)
            self.assertNotEqual(result.returncode, 0, result.stdout)
            self.assertIn("Another packaging process", result.stderr)
            self.assertEqual(list(self.output.iterdir()), [])
        finally:
            os.close(fd)
        self.command(*self.package, env=self.env)
        self.assertTrue((self.output / "FFTA2 Native.zip").is_file())

    def test_bundle_minimum_covers_the_runtime_and_bundled_library(self):
        cases = [
            ("14.0", "15.0", "26.0"),
            ("26.10", "26.2", "26.10"),
            ("26.2", "26.2.1", "26.2.1"),
        ]
        for runtime_minimum, library_minimum, expected in cases:
            with self.subTest(runtime=runtime_minimum, library=library_minimum):
                self.set_macos_minimum(self.binary, runtime_minimum)
                self.set_macos_minimum(self.library, library_minimum)
                output = self.root / expected
                self.command(*self.package[:-1], output, env=self.env)
                version = self.command(
                    "plutil", "-extract", "LSMinimumSystemVersion", "raw",
                    output / "FFTA2 Native.app/Contents/Info.plist",
                )
                self.assertEqual(version.strip(), expected)

    def set_macos_minimum(self, image, version):
        updated = image.with_suffix(".updated")
        self.command("xcrun", "vtool", "-set-build-version", "macos", version, "27.0",
                     "-replace", "-output", updated, image)
        updated.replace(image)

    def command(self, *args, env=None):
        result = subprocess.run(args, env=env, capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        return result.stdout
