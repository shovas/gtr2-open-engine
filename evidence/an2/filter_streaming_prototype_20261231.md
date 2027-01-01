# Streaming opponent-filter prototype (2026-12-31)

**Partial; no production routing.** The test-only candidate processes all filter terms with no explicit heap allocation while retaining the legacy first 48 property spans and `strncasecmp` behavior. It uses the existing delimiter and persistent mode rules, including OR taking precedence over failed AND terms, NOT veto, and wildcard requiring at least one property. Existing pool allocations and their failure behavior are unchanged. No original semantics are inferred.

The 12,000 fixed-seed synthetic cases passed against the actual legacy matcher in each of C, C.UTF-8 and en_US.UTF-8. Controls cover NULL/empty, directives, consecutive operators, high bytes, long prefixes, 48/49/256 filter boundaries, late OR/AND/NOT, property 48/49, a literal property `|`, exact versus non-exact directives and wildcard-empty behavior. Above-cap filter cases compare the checked API only under C locale and with at most 48 property terms; the checked API's uncapped-property semantics are deliberately different. Neither host locale behavior nor these cases prove Windows CRT equivalence.

The pool fixture compiles actual `apps_field.c:pool_make` and actual catalogue-admission bodies with synthetic catalogues. The test-generated candidate version changes only the `car_in_pool` matcher call; production is untouched. Both legacy and candidate controls pass: retained 74-term input reaches the synthetic late `2009 NotAI` candidate only with streaming, full-property `NO_AI` excludes exact tokens, the upstream rFm admission still constrains the pool, same-key caching and a championship **mode flag** behave as tested, late veto differs, and the existing no-rFm accepted-car fallback can include NO_AI. This is not championship UI, live VFS or original SafetyCar/NotAI semantics. Retained-filter bytes are passed via stdin, pinned to the appended SHA-256 from Card99ch, and never printed. Named source hashes and the evidence source are checked before/after the two builds.

The guarded stock proxy was attempted once, using the existing collector with no-follow/stability checks, a 256 KiB initial file-size limit and a post-read aggregate threshold reduced by 256 KiB + 1 byte so a trigger read cannot exceed 8 MiB/root. The collector requests up to 256 KiB + 1 byte per file after its size check; if a file grows concurrently, the literal 256 KiB per-file read cap was not guaranteed. The stopped run did not retain enough stage data to determine whether this occurred. The exact appended filter hash and prior root counts/bytes/manifests were pinned, and named sources/evidence/controller were checked for before/after stability. The command was:

```sh
python3 tests/test_rfm_stream_filter_corpus.py --gtr2-root ../isimotor/GTR2Steam/GameData/Teams --rf1-root ../isimotor/RF1Vanilla/GameData/Vehicles
```

It emitted only `STOP RuntimeError` on stderr and no stdout. The wrapper intentionally suppresses exception details; the first failing condition/stage and whether the benchmark child started are unknown. The wrapper source exits 2 for an exception, but the coordinator did not retain the process exit-code field, so 2 is source-inferred rather than observed. No corpus output, coverage, verdict or proxy timing follows; do not retry unchanged. The 2.0 proxy gate cannot be evaluated. Exact root paths above are project-relative; raw source content and filter text were not emitted.

## Synthetic measurements

`python3 tests/test_rfm_stream_filter_pool.py` and `python3 tests/test_rfm_stream_filter_prototype.py` produced:

