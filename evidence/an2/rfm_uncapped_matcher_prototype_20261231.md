# Uncapped rFm matcher prototype (2026-12-31)

Test-only host prototype; production matcher unchanged. Execution imposed a 64 MiB address-space limit and 30 second wall timeout. The runner compiled with cc -O2 in a private temporary directory, then ran in C locale. Three batches compare 100,000 small-case calls per implementation. Differential cases use fixed seed 0x592178ab; boundary cases exercise late OR, AND, NOT and properties. Resource usage is process peak RSS (may include inherited high-water state); scale timings are 64 calls each.

The pre-registered decision is no integration recommendation for a mismatch, >64 MiB RSS, >30 seconds, or median small-case slowdown >3×. Passing this synthetic gate is not evidence of original parity, realistic catalogue performance, allocator integration, non-C locale behavior, or adversarial runtime for arbitrary-size inputs. The prototype reports allocation/overflow failure as -1, which requires a caller policy before production integration. Existing no-rFm fallback remains outside its scope.

For the distinct long-prefix synthetic case with 512 filter terms, the 48-property linear path took 0.009747 s per 64 calls while the 256-property sorted path took 0.003798 s; this threshold effect follows different lookup paths and is not a monotonic scaling result. The 4,096-property cases took 0.021646–0.027180 s per 64 calls. These are short single-run scale samples, so do not infer low-variance throughput or production performance from them.

```text
DIFFERENTIAL 12000 cases passed; boundaries 48/49/256 passed
SMALL batch=0 mode=baseline seconds=0.245554 calls=100000
SMALL batch=0 mode=prototype seconds=0.024840 calls=100000
SMALL batch=1 mode=baseline seconds=0.236252 calls=100000
SMALL batch=1 mode=prototype seconds=0.023940 calls=100000
SMALL batch=2 mode=baseline seconds=0.234981 calls=100000
SMALL batch=2 mode=prototype seconds=0.024203 calls=100000
SCALE type=repeated f=48 p=48 bytes=3119 seconds=0.000111 calls=64
SCALE type=repeated f=48 p=256 bytes=16639 seconds=0.001035 calls=64
SCALE type=repeated f=48 p=4096 bytes=266239 seconds=0.021646 calls=64
SCALE type=repeated f=256 p=48 bytes=3119 seconds=0.000389 calls=64
SCALE type=repeated f=256 p=256 bytes=16639 seconds=0.002069 calls=64
SCALE type=repeated f=256 p=4096 bytes=266239 seconds=0.022354 calls=64
SCALE type=repeated f=512 p=48 bytes=3119 seconds=0.000702 calls=64
SCALE type=repeated f=512 p=256 bytes=16639 seconds=0.003230 calls=64
SCALE type=repeated f=512 p=4096 bytes=266239 seconds=0.024388 calls=64
SCALE type=distinct f=48 p=48 bytes=3119 seconds=0.000570 calls=64
SCALE type=distinct f=48 p=256 bytes=16639 seconds=0.001110 calls=64
SCALE type=distinct f=48 p=4096 bytes=266239 seconds=0.022706 calls=64
SCALE type=distinct f=256 p=48 bytes=3119 seconds=0.004627 calls=64
SCALE type=distinct f=256 p=256 bytes=16639 seconds=0.002541 calls=64
SCALE type=distinct f=256 p=4096 bytes=266239 seconds=0.024984 calls=64
SCALE type=distinct f=512 p=48 bytes=3119 seconds=0.009747 calls=64
SCALE type=distinct f=512 p=256 bytes=16639 seconds=0.003798 calls=64
SCALE type=distinct f=512 p=4096 bytes=266239 seconds=0.027180 calls=64
MAXRSS_KIB 8776
GUARDS elapsed_seconds=1.041298 maxrss_kib=8776 small_median_ratio=0.1024
```

Independent source review found no blocking mismatch within the stated model, and coordinator reproduction passed 12,000 differential cases with 1.051 s elapsed, 8,780 KiB peak RSS and 0.0983 small-case median ratio. The prototype return `-1` is truthy in C: any future caller must explicitly check error before boolean use. Compiler scratch peak was not measured; the stated 64 MiB limit and RSS apply to benchmark execution only.
