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
| GTR2 ground / HAT | hat, ground, track_ground, no tdf, terrain, crash-track, donington, degenerate, zhuhai, monza, spa, holes, fall-through | GTR2 no-TDF tracks built a degenerate ground; fix + evidence; later: 3-track ground holes (K11) | [topics/gtr2-ground-hat.md](topics/gtr2-ground-hat.md) |
| GTR2 UIData archives | mas, gmotormas10, uidata, archive, type-0, raw member, zlib, menu assets | GTR2's UI archives are GMOTORMAS10 type-0; loader layout and raw-member ownership | [topics/gtr2-mas-gmotormas10.md](topics/gtr2-mas-gmotormas10.md) |
| GTR2 menu / profile flow | menu, mnu, layers, first start, profile, popup, playerlist, proftest, navtest, gtr2nav, click-through, monitor, MONITORPAGE, page=, credits | 51-layer menu loads whole; forced profile popup; LOAD/DELETE; scripted navigation; race-entry click-through and the MONITORPAGE mapping | [topics/gtr2-menu-profile-flow.md](topics/gtr2-menu-profile-flow.md) |
| GTR2 car physics files | hdc, eng, tyr, grb, hdv, torque, rpmtorque, tyrebrand, engine file, K12, no race, stationary | GTR2 `.car`->`.hdc` chain; `.eng`/`.tyr` vs rFactor `.ini`/`.tbc`; the no-torque/no-movement bug and fix | [topics/gtr2-car-physics-files.md](topics/gtr2-car-physics-files.md) |
| Release provenance tooling | build_info, provenance, dirty guard, verify, package, zip, checksums, make_release, orf_version | BUILD_INFO fields, dirty guard, zip verifier, one-command release, exe-embedded commit | [topics/release-provenance-tooling.md](topics/release-provenance-tooling.md) |
| MSVC probe build | msvc, cl.exe, wine, link, shims, strtof, fabsf, parity, PHYS_DOUBLE | Pure-MSVC local build under Wine: quirks, shims, packaging, reproducibility | [topics/msvc-probe-build.md](topics/msvc-probe-build.md) |

## Source lookup

See [SOURCES.md](SOURCES.md) for examined source paths, authority, and indexing status.
