# Authoritative local copies

When the same project exists in multiple locations, use the canonical copy below unless a task states otherwise.

| Project | Canonical (this workspace) | Other copies / notes |
|---|---|---|
| Open-rFactor | `../Open-rFactor` (`$HOME/Open-rFactor`, git repo) | `/home/agentshare/isimotor/Open-rFactor` exists (git metadata not accessible to this user; readable tree). `../isimotor/open-rFactor` appears to be an rFactor install-shaped runtime folder (contains `rFactor.exe` PE32), not source. |
| ISI docs archive | `../isimotor/ISI-Documentation-Archive` for this corpus; `/home/agentshare/isimotor/ISI-Documentation-Archive` also present | Confirm before editing; prefer read-only use. |
| rfactortools | `../isimotor/rfactortools` and `/home/agentshare/isimotor/rfactortools` both present | Treat as read-only references; compare hashes/heads before assuming identical. |
| gtr2-agent-tools | `/home/agentshare/gtr2-agent-tools` (user-owned, git repo) | `../isimotor/gtr2-agent-tools` is root-owned/read-only copy. |
| gtr2-agent-conv / conversion project | `/home/agentshare/gtr2-agent-conv` and `../isimotor/project` appear related | Different names/locations; verify before edits. |
| GTR2 install reference | `../isimotor/GTR2Steam` | Most pertinent GTR2 folder. |
| rFactor 1 install reference | `../isimotor/RF1Vanilla` | Most pertinent RF1 folder. |

## Rule
- Default to read-only. If a task requires edits, pick the writable, canonical repo and record the choice. Never edit external-mount root-owned copies.