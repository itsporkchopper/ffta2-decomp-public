"""Replay movie writes at their original point between snapshots."""
import io
import json
import subprocess
import sys
import tempfile
import unittest
from contextlib import redirect_stderr, redirect_stdout
from pathlib import Path
from unittest.mock import patch

from tools.native import checkpoint_ram, run_movie


class NativeMovieWritesTest(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name)
        movies = self.root / "tools" / "movies"
        movies.mkdir(parents=True)
        prefix = [{"cmd": "step", "frames": 40}]
        movie = [
            {"cmd": "include", "movie": "prefix"},
            {"cmd": "checkpoint", "name": "before", "peek": ["test_word"]},
            {"cmd": "write", "addr": "02123400", "hex": "18ff"},
            {"cmd": "checkpoint", "name": "after", "peek": ["test_word"]},
            {"cmd": "step", "frames": 1},
            {"cmd": "write", "addr": "02123401", "hex": "00"},
        ]
        for name, data in (("prefix", prefix), ("test", movie)):
            (movies / (name + ".jsonl")).write_text("\n".join(map(json.dumps, data)))
        self.trace = self.root / "trace.tsv"
        self.trace.write_text(
            "frame\tkeys\ttouch\tx\ty\tgFrameCounter\tarm7_vblank\n"
            "0\t0\t0\t0\t0\t0\t0\n"
            "39\t0\t0\t0\t0\t14\t1\n"
            "40\t0\t0\t0\t0\t15\t2\n"
            "41\t0\t0\t0\t0\t16\t3\n"
        )
        self.ram_map = {
            "gFrameCounter": {"addr": "02126000", "len": 4},
            "test_word": {"addr": "02123400", "len": 2},
        }
        self.golden = {
            "after": {"frame": 40, "ram": {"gFrameCounter": "14000000", "test_word": "18ff"}},
            "before": {"frame": 40, "ram": {"gFrameCounter": "14000000", "test_word": "0000"}},
        }

    def test_frame_script_writes_between_same_frame_peeks(self):
        lines = []
        with patch.object(run_movie, "ROOT", self.root):
            run_movie.script("test", self.ram_map, 7, lines)
        self.assertEqual(
            [line for line in lines if "write" in line or "dump" in line],
            ["47 dump 2123400 2 before/test_word", "47 write 2123400 18ff",
             "47 dump 2123400 2 after/test_word", "48 write 2123401 00"],
        )

    def test_counter_script_uses_movie_order_and_prior_trace_row(self):
        with patch.object(run_movie, "ROOT", self.root):
            lines, _ = run_movie.counter_script(self.trace, self.golden, self.ram_map, movie="test")
        self.assertEqual(
            [line for line in lines if "write" in line or "test_word" in line],
            ["20 dump 2123400 2 before/test_word", "20 write 2123400 18ff",
             "20 dump 2123400 2 after/test_word", "21 write 2123401 00"],
        )

    def prepare_replay(self):
        native = self.root / "build" / "native"
        native.mkdir(parents=True)
        (self.root / "tools" / "ram_map.json").write_text(json.dumps(self.ram_map))
        (self.root / "tools" / "movies" / "test.golden.json").write_text(
            json.dumps({"checkpoints": self.golden})
        )
        dumps = (
            "dump 02126000 4 14000000 before/gFrameCounter\n"
            "dump 02123400 2 0000 before/test_word\n"
            "dump 02126000 4 14000000 after/gFrameCounter\n"
            "dump 02123400 2 18ff after/test_word\n"
        )
        return native, subprocess.CompletedProcess([], 0, dumps, "")

    def test_replay_can_use_a_packaged_executable_and_isolated_save(self):
        native, result = self.prepare_replay()
        binary = self.root / "Example App.app" / "Contents" / "MacOS" / "ffta2-native"
        save = self.root / "Fresh Profile" / "replay.sav"
        for override in (str(save), ""):
            with self.subTest(save=override):
                argv = ["run_movie.py", "test", "--binary", str(binary), "--save", override]
                with patch.object(run_movie, "ROOT", self.root), patch.object(sys, "argv", argv), \
                        patch.object(run_movie.subprocess, "run", return_value=result) as run, \
                        redirect_stdout(io.StringIO()):
                    self.assertEqual(run_movie.main(), 0)
                command = run.call_args.args[0]
                self.assertEqual(command[0], str(binary.resolve()))
                self.assertEqual(command[command.index("--save") + 1], override)
        self.assertTrue((native / "test.script").is_file())

    def test_replay_checks_dump_labels_addresses_lengths_and_payloads(self):
        _, valid = self.prepare_replay()
        row = "dump 02123400 2 18ff after/test_word"
        cases = (
            ("duplicate", valid.stdout + row + "\n", "Duplicate native RAM dump for after/test_word"),
            ("address", valid.stdout.replace(row, row.replace("02123400", "02123401")),
             "address 02123401, expected 02123400"),
            ("declared length", valid.stdout.replace(row, row.replace(" 2 ", " 3 ")),
             "declares 3 bytes, expected 2"),
            ("payload length", valid.stdout.replace(row, row.replace("18ff", "18")),
             "has 1 bytes, expected 2"),
            ("malformed", valid.stdout + "dump 02123400 2\n", "Malformed native RAM dump on output line 5"),
            ("invalid hex", valid.stdout.replace(row, row.replace("18ff", "18gz")), "contains invalid hex"),
        )
        argv = ["run_movie.py", "test"]
        for label, stdout, diagnostic in cases:
            with self.subTest(label=label):
                result = subprocess.CompletedProcess([], 0, stdout, "")
                console = io.StringIO()
                with patch.object(run_movie, "ROOT", self.root), patch.object(sys, "argv", argv), \
                        patch.object(run_movie.subprocess, "run", return_value=result), \
                        redirect_stdout(console), redirect_stderr(console):
                    self.assertEqual(run_movie.main(), 1)
                self.assertIn(diagnostic, console.getvalue())

    def test_native_dump_accepts_an_empty_payload(self):
        stdout = "dump 02123400 0  before/empty\n"
        self.assertEqual(run_movie.parse_native_dumps(stdout, {"before/empty": (0x02123400, 0)}),
                         {"before/empty": b""})

    def test_same_movie_uses_separate_scripts_and_card_gates(self):
        native, result = self.prepare_replay()
        card = self.root / "card.txt"
        runs = []

        def capture(command, **kwargs):
            script = Path(command[command.index("--script") + 1])
            for row in script.read_text().splitlines():
                _, action, contents = row.split(" ", 2)
                if action == "shot":
                    output = Path(contents)
                    staged = output.with_suffix(".tmp")
                    staged.write_bytes(b"fixture capture")
                    staged.replace(output)
            return result

        for label, address in (("First replay", "1000"), ("Second replay", "2000")):
            out = self.root / label
            shots = self.root / (label + " shots")
            shots.mkdir()
            (shots / "before.png").write_bytes(b"fixture capture")
            card.write_text(f"40 {address}\n")
            argv = ["run_movie.py", "test", "--trace", str(self.trace), "--card", str(card),
                    "--shots", str(shots), "--work-dir", str(out)]
            with patch.object(run_movie, "ROOT", self.root), patch.object(sys, "argv", argv), \
                    patch.object(run_movie.subprocess, "run", side_effect=capture) as run, \
                    redirect_stdout(io.StringIO()):
                self.assertEqual(run_movie.main(), 0)
            command = run.call_args.args[0]
            script = Path(command[command.index("--script") + 1])
            gates = Path(command[command.index("--card-gates") + 1])
            save = Path(command[command.index("--save") + 1])
            runs.append((script, gates, save, out, shots, address))

        for script, gates, save, out, shots, address in runs:
            self.assertEqual(script.parent, out)
            self.assertEqual(save, out / "ffta2.sav")
            self.assertIn(str(shots / "before.png"), script.read_text())
            self.assertEqual(gates.parent, out)
            self.assertEqual(gates.read_text(), f"{address} 20\n")
        self.assertEqual(list(native.iterdir()), [])

    def test_replay_requires_a_fresh_screenshot_at_each_checkpoint(self):
        _, result = self.prepare_replay()
        shots = self.root / "captures with spaces"
        shots.mkdir()
        existing = shots / "before.png"
        existing.write_bytes(b"old capture")
        argv = ["run_movie.py", "test", "--trace", str(self.trace), "--shots", str(shots)]
        console = io.StringIO()
        with patch.object(run_movie, "ROOT", self.root), patch.object(sys, "argv", argv), \
                patch.object(run_movie.subprocess, "run", return_value=result), \
                redirect_stdout(console), redirect_stderr(console):
            self.assertEqual(run_movie.main(), 1)
        self.assertIn("Missing replay screenshot", console.getvalue())
        self.assertIn(str(shots / "after.png"), console.getvalue())
        self.assertIn("Unchanged replay screenshot", console.getvalue())
        self.assertIn(str(existing), console.getvalue())
        self.assertEqual(existing.read_bytes(), b"old capture")

    def test_screenshots_require_a_trace(self):
        shots = self.root / "captures"
        argv = ["run_movie.py", "test", "--shots", str(shots)]
        self.prepare_replay()
        console = io.StringIO()
        with patch.object(run_movie, "ROOT", self.root), patch.object(sys, "argv", argv), \
                patch.object(run_movie.subprocess, "run") as run, redirect_stderr(console):
            with self.assertRaises(SystemExit) as status:
                run_movie.main()
        self.assertEqual(status.exception.code, 2)
        self.assertIn("--shots requires --trace", console.getvalue())
        self.assertFalse(shots.exists())
        run.assert_not_called()

    def test_ram_replay_uses_a_fresh_save_and_captures_missing_reads(self):
        native, _ = self.prepare_replay()
        reads = self.root / "reads.jsonl"
        rom = self.root / "fixture.nds"
        user_save = native / "ffta2.sav"
        user_save.write_bytes(b"existing save")
        run_directories = []

        def capture(movie, source, output, work_dir):
            self.assertEqual((movie, source, output), ("test", rom, reads))
            self.assertEqual(work_dir.parent, native)
            reads.write_text("")
            return 0

        def replay(command, **kwargs):
            script = Path(command[command.index("--script") + 1])
            save = Path(command[command.index("--save") + 1])
            self.assertEqual(script.parent, save.parent)
            self.assertTrue(script.is_file())
            self.assertFalse(save.exists())
            save.write_bytes(b"fixture")
            run_directories.append(save.parent)
            return subprocess.CompletedProcess(command, 0, "", "")

        with patch.dict(sys.modules, {"run_movie": run_movie}), \
                patch.object(checkpoint_ram, "ROOT", self.root), \
                patch.object(run_movie, "ROOT", self.root), \
                patch.object(run_movie, "log_vblank_reads", side_effect=capture) as log_reads, \
                patch.object(checkpoint_ram.subprocess, "run", side_effect=replay):
            for _ in range(2):
                got = checkpoint_ram.native_ram("test", self.trace, self.golden, self.ram_map, [], rom, reads)
                self.assertEqual(got, {})
            log_reads.assert_called_once()
        self.assertEqual(len(set(run_directories)), 2)
        self.assertTrue(all(not directory.exists() for directory in run_directories))
        self.assertEqual(user_save.read_bytes(), b"existing save")


    def test_ram_comparison_requires_complete_dumps_and_successful_replay(self):
        native, peeks = self.prepare_replay()
        checkpoint = native / "native_ram" / "test" / "before.bin"
        checkpoint.parent.mkdir(parents=True)
        argv = ["checkpoint_ram.py", "test", "--trace", str(self.trace), "--only", "before"]
        dump = "dump 02000000 4 01020304 before/RAM\n"
        cases = (
            ("complete", 0, peeks.stdout + dump, 0, None),
            ("failed process", 2, dump, 1, "ffta2-native exited 2"),
            ("short payload", 0, dump.replace("01020304", "0102"), 1, "has 2 bytes"),
            ("oversized payload", 0, dump.replace("01020304", "0102030405"), 1, "has 5 bytes"),
            ("invalid payload", 0, dump.replace("01020304", "not-hex"), 1, "invalid hex"),
            ("duplicate", 0, dump + dump, 1, "Duplicate native RAM dump"),
            ("wrong address then valid", 0, dump.replace("02000000", "02000004") + dump, 1,
             "address 02000004, expected 02000000"),
            ("missing", 0, "", 1, "No native RAM dump"),
        )
        for label, process_exit, output, expected, message in cases:
            with self.subTest(label=label):
                checkpoint.write_bytes(b"previous")
                result = subprocess.CompletedProcess([], process_exit, output, "synthetic exit")
                console = io.StringIO()
                with patch.dict(sys.modules, {"run_movie": run_movie}), \
                        patch.object(checkpoint_ram, "ROOT", self.root), \
                        patch.object(run_movie, "ROOT", self.root), \
                        patch.object(checkpoint_ram, "SIZE", 4), \
                        patch.object(checkpoint_ram, "ds_ram", return_value={"before": bytes.fromhex("01020304")}), \
                        patch.object(checkpoint_ram, "masked", side_effect=lambda ds, nat, names: (ds, nat)), \
                        patch.object(checkpoint_ram.subprocess, "run", return_value=result), \
                        patch.object(sys, "argv", argv), redirect_stdout(console), redirect_stderr(console):
                    self.assertEqual(checkpoint_ram.main(), expected)
                self.assertEqual(checkpoint.read_bytes(),
                                 b"previous" if expected else bytes.fromhex("01020304"))
                if message:
                    self.assertIn(message, console.getvalue())

    def test_ram_comparison_rejects_an_incomplete_ds_capture(self):
        self.prepare_replay()
        argv = ["checkpoint_ram.py", "test", "--trace", str(self.trace), "--only", "before"]
        console = io.StringIO()
        with patch.object(checkpoint_ram, "ROOT", self.root), patch.object(checkpoint_ram, "SIZE", 4), \
                patch.object(checkpoint_ram, "ds_ram", return_value={"before": bytes.fromhex("0102")}), \
                patch.object(checkpoint_ram, "native_ram", return_value={}) as run, \
                patch.object(sys, "argv", argv), redirect_stdout(console), redirect_stderr(console):
            self.assertEqual(checkpoint_ram.main(), 1)
        run.assert_not_called()
        self.assertIn("DS RAM dump for before has 2 bytes", console.getvalue())


if __name__ == "__main__":
    unittest.main()
