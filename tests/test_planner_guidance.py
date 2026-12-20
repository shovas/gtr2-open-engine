"""Targeted guards for the fresh Planner guidance index and MACP pointers."""
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))

import macp_board  # noqa: E402


class PlannerGuidanceTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.readme = (ROOT / "docs/planner-guidance/README.md").read_text(encoding="utf-8")
        cls.protocol = (ROOT / "docs/multi-agent-protocol.md").read_text(encoding="utf-8")
        cls.agents = (ROOT / "AGENTS.md").read_text(encoding="utf-8")
        cls.board = (ROOT / macp_board.BOARD).read_text(encoding="utf-8")
        cls.pointer = (ROOT / "docs/agent-board.md").read_text(encoding="utf-8")

    def test_live_board_schema_and_guidance_index_are_valid(self):
        board = macp_board.loads(self.board)
        macp_board.validate(board)
        self.assertEqual(set(board), {"schema_version", "revision", "next_unit",
                                     "sessions", "units", "handoffs", "locks",
                                     "budgets", "reservations"})
        self.assertEqual(board["schema_version"], 3)
        self.assertGreaterEqual(board["revision"], 1)
        self.assertEqual(macp_board.active_guidance(self.readme), [])

    def test_guidance_index_and_pointer_links(self):
        self.assertIn("| ID | Status |", self.readme)
        self.assertIn("globally increasing IDs", self.readme)
        for path in ("docs/planner-guidance/README.md", "docs/agent-board.json"):
            self.assertIn(path, self.agents)
        for path in ("planner-guidance/README.md", "agent-board.json",
                     "agent-board-archive-20261219.md", "MACP_MIGRATION_PLAN.md"):
            self.assertIn(path, self.pointer)
        self.assertIn("multi-agent-protocol.md", self.pointer)

    def test_protocol_keeps_guidance_review_and_bump_lifecycles_distinct(self):
        for phrase in ("## 5.1 Work units", "### 5.2 Versioned forward guidance",
                       "### 5.3 Worker–Planner bump loop", "blocker report",
                       "responsive, bounded bump plan", "does not complete or review the unit",
                       "DEVIATION", "SUPERSEDED"):
            self.assertIn(phrase.casefold(), self.protocol.casefold())
        self.assertIn("docs/planner-guidance/README.md", self.protocol)
        self.assertIn(macp_board.BOARD, self.protocol)

    def test_duplicate_guidance_rows_are_rejected(self):
        valid = "| ID | Status |\n|---|---|\n| G001 | **ACTIVE** |\n"
        self.assertEqual(macp_board.active_guidance(valid), ["G001"])
        with self.assertRaisesRegex(ValueError, "duplicate"):
            macp_board.active_guidance(valid + "| G001 | **ACTIVE** |\n")


if __name__ == "__main__":
    unittest.main()
