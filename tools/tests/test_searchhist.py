import hashlib
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from tools import search

# search.py imports searchhist as a top-level module; patch that object.
searchhist = search.searchhist


class Pool:
    def __init__(self):
        self.compiled = []

    def imap_unordered(self, worker, texts):
        for text in texts:
            self.compiled.append(text)
            yield hashlib.sha1(text.encode()).hexdigest()[:16], int(text), 0


def evaluator(func, key):
    ev = search.Evaluator.__new__(search.Evaluator)
    ev.func, ev.history, ev.key = func, True, key
    ev.cache = searchhist.load_scores(func, key)
    ev.stored = set(ev.cache)
    ev.reused = set()
    ev.deadline = float("inf")
    ev.jobs = 2
    ev.count = 0
    ev.pool = Pool()
    return ev


class SearchHistoryTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        root = Path(self.tmp.name)
        self.patch = patch.object(searchhist, "history_dir", lambda func: root / func)
        self.patch.start()

    def tearDown(self):
        self.patch.stop()
        self.tmp.cleanup()

    def test_later_run_reuses_scores_instead_of_compiling(self):
        first = evaluator("f", "k1")
        self.assertEqual(first.many(["5", "7"]), [5, 7])
        self.assertEqual(first.pool.compiled, ["5", "7"])
        second = evaluator("f", "k1")
        self.assertEqual(second.many(["7", "9"]), [7, 9])
        self.assertEqual(second.pool.compiled, ["9"])
        self.assertEqual(len(second.reused), 1)

    def test_other_toolchain_key_starts_empty(self):
        evaluator("f", "k1").many(["5"])
        other = evaluator("f", "k2")
        other.many(["5"])
        self.assertEqual(other.pool.compiled, ["5"])

    def test_runs_round_trip(self):
        searchhist.add_run("f", draft="abc", modes="pragma,type", seconds=10, seed=1, start=9,
                           best=4, new=100, cached=0, best_hash="def", key="k1")
        rs = searchhist.runs("f")
        self.assertEqual(len(rs), 1)
        self.assertEqual((rs[0]["draft"], rs[0]["best"], rs[0]["seed"]), ("abc", "4", "1"))
        self.assertIn("cost 9 -> 4", searchhist.describe(rs[0]))


if __name__ == "__main__":
    unittest.main()
