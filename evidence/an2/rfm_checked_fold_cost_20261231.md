# Checked matcher ASCII-fold cost (2026-12-31)

Paired synthetic host test; exact production checked matcher bodies were extracted into two isolated translation units, with only the candidate comparator changed. Both execute in the same process under the same host/compiler flags and five batches alternate execution order. Compiler scratch preflight reported 7.6 GiB free. The test executes with a 30 s timeout and 64 MiB address-space limit. Scenario 0 is the small filter; 1/2 are 512 filter terms versus 48 distinct/repeated properties; 3/4 are 512 versus 4096 distinct/repeated properties; 5 early mismatch, 6 case-only and 7 high bytes. Ratios are candidate median divided by baseline median (not median of individual paired ratios). The predeclared acceptance gates are ratios <=0.75 for scenarios 1 and 3 and <=1.10 for scenario 0, plus all correctness/resource checks. Translation-unit code layout, timing noise and synthetic long prefixes limit inference; this is not live game or Windows performance.

After the first paired pass, the candidate-source fault/overflow test and C-locale differential/locale-switch tests passed before integration. The checked comparator in `game/rfm.c` was then replaced with the bounded block skip; the legacy matcher and all callers remain unchanged. The actual production comparator passed independent guard-page tests at lengths 0/1/7/8/9/16/64/256, the 65,025 byte-pair and 25,000 multibyte C-locale oracle, and an isolated C.UTF-8 switch. The checked matcher fault/differential suite, legacy rFm matcher, pool and NotAI fixtures passed after integration. The coordinator reran the paired gate and actual-source fault/guard/locale regressions successfully, then ran `./scripts/check_limits.sh` and `./scripts/build_pc_linux.sh --mode release --jobs 4`; the Windows x64 target built.

The benchmark candidate and fixed baseline use extracted identical matcher bodies with explicitly substituted comparator variants; they are not calls through the separately linked production executable. Post-integration actual-body correctness is separately checked as above. The tests use synthetic inputs, no corpus contents or game runtime.

Raw paired results:

