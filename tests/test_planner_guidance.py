"""Targeted guards for the fresh Planner guidance index and MACP pointers."""
import re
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
        cls.experiments = (ROOT / "docs/experiment-records/README.md").read_text(
            encoding="utf-8")

    def _files(self):
        directory = ROOT / "docs/planner-guidance"
        return sorted(directory.glob("G[0-9][0-9][0-9]-*.md"))

    def _rows(self):
        rows = {}
        for line in self.readme.splitlines():
            if not line.startswith("| G"):
                continue
            columns = [column.strip() for column in line.strip("|").split("|")]
            gid = columns[0].strip("* ")
            self.assertNotIn(gid, rows, f"duplicate index row {gid}")
            rows[gid] = columns
        return rows

    def test_live_board_schema_and_guidance_index_are_valid(self):
        board = macp_board.loads(self.board)
        macp_board.validate(board)
        self.assertEqual(set(board), {"schema_version", "revision", "next_unit",
                                     "sessions", "units", "handoffs", "locks",
                                     "budgets", "reservations"})
        self.assertEqual(board["schema_version"], 3)
        self.assertGreaterEqual(board["revision"], 1)
        active = [gid for gid, row in self._rows().items()
                  if row[1].strip("* ") == "ACTIVE"]
        self.assertEqual(sorted(macp_board.active_guidance(self.readme)), sorted(active))

    def test_guidance_index_and_pointer_links(self):
        self.assertIn("| ID | Status |", self.readme)
        self.assertIn("globally increasing IDs", self.readme)
        for field in ("Guidance ID", "Status", "Published", "Updated", "Author",
                      "Scope", "Source commit", "Evidence base", "Supersedes",
                      "Superseded by"):
            self.assertIn(f"**{field}:**", self.readme)
        for path in ("docs/planner-guidance/README.md", "docs/agent-board.json"):
            self.assertIn(path, self.agents)
        self.assertIn("docs/MISSION.md", self.agents)
        for path in ("planner-guidance/README.md", "agent-board.json",
                     "agent-board-archive-20261219.md", "MACP_MIGRATION_PLAN.md"):
            self.assertIn(path, self.pointer)
        self.assertIn("multi-agent-protocol.md", self.pointer)

    def test_guidance_metadata_and_index_stay_in_sync(self):
        rows = self._rows()
        files = self._files()
        file_ids = {path.name.split("-", 1)[0] for path in files}
        self.assertEqual(set(rows), file_ids)
        required = ("Guidance ID", "Status", "Published", "Updated", "Author",
                    "Scope", "Source commit", "Evidence base", "Supersedes",
                    "Superseded by")
        allowed = {"ACTIVE", "CONSUMED", "SUPERSEDED", "WITHDRAWN"}
        for path in files:
            text = path.read_text(encoding="utf-8")
            for field in required:
                self.assertRegex(text, rf"(?mi)^- \*\*{re.escape(field)}:\*\*",
                                 f"{path.name}: missing {field}")
            gid = re.search(r"(?mi)^- \*\*Guidance ID:\*\*\s*(G\d{3})\b", text)
            status = re.search(r"(?mi)^- \*\*Status:\*\*\s*`?([A-Z]+)`?", text)
            self.assertIsNotNone(gid, path.name)
            self.assertIsNotNone(status, path.name)
            self.assertTrue(path.name.startswith(gid.group(1) + "-"), path.name)
            self.assertIn(status.group(1), allowed, path.name)
            row = rows[gid.group(1)]
            self.assertEqual(row[1].strip("* "), status.group(1))
            link = re.search(r"\[[^\]]+\]\(([^)]+)\)", row[6])
            self.assertIsNotNone(link, f"{gid.group(1)}: missing index link")
            self.assertEqual(link.group(1), path.name)

    def test_protocol_keeps_guidance_review_and_bump_lifecycles_distinct(self):
        for phrase in ("## 5.1 Work units", "### 5.2 Versioned forward guidance",
                       "### 5.3 Worker–Planner bump loop", "blocker report",
                       "responsive, bounded bump plan", "does not complete or review the unit",
                       "DEVIATION", "SUPERSEDED"):
            self.assertIn(phrase.casefold(), self.protocol.casefold())
        self.assertIn("docs/planner-guidance/README.md", self.protocol)
        self.assertIn(macp_board.BOARD, self.protocol)
        self.assertIn('"op":"budget"', self.protocol)
        self.assertIn("never authorizes", self.protocol)
        self.assertIn("slot keys are globally unique across agents and target engines",
                      self.protocol.casefold())

    def test_experiment_record_adaptation_preserves_source_contract(self):
        for phrase in ("EXP-<YYYYMMDD>-<short-topic>.json", "one agent owns each file",
                       "competing explanations", "planned discriminator",
                       "resolve an open handoff", "acceptance-critical evidence"):
            self.assertIn(phrase, self.experiments)

    def test_duplicate_guidance_rows_are_rejected(self):
        valid = "| ID | Status |\n|---|---|\n| G001 | **ACTIVE** |\n"
        self.assertEqual(macp_board.active_guidance(valid), ["G001"])
        with self.assertRaisesRegex(ValueError, "duplicate"):
            macp_board.active_guidance(valid + "| G001 | **ACTIVE** |\n")


if __name__ == "__main__":
    unittest.main()
