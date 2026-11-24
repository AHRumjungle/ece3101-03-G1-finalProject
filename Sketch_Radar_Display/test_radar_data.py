import unittest

from radar_data import RadarReading, parse_reading


class TestSerialFormat(unittest.TestCase):
    def test_normal_line(self):
        self.assertEqual(parse_reading("45,30\n"), RadarReading(45, 30))

    def test_fractional_distance_and_spaces(self):
        self.assertEqual(parse_reading("  90 , 32.5\r\n"), RadarReading(90, 32.5))

    def test_no_echo(self):
        self.assertEqual(parse_reading("180,-1"), RadarReading(180, -1))

    def test_zero_also_supported_as_no_echo(self):
        self.assertEqual(parse_reading("0,0"), RadarReading(0, 0))

    def test_bad_lines_ignored(self):
        for bad in ("", "Starting...", "45", "45,30,extra", "abc,30",
                    "-5,20", "181,20", "90,-3", "90,nan", "90,inf"):
            with self.subTest(line=bad):
                self.assertIsNone(parse_reading(bad))


if __name__ == "__main__":
    unittest.main()
