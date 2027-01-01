# NotAI opponent-pool discriminator (2026-12-31)

The current port can include a synthetic `2009 NotAI` candidate in its ordinary opponent pool when catalogue admission and the filter allow it. It excludes exact case-insensitive `NO_AI` properties on its normal matching path. **This does not establish that original GTR2 treats `NotAI` as a reserved token, that the stock SafetyCar reaches an ordinary AI roster, or that the port is wrong.** No production behavior was changed.

Run from the repository root:

```sh
/usr/bin/time -f 'elapsed_seconds=%e peak_rss_kib=%M' python3 tests/test_notai_pool_discriminator.py
```

A compiler-scratch preflight showed 7.6 GiB available on the shared scratch mount; the focused synthetic fixture passed in 0.36 s with reported peak RSS 32,896 KiB. A securely named temporary directory holds only the compiled test and extracted source bodies and is removed on exit. The fixture reads the retained filter from `evidence/an2/player_pit_request_input_20261231.md` into memory; it does not write an asset or filter copy. It compiles actual `content.c:under`, `content_vehicle_accepted`, `name_hash` and `accept_vehicles`; actual `fsutil.c:path_base`; actual `apps_field.c:pool_make`, `rfm_admits` and `has_no_ai`; and the production `rfm_filter_match`. All catalog items, paths, class strings and positive reference depths are synthetic. These controlled preconditions are not a real content scan or proof that a particular car's references resolve.

| Controlled case | Observed port outcome |
|---|---|
| Present rFm filter `2009`, synthetic candidates under the selected VehiclesDir with sufficient `ref_need` | `2009 NotAI`, `2009 NO_AI`, a similar `NotAIExtra`, and `2009 X|NO_AI` are catalogue accepted. A `PACECAR`-only candidate is listed by the extra `|PACECAR` list filter but is **not** accepted by the `2009` filter. Wildcard pool includes the accepted `NotAI` and decoys, excludes exact `NO_AI`; it cannot use the unaccepted pace candidate. |
| Present rFm filter `*`, same inputs | Catalogue accepts every synthetic candidate; wildcard pool includes `NotAI`, ordinary, `NotAIExtra`, `X|NO_AI` and `PACECAR`, but excludes exact `NO_AI`, including mixed case. `|` is part of a property token, not a property delimiter. |
| Teams/Safetycar-style synthetic path outside `GameData/Vehicles` | With a restricted `2009` rFm filter it is not listed; with a present wildcard rFm filter the catalogue wildcard branch admits the Teams candidate and wildcard pool includes it. The live active VehiclesDir and actual installed reference outcomes were not measured here. |
| Retained 560-byte profile allowed-filter | The retained filter has 74 nonempty tokens; `2009` and `NotAI` occur at positions 73 and 74. With the controlled wildcard-admitted synthetic catalogue, the current 48-filter-term matcher omits the `2009 NotAI` candidate while retaining the `FULL` candidate. No claim is made that the retained profile was used with this synthetic catalogue or active rFm. |
| Positive `2009` at filter term 48 vs 49 | The synthetic candidate matches at 48 and not 49; the separate pool-specific complete `NO_AI` check excludes exact NO_AI even when the appended negative matcher term is beyond the limit. |
| No current rFm | The fixture separately reruns actual catalogue admission with `NULL` rFm. A nonempty matching wildcard pool keeps normal `NO_AI` exclusion; an unmatched filter triggers the existing empty-pool fallback, which includes all seven accepted synthetic cars, including both exact `NO_AI` candidates. |

`content.c:accept_vehicles` uses a local variable named `no_rfm` for its **wildcard-filter** branch even when an rFm object exists; `apps_field.c:pool_make` uses `!current_rfm()` for the separate empty-pool fallback. The fixture exercises both distinctions. `docs/specs/spec_shared.md` and `spec_safetycar.md` describe RF1 observations; they do not resolve original GTR2 `NotAI` semantics.

Prior original evidence in `knowledge/topics/gtr2-car-selection.md` pins the SafetyCar-related profile/gallery membership string and documents original player SafetyCar selection and a separate normal GT player run. The original `GenerateOpponents` failure was correlated with several profile differences, not isolated to token semantics; those records are not a complete original AI driver-list or ordinary roster observation. The retained profile was captured in a separate port input/pit run with zero opponents. Thus the missing discriminator is a controlled original GTR2 ordinary-race or menu opponent-list observation identifying the SafetyCar or its absence under a known actual rFm, VehiclesDir, and allowed filter, with an equivalent candidate list and nonempty ordinary controls. Obtain that evidence before mapping `NotAI` to `NO_AI` or changing exclusion. The existing matcher term cap and no-rFm fallback are independent known port limitations.

Independent review checked the revised separate NULL-rFm admission pass and fixture/evidence boundaries; the coordinator reran the focused host fixture successfully. This does not establish original `NotAI` semantics.

**Later change (Card99dj):** The no-rFm fallback now excludes exact NO_AI tokens; the seven-car fallback observation above is historical. See [fallback change](no_rfm_fallback_no_ai_20270101.md). The original NotAI question remains open.
