# Rev A

What changed in `1ST_READ.BIN` between the original Japan release (the one this
project decompiles) and Rev A.

| | IP.BIN | `1ST_READ.BIN` |
|---|---|---|
| Original | T35402M V1.003, 1999-11-24 | 970,016 bytes |
| Rev A | T35402M V2.000, 2000-01-06 | 970,400 bytes (+0x180) |

The "Tokyo Bus Guide - Bijin Bus Guide Tenjou Disc" is not a build of the game:
it is a separate Sofdec movie player (T35404M "BUSNAVI", 2000-11-22, `BUS_*.SFD`)
and shares no game objects.

## Method

```sh
gdworkbench track extract "<Track 3>.bin" -o revA
dcmatch build-db build/output_matching/src --sdk "TBG matching" -o tbg.json
dcmatch merge ../dcmatch/db.json tbg.json -o all.json
dcmatch scan revA/root/1ST_READ.BIN --db all.json -o revA.json
```

Unplaced objects were then diffed with `sh-elf-objdump`, resolving literal-pool
pointers to our symbols through each section's placement delta.

dcmatch verifies code only. An object's data sections are located through its
relocations, not hashed, so a "placed" C/D section can still differ (see
course_menu below).

## Summary

- SDK libraries are identical (5,054 objects placed in the original, 5,045 in
  Rev A; the 9 missing are ours).
- 59 of 69 game objects with code are identical modulo relocations.
- Code changed in 10 units: `0129cc_game`, `013ae8_route`, `014934_unused_load`,
  `018644_file_select`, `01b19c_system_menu`, `01fa78_hud`, `024280_bus_input`,
  `02786c_bus_draw`, `02b464_grading`, `02c884_stop`.

## Code changes

| Function | Rev A |
|---|---|
| `RouteSpawnLoadTask`, `UnusedLoadSpawnTask` | Also zero `var_viewParams_8c18ad28` and `var_routeModelIndexes_8c18adb0` |
| `SystemMenuWriteToVmu` | Run report / unlock update only when `var_gameMode == 0` |
| `drawMirror` | Extra branch for `var_timeOfDay == 2`: `njCnkSetSimpleLightIntensity` / `njCnkSetSimpleLightColor` before drawing |
| `HudSpawnTask` | Also initializes `var_hudMark_8c2264a8+0x8` |
| `BusInputUpdate` | +0x1c bytes; drops a `njMultiMatrix` call, reads `var_cameraHeightDelta_8c227de8` |
| `gradeLaneUse` | Substantially reworked (+0x40 bytes, different `var_busState` fields and thresholds) |
| `GameInit` | No longer touches `var_8c226434` / `var_8c226438` |
| `BusDrawPlaceEntity`, `StopUpdateArrival`, `gradeIntersection`, `enterDriveEnd`, `segmentReloadTask` | Smaller logic changes, not yet characterized |

`GameStartSelectedCourse` and `StopSetup` differ only in register allocation and
scheduling as far as the diff shows; not verified line by line.

## Data changes

`016d2c_course_menu` code is unchanged, but its C section gains two trial-version
lines after 「さぁ、コースを選んでくれ」:

- 「この体験版では３つのコースの中の一部分を<E>走ることができるぞ」
- 「ここで運転のこつをつかんだら<E>ぜひ製品版に挑戦してみてくれ」

Other changed data: `0129cc_game` C (+3 bytes), `01b19c_system_menu` C (+1),
an extra 0x24 bytes of D between `016d2c_course_menu` and `0193c8_vm_select`, and
same-size D content changes in `01fa78_hud`, `024280_bus_input` and
`02b464_grading`. BSS sizes are unchanged.

## Layout

From a dcmatch scan of Rev A with the matching objects (2026-11-27): every SDK
object sits at the same place relative to its section, and every game object
not listed under Code changes is placed. The changed units' starts come from
their unchanged first bytes, and for `014934_unused_load` and `02c884_stop`
from the delinker (the only legal place, and a REQUIRED one).

Sections (end exclusive; IP, DSGLH and DSGLE are unchanged):

| Section | Original | Rev A |
|---|---|---|
| P | 8C010080-8C03327A | 8C010080-8C033366 |
| C | 8C03327C-8C03BD74 | 8C033368-8C03BEDC |
| D | 8C03BD80-8C04F6AC | 8C03BEE0-8C04F830 |
| PSG | 8C04F6C0-8C0E7F98 | 8C04F840-8C0E8118 |
| CSG | 8C0E7F98-8C0EF8D0 | 8C0E8118-8C0EFA50 |
| DSG, DSG32 | 8C0EF8E0-8C0FCD20 | 8C0EFA60-8C0FCEA0 |
| B | 8C0FCD20-8C235C88 | 8C0FCEA0-8C235E08 |
| B32 | 8C235CA0-8C2F90A0 | 8C235E20-8C2F9220 |
| BSG, BSG32 | 8C2F90A0-8C353160 | 8C2F9220-8C3532E0 |

Changed units in P (Rev A start; every unit up to the next changed one moves
with it):

| Unit | Original | Rev A | Size |
|---|---|---|---|
| `0129cc_game` | 8C0129CC | 8C0129CC | -8 |
| `013ae8_route` | 8C013AE8 | 8C013AE0 | +0x14 |
| `014934_unused_load` | 8C014934 | 8C014940 | +0x14 |
| `018644_file_select` | 8C018644 | 8C018664 | +4 |
| `01b19c_system_menu` | 8C01B19C | 8C01B1C0 | +0xC |
| `01fa78_hud` | 8C01FA78 | 8C01FAA8 | +8 |
| `024280_bus_input` | 8C024280 | 8C0242B8 | +0x1C |
| `02786c_bus_draw` | 8C02786C | 8C0278C0 | +0x40 |
| `02b464_grading` | 8C02B464 | 8C02B4F8 | +0x40 |
| `02c884_stop` | 8C02C884 | 8C02C958 | +0x18 |

Game code ends at 8C02FC3C (original 8C02FB50). C grows by 0x7C in
`016d2c_course_menu` and the changed units, and D by 0x24.

`tbg_reva_ram.bin` (the Ghidra dump) matches `1ST_READ.BIN` loaded at
8C010000, apart from data written at run time.

## Pending

- **Rev A unit tests.** For now the Rev A `#if` blocks are checked only by the
  Rev A matching build: the unit tests run the original's asm. Open question:
  archive Rev A asm for the changed functions and test both, or leave it to the
  matching build.
