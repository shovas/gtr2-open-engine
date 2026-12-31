"""Offline building blocks for a bounded joysim probe; no game is launched here.

The game logs a command before dispatch, and a whole window.txt list cannot be
preempted by a later file. A caller must provide a termination callback bound
to its own game process, and must independently supply fresh telemetry.
"""

from __future__ import annotations

import math
import re
from dataclasses import dataclass
from typing import Callable


def command_list(device: str, *, steer: int, brake: int, throttle: int,
                 neutral: int = 32767) -> tuple[str, ...]:
    """Brake, steer, pulse throttle, then release throttle, steer and brake.

    X, Y and Z must be independently bound and polarity/calibration verified
    by the caller. There are no waits; commands execute one per game frame.
    """
    if not re.fullmatch(r"[A-Za-z0-9_-]{1,23}", device):
        raise ValueError("invalid joysim device id")
    if any(type(v) is not int or not 1 <= v <= 65535
           for v in (steer, brake, throttle, neutral)):
        raise ValueError("axis values must be integers from 1 to 65535")
    if any(v == neutral for v in (steer, brake, throttle)):
        raise ValueError("active axes must differ from neutral")
    return tuple(f"joysim axis {device} {axis} {value}" for axis, value in (
        ("Z", brake), ("X", steer), ("Y", throttle),
        ("Y", neutral), ("X", neutral), ("Z", neutral)))


@dataclass
class Watchdog:
    """Fail closed on stale telemetry, bad speed or an elapsed wall deadline.

    Times are caller-supplied monotonic seconds. Dispatch lines are *not*
    treated as proof that an axis changed. Termination must target only the
    caller's owned process; this class never discovers or signals a PID.
    """

    commands: tuple[str, ...]
    start: float
    deadline: float
    max_age: float
    max_speed: float
    terminate_owned: Callable[[], None]
    dispatch_count: int = 0
    terminated: bool = False
    reason: str = ""
    last_now: float = 0.0
    last_et: float | None = None
    et_changed_at: float = 0.0

    def __post_init__(self) -> None:
        if (not self.commands or not all(math.isfinite(x) for x in
                (self.start, self.deadline, self.max_age, self.max_speed))
                or self.deadline <= self.start or self.max_age <= 0
                or self.max_speed <= 0 or not callable(self.terminate_owned)):
            raise ValueError("invalid watchdog limits")
        self.last_now = self.start
        self.et_changed_at = self.start

    def _stop(self, reason: str) -> str:
        if not self.terminated:
            self.terminated, self.reason = True, reason
            self.terminate_owned()
        return self.reason

    def observe_dispatch(self, command: str) -> None:
        """Record the next logged dispatch, not a successful axis execution."""
        if self.terminated:
            return
        if (self.dispatch_count >= len(self.commands)
                or command != self.commands[self.dispatch_count]):
            self._stop("unexpected_dispatch")
            return
        self.dispatch_count += 1

    def check(self, now: float, observed_at: float, et: float, speed: float,
              *, focus: bool, slot_ok: bool, neutral_verified: bool = False) -> str:
        if self.terminated:
            return self.reason
        if not all(math.isfinite(x) for x in (now, observed_at, et, speed)):
            return self._stop("invalid_telemetry")
        if now < self.last_now or observed_at > now:
            return self._stop("invalid_clock")
        self.last_now = now
        if now >= self.deadline:
            return self._stop("deadline")
        if now - observed_at > self.max_age:
            return self._stop("stale_telemetry")
        if self.last_et is not None and et < self.last_et:
            return self._stop("engine_clock_reversed")
        if self.last_et is None or et > self.last_et:
            self.et_changed_at = now
        elif now - self.et_changed_at > self.max_age:
            return self._stop("engine_clock_stalled")
        self.last_et = et
        if not focus or not slot_ok:
            return self._stop("focus_or_slot_lost")
        if speed < 0 or speed >= self.max_speed:
            return self._stop("speed_guard")
        if neutral_verified and self.dispatch_count == len(self.commands):
            return "neutral_readback"
        return "monitoring"