```text
CORRECTNESS byte_pairs=65025 random=25000 matcher=12000 guard_pages=pass
SAMPLE batch=0 scenario=0 mode=baseline seconds=0.059858 calls=100000
SAMPLE batch=0 scenario=0 mode=candidate seconds=0.029527 calls=100000
SAMPLE batch=0 scenario=1 mode=baseline seconds=0.059047 calls=64
SAMPLE batch=0 scenario=1 mode=candidate seconds=0.019481 calls=64
SAMPLE batch=0 scenario=2 mode=baseline seconds=0.001594 calls=64
SAMPLE batch=0 scenario=2 mode=candidate seconds=0.000715 calls=64
SAMPLE batch=0 scenario=3 mode=baseline seconds=0.092090 calls=64
SAMPLE batch=0 scenario=3 mode=candidate seconds=0.040121 calls=64
SAMPLE batch=0 scenario=4 mode=baseline seconds=0.082240 calls=64
SAMPLE batch=0 scenario=4 mode=candidate seconds=0.026229 calls=64
SAMPLE batch=0 scenario=5 mode=baseline seconds=0.002808 calls=50000
SAMPLE batch=0 scenario=5 mode=candidate seconds=0.002657 calls=50000
SAMPLE batch=0 scenario=6 mode=baseline seconds=0.002828 calls=50000
SAMPLE batch=0 scenario=6 mode=candidate seconds=0.003166 calls=50000
SAMPLE batch=0 scenario=7 mode=baseline seconds=0.002150 calls=50000
SAMPLE batch=0 scenario=7 mode=candidate seconds=0.002039 calls=50000
SAMPLE batch=1 scenario=0 mode=candidate seconds=0.029718 calls=100000
SAMPLE batch=1 scenario=0 mode=baseline seconds=0.060030 calls=100000
SAMPLE batch=1 scenario=1 mode=candidate seconds=0.020152 calls=64
SAMPLE batch=1 scenario=1 mode=baseline seconds=0.060014 calls=64
SAMPLE batch=1 scenario=2 mode=candidate seconds=0.000735 calls=64
SAMPLE batch=1 scenario=2 mode=baseline seconds=0.001669 calls=64
SAMPLE batch=1 scenario=3 mode=candidate seconds=0.041016 calls=64
SAMPLE batch=1 scenario=3 mode=baseline seconds=0.092494 calls=64
SAMPLE batch=1 scenario=4 mode=candidate seconds=0.026344 calls=64
SAMPLE batch=1 scenario=4 mode=baseline seconds=0.081967 calls=64
SAMPLE batch=1 scenario=5 mode=candidate seconds=0.002599 calls=50000
SAMPLE batch=1 scenario=5 mode=baseline seconds=0.002705 calls=50000
SAMPLE batch=1 scenario=6 mode=candidate seconds=0.002912 calls=50000
SAMPLE batch=1 scenario=6 mode=baseline seconds=0.002769 calls=50000
SAMPLE batch=1 scenario=7 mode=candidate seconds=0.002022 calls=50000
SAMPLE batch=1 scenario=7 mode=baseline seconds=0.002036 calls=50000
SAMPLE batch=2 scenario=0 mode=baseline seconds=0.059471 calls=100000
SAMPLE batch=2 scenario=0 mode=candidate seconds=0.030737 calls=100000
SAMPLE batch=2 scenario=1 mode=baseline seconds=0.059934 calls=64
SAMPLE batch=2 scenario=1 mode=candidate seconds=0.019964 calls=64
SAMPLE batch=2 scenario=2 mode=baseline seconds=0.001650 calls=64
SAMPLE batch=2 scenario=2 mode=candidate seconds=0.000723 calls=64
SAMPLE batch=2 scenario=3 mode=baseline seconds=0.091628 calls=64
SAMPLE batch=2 scenario=3 mode=candidate seconds=0.039997 calls=64
SAMPLE batch=2 scenario=4 mode=baseline seconds=0.082151 calls=64
SAMPLE batch=2 scenario=4 mode=candidate seconds=0.026065 calls=64
SAMPLE batch=2 scenario=5 mode=baseline seconds=0.002799 calls=50000
SAMPLE batch=2 scenario=5 mode=candidate seconds=0.002649 calls=50000
SAMPLE batch=2 scenario=6 mode=baseline seconds=0.002904 calls=50000
SAMPLE batch=2 scenario=6 mode=candidate seconds=0.002970 calls=50000
SAMPLE batch=2 scenario=7 mode=baseline seconds=0.002078 calls=50000
SAMPLE batch=2 scenario=7 mode=candidate seconds=0.002016 calls=50000
SAMPLE batch=3 scenario=0 mode=candidate seconds=0.029981 calls=100000
SAMPLE batch=3 scenario=0 mode=baseline seconds=0.059280 calls=100000
SAMPLE batch=3 scenario=1 mode=candidate seconds=0.019305 calls=64
SAMPLE batch=3 scenario=1 mode=baseline seconds=0.059404 calls=64
SAMPLE batch=3 scenario=2 mode=candidate seconds=0.000715 calls=64
SAMPLE batch=3 scenario=2 mode=baseline seconds=0.001598 calls=64
SAMPLE batch=3 scenario=3 mode=candidate seconds=0.039807 calls=64
SAMPLE batch=3 scenario=3 mode=baseline seconds=0.091459 calls=64
SAMPLE batch=3 scenario=4 mode=candidate seconds=0.026332 calls=64
SAMPLE batch=3 scenario=4 mode=baseline seconds=0.083913 calls=64
SAMPLE batch=3 scenario=5 mode=candidate seconds=0.002589 calls=50000
SAMPLE batch=3 scenario=5 mode=baseline seconds=0.002653 calls=50000
SAMPLE batch=3 scenario=6 mode=candidate seconds=0.002885 calls=50000
SAMPLE batch=3 scenario=6 mode=baseline seconds=0.002875 calls=50000
SAMPLE batch=3 scenario=7 mode=candidate seconds=0.001993 calls=50000
SAMPLE batch=3 scenario=7 mode=baseline seconds=0.002176 calls=50000
SAMPLE batch=4 scenario=0 mode=baseline seconds=0.061514 calls=100000
SAMPLE batch=4 scenario=0 mode=candidate seconds=0.029854 calls=100000
SAMPLE batch=4 scenario=1 mode=baseline seconds=0.060015 calls=64
SAMPLE batch=4 scenario=1 mode=candidate seconds=0.019301 calls=64
SAMPLE batch=4 scenario=2 mode=baseline seconds=0.001597 calls=64
SAMPLE batch=4 scenario=2 mode=candidate seconds=0.000745 calls=64
SAMPLE batch=4 scenario=3 mode=baseline seconds=0.093514 calls=64
SAMPLE batch=4 scenario=3 mode=candidate seconds=0.041125 calls=64
SAMPLE batch=4 scenario=4 mode=baseline seconds=0.085672 calls=64
SAMPLE batch=4 scenario=4 mode=candidate seconds=0.032469 calls=64
SAMPLE batch=4 scenario=5 mode=baseline seconds=0.004301 calls=50000
SAMPLE batch=4 scenario=5 mode=candidate seconds=0.004586 calls=50000
SAMPLE batch=4 scenario=6 mode=baseline seconds=0.004871 calls=50000
SAMPLE batch=4 scenario=6 mode=candidate seconds=0.004291 calls=50000
SAMPLE batch=4 scenario=7 mode=baseline seconds=0.002190 calls=50000
SAMPLE batch=4 scenario=7 mode=candidate seconds=0.002090 calls=50000
MAXRSS_KIB 9420
SUMMARY scenario=0 baseline_median=0.059858 baseline_range=0.059280..0.061514 candidate_median=0.029854 candidate_range=0.029527..0.030737 ratio=0.4987
SUMMARY scenario=1 baseline_median=0.059934 baseline_range=0.059047..0.060015 candidate_median=0.019481 candidate_range=0.019301..0.020152 ratio=0.3250
SUMMARY scenario=2 baseline_median=0.001598 baseline_range=0.001594..0.001669 candidate_median=0.000723 candidate_range=0.000715..0.000745 ratio=0.4524
SUMMARY scenario=3 baseline_median=0.092090 baseline_range=0.091459..0.093514 candidate_median=0.040121 candidate_range=0.039807..0.041125 ratio=0.4357
SUMMARY scenario=4 baseline_median=0.082240 baseline_range=0.081967..0.085672 candidate_median=0.026332 candidate_range=0.026065..0.032469 ratio=0.3202
SUMMARY scenario=5 baseline_median=0.002799 baseline_range=0.002653..0.004301 candidate_median=0.002649 candidate_range=0.002589..0.004586 ratio=0.9464
SUMMARY scenario=6 baseline_median=0.002875 baseline_range=0.002769..0.004871 candidate_median=0.002970 candidate_range=0.002885..0.004291 ratio=1.0330
SUMMARY scenario=7 baseline_median=0.002150 baseline_range=0.002036..0.002190 candidate_median=0.002022 candidate_range=0.001993..0.002090 ratio=0.9405
GUARD elapsed=2.245560 maxrss_kib=9420 decision=PASS
```

