# AO5 start-gantry animation scan (2026-12-24, plan 20261224a §3.3)

## Code gap (confirmed)
`game/gmt.c` `gmt2_read_materials()` parses GMT2 stage texture/flags/mip/type/op/factor/alpha
but never reads animation fields (`frames/seq_count/rest_frame/seq/anim_type/anim_rate`) and
never propagates them to the material. Classic reader does.

## Real case (Imola `STLITE.GMT`, material `STLITA`)
- stage 0: `stlit.tga`, flags `0x20014`, type `7`, alpha `5`
- u32@+24 = 3 (matches 3 frames; non-animated `OBJ_STARTLIGHTS.DDS` in STLITE01 has 1)
- tail fields (u32 offsets): +116=1 +120=2 +124=3 +128=3 +132=4 +136=6 +140f=0.2 +144=1 +148=3 +152f=1.0 +168=1

## Corpus scan (4Imol.gtr, GMT2 materials)
1251 stage records with u32@+24 in (2..63) found (e.g. WALLGREEN01.DDS frames=9,
ARMCOGREEN.DDS frames=4, GREEN_LATA03.DDS frames=8). These records show 0/0xCCCC padding
after ~+136, unlike STLITE which carries meaningful data to +168 — indicating variable
record/animation-block layout not yet mapped.

## Decision
No code fix landed. Mapping frames count is clear (+24), but sequence/rest-frame/anim
type/rate layout is not proven across the corpus; a guessed identity-seq fallback could
mis-animate 1251 existing materials. Needs a proper GMT2 anim-block layout map before
implementation.
