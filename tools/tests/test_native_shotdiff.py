import unittest

from tools.native.shotdiff import screen_diff


class ScreenDiffTests(unittest.TestCase):
    def test_radius_allows_a_one_pixel_move_with_color_tolerance(self):
        source = [[(240, 0, 0), (0, 0, 0), (0, 0, 0)]]
        target = [[(0, 0, 0), (248, 0, 0), (0, 0, 0)]]
        self.assertEqual(screen_diff(source, target, 0, 1, 8, 0)[0], {(0, 0), (1, 0)})
        self.assertEqual(screen_diff(source, target, 0, 1, 8, 1)[0], set())
        self.assertEqual(screen_diff(target, source, 0, 1, 8, 1)[0], set())

    def test_radius_stays_on_its_own_screen(self):
        source = [[(240, 0, 0)], [(0, 0, 0)]]
        target = [[(0, 0, 0)], [(240, 0, 0)]]
        self.assertEqual(screen_diff(source, target, 0, 1, 8, 1), ({(0, 0)}, 240))
        self.assertEqual(screen_diff(target, source, 1, 2, 8, 1), ({(0, 1)}, 240))
