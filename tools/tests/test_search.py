import hashlib
import unittest
from unittest.mock import patch

from tools import search


class Clock:
    def __init__(self):
        self.value = 0.0

    def now(self):
        return self.value


class CompilerPool:
    """Replace external compiler workers with deterministic scored results."""

    def __init__(self, clock, seconds_per_variant=0.0):
        self.clock = clock
        self.seconds_per_variant = seconds_per_variant

    def imap_unordered(self, worker, texts):
        for text in reversed(texts):
            self.clock.value += self.seconds_per_variant
            key = hashlib.sha1(text.encode()).hexdigest()[:16]
            score = int(text)
            yield key, score, 4 if score == 2 else 0


def evaluator(clock, deadline, seconds_per_variant=0.0):
    ev = search.Evaluator.__new__(search.Evaluator)
    ev.cache = {}
    ev.history = False
    ev.stored = set()
    ev.reused = set()
    ev.deadline = deadline
    ev.jobs = 2
    ev.count = 0
    ev.pool = CompilerPool(clock, seconds_per_variant)
    return ev


class EvaluatorDeadlineTests(unittest.TestCase):
    def test_stops_scheduling_variants_after_deadline(self):
        clock = Clock()
        ev = evaluator(clock, deadline=0.5, seconds_per_variant=0.2)
        texts = [str(i) for i in range(1, 17)]
        with patch.object(search.time, "monotonic", clock.now):
            costs = ev.many(texts)

        # In-flight work may finish, but the remaining search must stay pending.
        self.assertTrue(any(cost < 10 ** 9 for cost in costs))
        self.assertTrue(any(cost == 10 ** 9 for cost in costs))
        self.assertEqual(len(costs), 16)
        self.assertLessEqual(ev.count, 4)  # At most two worker waves in flight.

    def test_preserves_input_order_deduplication_and_cached_expired_results(self):
        clock = Clock()
        ev = evaluator(clock, deadline=1.0)
        with patch.object(search.time, "monotonic", clock.now):
            self.assertEqual(ev.many(["3", "1", "2", "3"]), [3, 1, 4, 3])
            self.assertEqual(ev.count, 3)
            clock.value = 2.0
            self.assertEqual(ev.many(["2", "3", "9"]), [4, 3, 10 ** 9])
            self.assertEqual(ev.count, 3)


if __name__ == "__main__":
    unittest.main()


class BestRawTests(unittest.TestCase):
    def test_lowest_raw_score_is_kept_even_when_its_cost_is_higher(self):
        clock = Clock()
        ev = evaluator(clock, deadline=10.0)
        ev.best_raw = (10 ** 9, 0, None)
        with patch.object(search.time, "monotonic", clock.now):
            costs = ev.many(["3", "2"])
        # "2" has size difference 4 (cost 2 + 2), "3" has none (cost 3).
        self.assertEqual(costs, [3, 4])
        self.assertEqual(ev.best_raw, (2, 4, "2"))
