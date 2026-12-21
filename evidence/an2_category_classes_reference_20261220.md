# AN2: Category/Classes reference investigation (2026-12-20)

## Finding
- `game/results.c` reads `Category` and derives `CarType` = last comma component; `CarClass` = DisplayClassOverride or CarType fallback. Same as `../Open-rFactor/game/results.c`.
- GTR2 `.car` files (sampled NGT Porsche 996 GT3 RS, Ferrari 360) contain `classes="FULL, 2003, NG_2003, ..."` and no `Category=` key.
- RF1 `.veh` contains both `Category="Kodi,2005 ZR"` and `Classes="SRGP 2005 ZR AType"` (different fields/semantics).
- Open-rFactor treats `Classes` as the vehicle class-membership list split at spaces/commas/tabs (apps.c:1187/2426/2472/8040: "VEH Classes", "VehicleClassSetting (the VEH's Classes)"). So GTR2 `classes=` maps to RF1 `Classes` (membership/filter list), not to RF1 `Category` (hierarchy giving CarType).

## Conclusion
No safe mapping from GTR2 `classes=` list to results `CarType/CarClass` without original GTR2 results-file evidence. Leaving empty (current behavior) is honest; guessing would risk wrong values. Blocked on original-format evidence.
