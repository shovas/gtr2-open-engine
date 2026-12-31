import unittest

from tools.joysim_guard import Watchdog, command_list


class JoysimGuardTest(unittest.TestCase):
    def setUp(self):
        self.commands = command_list("probe", steer=34000, brake=40000,
                                     throttle=35000)
        self.stops = []
        self.guard = Watchdog(self.commands, 10.0, 12.0, 0.2, 1.2,
                              lambda: self.stops.append("terminated"))

    def test_self_neutralizing_order(self):
        self.assertEqual([s.split()[-2:] for s in self.commands], [
            ["Z", "40000"], ["X", "34000"], ["Y", "35000"],
            ["Y", "32767"], ["X", "32767"], ["Z", "32767"]])
        for invalid in ("probe\nquit", "", "a b"):
            with self.assertRaises(ValueError):
                command_list(invalid, steer=34000, brake=40000, throttle=35000)
        with self.assertRaises(ValueError):
            command_list("probe", steer=0, brake=40000, throttle=35000)

    def test_dispatch_is_not_neutral_readback(self):
        for c in self.commands:
            self.guard.observe_dispatch(c)
        self.assertEqual(self.guard.check(10.1, 10.1, 1, 0,
                                         focus=True, slot_ok=True), "monitoring")
        self.assertEqual(self.guard.check(10.2, 10.2, 1.1, 0,
                                         focus=True, slot_ok=True,
                                         neutral_verified=True), "neutral_readback")

    def test_stale_or_deadline_terminates_once(self):
        self.assertEqual(self.guard.check(10.3, 10, 1, 0,
                                         focus=True, slot_ok=True), "stale_telemetry")
        self.guard.check(12, 12, 2, 0, focus=True, slot_ok=True)
        self.assertEqual(self.stops, ["terminated"])
        other = Watchdog(self.commands, 10, 12, 0.2, 1.2,
                         lambda: self.stops.append("deadline"))
        self.assertEqual(other.check(12, 12, 1, 0, focus=True, slot_ok=True), "deadline")
        self.assertEqual(self.stops[-1], "deadline")

    def test_bad_dispatch_and_unsafe_readings_terminate(self):
        self.guard.observe_dispatch(self.commands[1])
        self.assertEqual(self.guard.reason, "unexpected_dispatch")
        for kwargs, expected in [
            ({"speed": 1.2}, "speed_guard"),
            ({"focus": False}, "focus_or_slot_lost"),
            ({"slot_ok": False}, "focus_or_slot_lost"),
            ({"speed": float("nan")}, "invalid_telemetry"),
            ({"observed_at": 10.2}, "invalid_clock"),
        ]:
            guard = Watchdog(self.commands, 10, 12, 0.2, 1.2, lambda: None)
            data = dict(now=10.1, observed_at=10.1, et=1, speed=0,
                        focus=True, slot_ok=True)
            data.update(kwargs)
            self.assertEqual(guard.check(**data), expected)

    def test_fresh_rows_do_not_mask_stalled_engine_clock(self):
        self.assertEqual(self.guard.check(10.1, 10.1, 1, 0,
                                         focus=True, slot_ok=True), "monitoring")
        self.assertEqual(self.guard.check(10.31, 10.31, 1, 0,
                                         focus=True, slot_ok=True), "engine_clock_stalled")
        self.assertEqual(self.stops, ["terminated"])


if __name__ == "__main__":
    unittest.main()
