# B8 original Driving School timing path: static trace

Date: 2026-12-27  
Method: read-only inspection of the locally available GTR2 1.1000 reference decompilation under
`/home/agentshare/gtr2.1`. No original code or decompiler output was copied into this repository.

## Findings

`src/race_career/0x0002d160_M_DrivingSchool_LoadGhostFile.c` reads the lesson's
`LineTimeTolerance` into object field `+0x24` and `GhostRelativeTime` into `+0x1A8` (lines 84–90).
`src/race_career/0x0002dea0_M_DrivingSchool_StartLesson.c` resets result field `+0x403` to zero,
then uses `+0x1A8` in the replay-load start-time argument (lines 42 and 95–101).

In `src/race_career/0x0002e2a0_M_DrivingSchool_ProcessFrame.c`, the line-time difference is
written to `+0x1E8`. The routine adds `LineTimeTolerance` when `GhostRelativeTime` is zero;
otherwise it subtracts `GhostRelativeTime`. Negative adjusted values are clamped to zero (lines
106–121). In the completion path, it compares the adjusted field to zero, then to tolerance:
result field `+0x403` receives `2`, `3`, or `4` in the respective branches (lines 217–278). An
independent earlier path writes `7` (line 140).

## Interpretation and limits

The original's timing path is conditional on `GhostRelativeTime`; it is not merely a display-only
field. The trace directly identifies branch arithmetic and internal result codes, but not the
meaning of the line-time difference's sign, the visible labels for codes `2/3/4/7`, the persisted
grade mapping, or sampled boundary behavior. The corpus description hypothesis (especially its
Gold-margin reading) therefore remains unverified. This evidence narrows the original runtime
matrix and justifies retaining it; it does not justify changing `ds_classify_attempt()`.

No binary was executed for this observation, and no gameplay outcome was collected. Original GUI
navigation remains gated on discovering a materially different, evidence-backed activation path.
See `knowledge/topics/gtr2-binary-reverse.md` §Driving School timing verdict path and
`docs/MISSION.md` B8 queue item for follow-up.

## Consumer cross-reference follow-up

A source-tree search for `mbr_0x403` found writes in `M_DrivingSchool_StartLesson` and
`M_DrivingSchool_ProcessFrame`, but no additional named-field reads in the available C source.
`ProcessFrame` also writes `mbr_0x408` and timing `field_0x40c`, while
`M_FinishReplaySession` initializes `field_0x40c` and clears `mbr_0x408`. This search does not
exclude unnamed/aliased accesses in other generated decompilation, so it is not proof that a
consumer is absent. The search did not map internal result codes to persisted lesson grades.
The main game loop (`M_Game_MainGameLoop` at `0x336F0`, source line 103) calls
`M_DrivingSchool_ProcessFrame` without assigning its return value, so that call site does not
provide a result-code mapping either.