```text
POOL synthetic admission/cache/championship/fallback/late-terms PASS
POOL synthetic admission/cache/championship/fallback/late-terms PASS
DIFFERENTIAL locale=C cases=12000 PASS
DIFFERENTIAL locale=C.UTF-8 cases=12000 PASS
DIFFERENTIAL locale=en_US.UTF-8 cases=12000 PASS
BOUNDARIES filter=48/49/256 properties=48/49 late=OR/AND/NOT wildcard/precedence/directives PASS
BATCH scenario=short batch=0 mode=legacy seconds=0.004469 calls=30000
BATCH scenario=short batch=0 mode=candidate seconds=0.002742 calls=30000
BATCH scenario=short batch=1 mode=candidate seconds=0.002590 calls=30000
BATCH scenario=short batch=1 mode=legacy seconds=0.004423 calls=30000
BATCH scenario=short batch=2 mode=legacy seconds=0.004366 calls=30000
BATCH scenario=short batch=2 mode=candidate seconds=0.002641 calls=30000
BATCH scenario=short batch=3 mode=candidate seconds=0.002593 calls=30000
BATCH scenario=short batch=3 mode=legacy seconds=0.004367 calls=30000
BATCH scenario=short batch=4 mode=legacy seconds=0.004392 calls=30000
BATCH scenario=short batch=4 mode=candidate seconds=0.002877 calls=30000
BATCH scenario=adversarial batch=0 mode=legacy seconds=0.002326 calls=256
BATCH scenario=adversarial batch=0 mode=candidate seconds=0.020701 calls=256
BATCH scenario=adversarial batch=1 mode=candidate seconds=0.020804 calls=256
BATCH scenario=adversarial batch=1 mode=legacy seconds=0.002255 calls=256
BATCH scenario=adversarial batch=2 mode=legacy seconds=0.002313 calls=256
BATCH scenario=adversarial batch=2 mode=candidate seconds=0.020845 calls=256
BATCH scenario=adversarial batch=3 mode=candidate seconds=0.020990 calls=256
BATCH scenario=adversarial batch=3 mode=legacy seconds=0.002256 calls=256
BATCH scenario=adversarial batch=4 mode=legacy seconds=0.002256 calls=256
BATCH scenario=adversarial batch=4 mode=candidate seconds=0.020943 calls=256
MAXRSS_KIB 8808
SUMMARY scenario=short legacy_median=0.004392 candidate_median=0.002641 ratio=0.6013
SUMMARY scenario=adversarial legacy_median=0.002256 candidate_median=0.020845 ratio=9.2398
GUARDS elapsed_s=0.369531 maxrss_kib=8808
```

The five batches alternate order per scenario. The short case runs 30,000 calls/batch; the synthetic adversarial case uses a 1023-byte filter, 48 same-length nonmatching properties and 256 calls/batch. In this run median candidate/legacy ratios were 0.60 for short and 9.24 for adversarial. These are host microbenchmarks on Linux x86-64, Intel Core i7-4770K, GCC 11.5.0, not the stock proxy, full pool rebuild or Windows runtime. The benchmark subprocess had a 30-second timeout and 64 MiB address-space limit; its reported peak RSS was 8,808 KiB and controller wall 0.37 s. Scratch preflight reported 7,948,640 KiB available on `${TMPDIR:-/tmp}`; compiler outputs use securely named temporary directories, but peak compiler scratch was not separately measured. No stock content is present in these outputs.

The unresolved synthetic `NotAI` difference independently blocks production routing under Card99cx, irrespective of synthetic timing. Catalogue acceptance remains on the legacy capped matcher and can exclude a candidate before the pool; no global admission, property-cap removal, error propagation, live roster, SafetyCar or original-parity claim is made. A future attempt to obtain a proxy result needs a separately recorded, privacy-reviewed staged diagnostic that reports a sanitized failure boundary, plus its own budget; this record does not authorize one. Independent review found no blocking synthetic algorithm or fixture issue. The coordinator reran the synthetic pool/differential tests: short median ratio 0.597 and adversarial 9.005, with no corpus retry. Named source hashes do not cover every transitive header or build input. No game, Wine, original runtime, network, production edit, Windows build or full suite was run.


**Later change (Card99dj):** Current no-rFm fallback excludes exact NO_AI tokens; the prototype pool fixture was updated accordingly. Its older fallback observation above is historical. See [fallback change](no_rfm_fallback_no_ai_20270101.md). The NotAI and stock-proxy stops remain.
