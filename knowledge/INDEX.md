# Knowledge Index

Master discovery index. Keep <=16 KiB. Update when new sources/topics are examined.

## Topics

| Topic | Keywords / aliases | Summary | Detail |
|---|---|---|---|
| Open-rFactor reference | open-rfactor, rfpc, rfactor 1, parent engine, port base, vulkan, pc build | Local parent engine checkout; build/layout/constraints reference for Open-GTR2 | [../docs/OPEN_RFACTOR.md](../docs/OPEN_RFACTOR.md), [topics/open-rfactor-porting.md](topics/open-rfactor-porting.md) |
| /home/agentshare resources | agentshare, gtr2.1, gtr2-agent-tools, gtr2-agent-conv, isimotor, simwiki, rfactortools | Local machine reference materials for GTR2/ISI research and tooling | [../docs/AGENTSHARE.md](../docs/AGENTSHARE.md) |
| ../isimotor asset library | isimotor, gtr2steam, rf1vanilla, race07, gtl, quickbms, mas, game installs | External-mount ISI-motor game/tool/doc corpus used for evidence | [../docs/ISIMOTOR.md](../docs/ISIMOTOR.md), [topics/local-test-installs.md](topics/local-test-installs.md) |
| Authoritative copies | canonical copy, duplicate, which repo | Which local copy to use when duplicates exist | [topics/authoritative-copies.md](topics/authoritative-copies.md) |
| Codebase strategy / MVP | import, fork, snapshot, license, mvp, gtr2 deltas | Decision for how to base Open-GTR2 on Open-rFactor | [topics/codebase-strategy.md](topics/codebase-strategy.md), [../docs/PLAN.md](../docs/PLAN.md) |
| Wine setup | wine, xvfb, mfc100, gtr2dedicated, linux | Local Wine setup and writable game copies for running GTR2/RF1 | [topics/wine-setup.md](topics/wine-setup.md) |
| Project bootstrap | open-gtr2, scope, status, clean-room | Repo purpose, constraints, current bootstrap status | [../README.md](../README.md), [SUMMARY.md](SUMMARY.md) |
| Agent execution discipline | discipline, metacognition, strategic awareness, tunnel vision, fixation, goal drift, stagnation, reassessment, independent review, escalation, evidence | How to work here: plans stay provisional, consult knowledge first, evidence every claim, escalate blockers; scope note binds it to `AGENTS.md` and `docs/MISSION.md` | [../docs/AGENT_EXECUTION_DISCIPLINE.md](../docs/AGENT_EXECUTION_DISCIPLINE.md) |
| GTR2 ground / HAT | hat, ground, track_ground, no tdf, terrain, crash-track, donington, degenerate, zhuhai, monza, spa, holes, fall-through, flagged, tris_overlap, winding, keep_flagged, hatdump, hatdump.bin, hatcheck, HAT_Dedicated, ship_hat_load, record layout, f64, shipped fallback, seam, height field | GTR2 no-TDF tracks built a degenerate ground; fix + evidence; 3-track ground holes (K11); HAT flagging/winding checked and exonerated; `hatdump.bin` and `HAT_Dedicated` layouts — the shipped record is `f32 x, f64 y, f32 z` and the fallback read byte 8 (wrong) | [topics/gtr2-ground-hat.md](topics/gtr2-ground-hat.md) |
| Grid placement / K11 launch | grid, AIW, GridIndex, track_grid, ai_set_grid, g_grid_of, bot_make, front_z, phys_aiw_q, graphicaoffset, placement, green launch, ejection, impulse, saleen, collision sphere, expo, showroom, EXPO_FLOOR, GEN token, expand_gen_line, K11, gate 2 | How a car gets its starting pose; slot assignment verified correct; green-launch root cause (`<EXPO>` showroom meshes corrupting `front_z`) and its fix `89e87d0` | [topics/gtr2-grid-placement.md](topics/gtr2-grid-placement.md) |
| Autotest & log forensics | autotest, drive, fxdrive, carlog, simlog, hatdump, log rotate, log_1, sim line, st=, carlog id, reloc, incident, glview_log, probe, wine run, evidence | Reproducing runs headless, the `drive` requirement, log-rotation trap, log-line dictionary, probe method | [topics/autotest-log-forensics.md](topics/autotest-log-forensics.md) |
| GTR2 UIData archives | mas, gmotormas10, uidata, archive, type-0, raw member, zlib, menu assets | GTR2's UI archives are GMOTORMAS10 type-0; loader layout and raw-member ownership | [topics/gtr2-mas-gmotormas10.md](topics/gtr2-mas-gmotormas10.md) |
| GTR2 menu / profile flow | menu, mnu, layers, first start, profile, popup, playerlist, proftest, navtest, gtr2nav, click-through, monitor, MONITORPAGE, page=, credits | 51-layer menu loads whole; forced profile popup; LOAD/DELETE; scripted navigation; race-entry click-through and the MONITORPAGE mapping | [topics/gtr2-menu-profile-flow.md](topics/gtr2-menu-profile-flow.md) |
| GTR2 car physics files | hdc, eng, tyr, grb, hdv, torque, rpmtorque, tyrebrand, engine file, K12, no race, stationary | GTR2 `.car`->`.hdc` chain; `.eng`/`.tyr` vs rFactor `.ini`/`.tbc`; the no-torque/no-movement bug and fix | [topics/gtr2-car-physics-files.md](topics/gtr2-car-physics-files.md) |
| Safety car / AI traffic | safety car, sc_park_home, lead_park_wp, AUX, Safety Car Collidable, set_traffic, PhysRival, id -2, g_ai_spared, coll_pass, keep_gap, cap_b, field jam, donington, queue, stuck cars, K11 | Parked safety car on the racing line (no GTR2 AIW has `[AUX]`) stopped the field; fix `ae01e44`; why AI contacts are invisible to `incident:` | [topics/gtr2-safety-car-and-traffic.md](topics/gtr2-safety-car-and-traffic.md) |
| Release provenance tooling | build_info, provenance, dirty guard, verify, package, zip, checksums, make_release, orf_version | BUILD_INFO fields, dirty guard, zip verifier, one-command release, exe-embedded commit | [topics/release-provenance-tooling.md](topics/release-provenance-tooling.md) |
| MSVC probe build | msvc, cl.exe, wine, link, shims, strtof, fabsf, parity, PHYS_DOUBLE | Pure-MSVC local build under Wine: quirks, shims, packaging, reproducibility | [topics/msvc-probe-build.md](topics/msvc-probe-build.md) |

## Source lookup

See [SOURCES.md](SOURCES.md) for examined source paths, authority, and indexing status.