Post-integration repeat, with the test retaining the original bytewise comparator as its fixed baseline:

```text
CORRECTNESS byte_pairs=65025 random=25000 matcher=12000 guard_pages=pass
SAMPLE batch=0 scenario=0 mode=baseline seconds=0.060055 calls=100000
SAMPLE batch=0 scenario=0 mode=candidate seconds=0.034900 calls=100000
SAMPLE batch=0 scenario=1 mode=baseline seconds=0.063590 calls=64
SAMPLE batch=0 scenario=1 mode=candidate seconds=0.019559 calls=64
SAMPLE batch=0 scenario=2 mode=baseline seconds=0.001597 calls=64
SAMPLE batch=0 scenario=2 mode=candidate seconds=0.000713 calls=64
SAMPLE batch=0 scenario=3 mode=baseline seconds=0.091295 calls=64
SAMPLE batch=0 scenario=3 mode=candidate seconds=0.039706 calls=64
SAMPLE batch=0 scenario=4 mode=baseline seconds=0.093791 calls=64
SAMPLE batch=0 scenario=4 mode=candidate seconds=0.027022 calls=64
SAMPLE batch=0 scenario=5 mode=baseline seconds=0.002736 calls=50000
SAMPLE batch=0 scenario=5 mode=candidate seconds=0.002653 calls=50000
SAMPLE batch=0 scenario=6 mode=baseline seconds=0.002891 calls=50000
SAMPLE batch=0 scenario=6 mode=candidate seconds=0.003016 calls=50000
SAMPLE batch=0 scenario=7 mode=baseline seconds=0.002059 calls=50000
SAMPLE batch=0 scenario=7 mode=candidate seconds=0.002007 calls=50000
SAMPLE batch=1 scenario=0 mode=candidate seconds=0.029811 calls=100000
SAMPLE batch=1 scenario=0 mode=baseline seconds=0.059223 calls=100000
SAMPLE batch=1 scenario=1 mode=candidate seconds=0.019867 calls=64
SAMPLE batch=1 scenario=1 mode=baseline seconds=0.059393 calls=64
SAMPLE batch=1 scenario=2 mode=candidate seconds=0.000728 calls=64
SAMPLE batch=1 scenario=2 mode=baseline seconds=0.001596 calls=64
SAMPLE batch=1 scenario=3 mode=candidate seconds=0.039880 calls=64
SAMPLE batch=1 scenario=3 mode=baseline seconds=0.091333 calls=64
SAMPLE batch=1 scenario=4 mode=candidate seconds=0.025838 calls=64
SAMPLE batch=1 scenario=4 mode=baseline seconds=0.085431 calls=64
SAMPLE batch=1 scenario=5 mode=candidate seconds=0.002541 calls=50000
SAMPLE batch=1 scenario=5 mode=baseline seconds=0.002643 calls=50000
SAMPLE batch=1 scenario=6 mode=candidate seconds=0.003124 calls=50000
SAMPLE batch=1 scenario=6 mode=baseline seconds=0.002765 calls=50000
SAMPLE batch=1 scenario=7 mode=candidate seconds=0.002028 calls=50000
SAMPLE batch=1 scenario=7 mode=baseline seconds=0.002034 calls=50000
SAMPLE batch=2 scenario=0 mode=baseline seconds=0.058956 calls=100000
SAMPLE batch=2 scenario=0 mode=candidate seconds=0.029895 calls=100000
SAMPLE batch=2 scenario=1 mode=baseline seconds=0.059026 calls=64
SAMPLE batch=2 scenario=1 mode=candidate seconds=0.019439 calls=64
SAMPLE batch=2 scenario=2 mode=baseline seconds=0.001607 calls=64
SAMPLE batch=2 scenario=2 mode=candidate seconds=0.000713 calls=64
SAMPLE batch=2 scenario=3 mode=baseline seconds=0.091921 calls=64
SAMPLE batch=2 scenario=3 mode=candidate seconds=0.039810 calls=64
SAMPLE batch=2 scenario=4 mode=baseline seconds=0.083197 calls=64
SAMPLE batch=2 scenario=4 mode=candidate seconds=0.025993 calls=64
SAMPLE batch=2 scenario=5 mode=baseline seconds=0.002786 calls=50000
SAMPLE batch=2 scenario=5 mode=candidate seconds=0.002591 calls=50000
SAMPLE batch=2 scenario=6 mode=baseline seconds=0.002893 calls=50000
SAMPLE batch=2 scenario=6 mode=candidate seconds=0.002906 calls=50000
SAMPLE batch=2 scenario=7 mode=baseline seconds=0.002074 calls=50000
SAMPLE batch=2 scenario=7 mode=candidate seconds=0.001982 calls=50000
SAMPLE batch=3 scenario=0 mode=candidate seconds=0.029534 calls=100000
SAMPLE batch=3 scenario=0 mode=baseline seconds=0.059365 calls=100000
SAMPLE batch=3 scenario=1 mode=candidate seconds=0.019418 calls=64
SAMPLE batch=3 scenario=1 mode=baseline seconds=0.059066 calls=64
SAMPLE batch=3 scenario=2 mode=candidate seconds=0.000750 calls=64
SAMPLE batch=3 scenario=2 mode=baseline seconds=0.001623 calls=64
SAMPLE batch=3 scenario=3 mode=candidate seconds=0.039702 calls=64
SAMPLE batch=3 scenario=3 mode=baseline seconds=0.090656 calls=64
SAMPLE batch=3 scenario=4 mode=candidate seconds=0.026094 calls=64
SAMPLE batch=3 scenario=4 mode=baseline seconds=0.081694 calls=64
SAMPLE batch=3 scenario=5 mode=candidate seconds=0.002575 calls=50000
SAMPLE batch=3 scenario=5 mode=baseline seconds=0.002642 calls=50000
SAMPLE batch=3 scenario=6 mode=candidate seconds=0.002950 calls=50000
SAMPLE batch=3 scenario=6 mode=baseline seconds=0.002866 calls=50000
SAMPLE batch=3 scenario=7 mode=candidate seconds=0.002005 calls=50000
SAMPLE batch=3 scenario=7 mode=baseline seconds=0.002051 calls=50000
SAMPLE batch=4 scenario=0 mode=baseline seconds=0.058937 calls=100000
SAMPLE batch=4 scenario=0 mode=candidate seconds=0.031749 calls=100000
SAMPLE batch=4 scenario=1 mode=baseline seconds=0.059061 calls=64
SAMPLE batch=4 scenario=1 mode=candidate seconds=0.019260 calls=64
SAMPLE batch=4 scenario=2 mode=baseline seconds=0.001602 calls=64
SAMPLE batch=4 scenario=2 mode=candidate seconds=0.000739 calls=64
SAMPLE batch=4 scenario=3 mode=baseline seconds=0.090378 calls=64
SAMPLE batch=4 scenario=3 mode=candidate seconds=0.040188 calls=64
SAMPLE batch=4 scenario=4 mode=baseline seconds=0.083553 calls=64
SAMPLE batch=4 scenario=4 mode=candidate seconds=0.026321 calls=64
SAMPLE batch=4 scenario=5 mode=baseline seconds=0.002746 calls=50000
SAMPLE batch=4 scenario=5 mode=candidate seconds=0.002666 calls=50000
SAMPLE batch=4 scenario=6 mode=baseline seconds=0.002916 calls=50000
SAMPLE batch=4 scenario=6 mode=candidate seconds=0.004323 calls=50000
SAMPLE batch=4 scenario=7 mode=baseline seconds=0.002797 calls=50000
SAMPLE batch=4 scenario=7 mode=candidate seconds=0.002002 calls=50000
MAXRSS_KIB 9428
SUMMARY scenario=0 baseline_median=0.059223 baseline_range=0.058937..0.060055 candidate_median=0.029895 candidate_range=0.029534..0.034900 ratio=0.5048
SUMMARY scenario=1 baseline_median=0.059066 baseline_range=0.059026..0.063590 candidate_median=0.019439 candidate_range=0.019260..0.019867 ratio=0.3291
SUMMARY scenario=2 baseline_median=0.001602 baseline_range=0.001596..0.001623 candidate_median=0.000728 candidate_range=0.000713..0.000750 ratio=0.4544
SUMMARY scenario=3 baseline_median=0.091295 baseline_range=0.090378..0.091921 candidate_median=0.039810 candidate_range=0.039702..0.040188 ratio=0.4361
SUMMARY scenario=4 baseline_median=0.083553 baseline_range=0.081694..0.093791 candidate_median=0.026094 candidate_range=0.025838..0.027022 ratio=0.3123
SUMMARY scenario=5 baseline_median=0.002736 baseline_range=0.002642..0.002786 candidate_median=0.002591 candidate_range=0.002541..0.002666 ratio=0.9470
SUMMARY scenario=6 baseline_median=0.002891 baseline_range=0.002765..0.002916 candidate_median=0.003016 candidate_range=0.002906..0.004323 ratio=1.0432
SUMMARY scenario=7 baseline_median=0.002059 baseline_range=0.002034..0.002797 candidate_median=0.002005 candidate_range=0.001982..0.002028 ratio=0.9738
GUARD elapsed=2.239527 maxrss_kib=9428 decision=PASS
```

Independent final review found the integrated comparator semantically matches the measured candidate. The paired synthetic gate mitigates the specific long-prefix slowdown but does not establish representative vehicle-catalogue cost or live game performance. Compiler scratch peak was not measured; benchmark address-space and time limits apply to execution.
