# AN2 long career/profile filter roundtrip — 2026-12-31

## Baseline and cause

Card76's disposable pre-run PLR and the retained `rFactor.cch` each carried the same 560-byte vehicle filter. After that earlier run, CURNT, PRACT and QUICK Allowed Vehicles each held exactly its first 254 bytes, ending inside a class token. The source profile and CCH were unchanged. The complete original bytes remain in the private Card76 bundle and the writable test fixture; no game content is copied here.

`game/career.c:779` parses `SinglePlayerFilter` into a 1024-byte field; `game/apps.c:658–663` transfers it; `game/apps_field.c:146–153` synchronously writes the three PLR keys. Before this fix, `game/common.c:str_unquote` copied the quoted input to a 256-byte temporary, leaving 254 bytes after its opening quote. The exact prefix and source path support that as the truncation cause. This is a port-side data-loss defect; original GTR2 save behavior was not compared.

## Change and focused validation

Commit `67c1af5` removes the temporary and scans trim/quote boundaries in the source, then uses a cap-bounded overlap-safe copy. The new `tests/test_str_unquote.c` covers a 560-byte quoted value, short quoted/unquoted whitespace, first/missing closing quote, cap zero/small, null source, same-buffer and overlapping aliases. The baseline helper failed only the long case at 254 bytes; the corrected focused test returned `PASS`. An independent focused compile/run used `cc -std=c99 -O0 -ffunction-sections -fdata-sections -Igame game/common.c tests/test_str_unquote.c -Wl,--gc-sections` in a secure temporary directory and passed.

One Linux-hosted Windows cross-build (`timeout 300s ./scripts/build_pc_linux.sh --mode release --jobs 4`) returned 0 after 6.997 s and 21 Ninja actions. New `dist/rfpc/rfpc.exe` SHA-256: `01528178e77858451aef24ef3cab8634c94772359a8c9e0be4ebbb9492b31fad`; staged BUILD_INFO SHA-256: `1bea93236f662459544066c48e249e9ab14e907afa8f4559dc536b5292eeb91b`, source HEAD `67c1af5`, clean. No package or full suite was run.

## One bounded port run

The independently reviewed PREPARE bundle SHA-256 was `89828e419bf50f82732bbe79508e4c483cbd55aa1fe8d78b19fe2a8a3e3b66e7`. A fresh private writable copy used `log`, `track=4Imol`, the NGT Porsche, `opponents=0`, `race`, `drive`. It sent no pit/input command and made no HUD change. Its retained CCH seed SHA-256 was `b925a454c13a1549784a047889ce56cbc806a0c70f90cb4c00d52f78faaf9455`; its PLR seed SHA-256 was `350d40d967f7b26aad8748950deeba86d021f9247d40caa61301668337dc3235`.

The log loaded the copied profile/controller and reached `session: Race begins (type 7, 0 AI)` then `green: Race at 10.35 s`, on Vulkan 1.4/NVIDIA GeForce GTX 1060 (driver 580.196.11). The private before/after CCH and the source CCH retained the same hash. The private before/after PLR and source PLR retained the same hash. The explicit oracle reported `PASS: 560-byte CCH filter unchanged and byte-equal in CURNT/PRACT/QUICK`. The controller remained byte-identical. Wrapper and cleanup rc were 0; no cleanup issue or surviving owned process/display/lock was found. All 44 RUN manifest entries verified; RUN manifest SHA-256: `c61bfb96aed51c6872766feb26dfa466e9089b091892415cbf34905488e7718a`. Raw pins, script, profile/CCH byte copies, logs, source readbacks and manifests are in `../open-gtr2-evidence/an2_long_filter_roundtrip_20261231.cuxCb8/`.

This verifies one copied GTR2 profile's long-filter structural roundtrip on the port. It does not prove every profile format, car selection outcome, original GTR2 normalization, or the separate cockpit PITBOARD appearance. No runtime retry occurred.
