# NAOMI

The NAOMI arcade release: `epr-23468a.ic22`, ROM bytes 0x0-0xF9B00 (the main
program; the test-mode program after it is ignored). It derives from Rev A
(V2.000) and is built with Katana R10.1 (the DC game used Sega Library
1.55J).

| | |
|---|---|
| Load | 8C020000 (entry 8C021000); 8C020000-8C021000 is the cart header |
| SDK | Katana R10.1: SHC 5.1 Release11, `strt1.obj`, libraries |
| Game code | 8C02117C-8C04AB7C, then the SHC runtime from `__divls` |
| Units | 77 game objects: 71 shared with the DC build (the 35 whole matches, `line_nodes`, `nj_buffers`, and the ones ported with NAOMI flags; `io` holds NAOMI's cabinet I/O), 6 NAOMI-only (3 built from `naomi/src`) |

## Building

`./build.py matching --version naomi` matches the ROM (SHA-1
`556049ceba78d793e463bfc77f5102244e701522`, output in
`build/output_matching_naomi`). It needs `DC_SDK_R10_1` (see
`docs/setup.md`; `DC_SDK_100J` too wherever `cart`'s C is compiled, today
the test build); there is no regular build.

- The shared units build from `src/` (or `asm/decompiled/`) with R10.1's
  SHC and `VERSION_NAOMI` (Rev A's flag defaults). SHC Release11 compiles
  every C unit to the same object as 1.55J's Release08.
- A unit can name the SDK whose SHC compiles its C (`build.py`'s
  `UNIT_SDKS`), wherever it is compiled (matching and test builds). Only
  `cart` does: the SDK's `nlasec` was built with an older SHC than the rest,
  and 1.00J's SHC 5.0 Release28 matches it best. SHC 5.0 is C89 (no `//`
  comments), so `cart` includes `sg_xpt.h` for its types, not `shinobi.h`.
- A C file using `#pragma inline_asm` compiles through `-code=asmcode` and
  asmsh (SHC accepts the pragma only there), as Sega's SDK builds did
  (Shinobi's `MK.BAT`).
- The other game units, and every part of the libraries no R10.1 object
  accounts for, are asm in `naomi/asm/<NAOMI address>[_<DC unit>].src`.
  These are build inputs, edited like `asm/decompiled/`. Once a unit builds
  from C, its `.src` moves to `naomi/asm/matched/` (as `asm/matched/` for the
  DC units): the matching build no longer assembles it, the tests do (see
  Testing).
- NAOMI-only C lives in `naomi/src/<name>.c`, with the headers of the
  NAOMI-only units. A `naomi/<name>` unit builds from its `naomi/asm` file
  while that exists and from its C once it moves to `naomi/asm/matched/`,
  as a DC unit does with `asm/decompiled/`. Its C is `naomi/src/<name>.c`,
  or, without one, the source of the DC unit its name ends in
  (`naomi/023468_io` compiles `src/core/012324_io.c`). The test build
  compiles every `src` and `naomi/src` file and assembles the `naomi/asm` of
  the units whose C is still in progress.
  `naomi/src` and its `lib/nl`, `lib/sdk` are on every build's include path.
- Library code sits under `lib/` in each of `naomi/asm`, `naomi/asm/matched`,
  `naomi/src` and `naomi/tests`: `lib/nl/` the NAOMI Library (libam's
  `0475c4`, libjamma's `coin`, `jvs`, `04b1e4`, `04b554`, nlasec's `cart`,
  and `04b1ac`), `lib/sdk/` the Katana SDK's (Shinobi, Ninja, Kamui, sg_sd,
  CRI, the C runtime). The unit's name carries the path:
  `naomi/lib/nl/049b60_coin` is `naomi/src/lib/nl/049b60_coin.c`.
- `build.py`'s `NAOMI_UNITS` is the game objects' link order (`naomi/<name>`
  for `naomi/asm`); `build/lnk_naomi.sub` is the rest: `strt1.obj` first,
  then the game, then 619 R10.1 library members named one by one
  (`input lib(member)`) interleaved with the 96 library-side units
  (`input @naomi/<name>@`), in NAOMI's order. No `library` line: nothing is
  pulled in implicitly. A library-side unit builds like a game one: from its
  `naomi/asm` file while that exists, from `naomi/src/<name>.c` after.
- elf2bin runs with `-e 8C119B00`: the ROM's main program ends 0x100 bytes
  past the linked data (DSG32 ends at 8C119A00, which is also `__B_BGN`), and
  elf2bin fills them with zeros.

`naomi/asm` and the template are build inputs, edited by hand from here on.
They were bootstrapped once from the ROM by a script since deleted (commit
59a6c41e): it placed the shared units and the R10.1 objects the scan found,
gave the bytes between them to NAOMI units, disassembled each and checked it
assembled back to the ROM's bytes.

## Testing

`./scripts/run_tests.py --version naomi` builds the test objects
(`./build.py test --version naomi`, into `build/output_test_naomi`) and runs
`naomi/tests.php`. Each group runs against two objects: the C, compiled with
`VERSION_NAOMI` and `UNIT_TESTING`, and the unit's `naomi/asm/matched/`
archive, assembled with `UNIT_TESTING`. NAOMI-only tests live in
`naomi/tests/<unit>/` (the DC unit's name for a shared unit); the suite also runs the shared units' DC tests from
`tests/` where NAOMI does not change what they check (`CinematicStartTour`'s
does, so it is left out, as are `PracticeMenuReturn`'s, `ProfileFileEnter`'s, `AlbumEnter`'s, `CourseMenuReturn`'s,
`CourseMenuRequestCommonResources`', `bus_init`'s, two of `render`'s, two of `traffic`'s, `drive_cue`'s, `BusCameraUpdate`'s, two of `asset_queues`', three of `vm_select`'s, three of `file_select`'s, three of `scene_objects`', `installResults`', three of `io`'s, `updateGearSelector`'s, `BusInputUpdate`'s, `updateTask`'s, `HudInstall`'s, `stopSceneTask`'s, `skipStopTask`'s, `PassengerStopSceneInit`'s, `demoLoadTask`'s, `AttractStart`'s, seven of `route`'s, two of `stop`'s, all of `game`'s and all but five of `grading`'s, which have
NAOMI counterparts but `pauseUpdate`'s, `attractDemoTask`'s and `onFadeRunFailed`'s, whose functions NAOMI drops; `requestCourseAssets`' has none: its `IoGetOperatorSettings_8c0249be` returns a
struct through `@(0,R15)`, which sh4objtest cannot mock). Paths in `naomi/tests.php` are relative to it.

An archive must carry the C's names, so a test finds the same symbols in both
objects: when a unit moves to `naomi/asm/matched/`, give its `.src` the names
the C uses (its own symbols and the ones it imports, `alias+H'n` where the C
reaches into a struct), gate the exports of the C's `STATIC` symbols under
`.AIFDEF UNIT_TESTING`, and define the data the C defines. The archives here
were renamed by pairing each symbol and relocation with the C object's at the
same section offset. A pointer into the unit's own data has no relocation to
pair, so it keeps whatever label the address had: `replay_menu`'s end of
`var_demoBuffer` had become `var_demoCursor`, the next variable.

## Layout

Sections (end exclusive), from the build's map; `strt1`'s tables in C and CSG
agree:

| Section | NAOMI |
|---|---|
| IP | 8C020000-8C0210DC (header, startup) |
| DSGLH, DSGLE | 8C0210DC-8C02117C |
| P | 8C02117C-8C04EC1E |
| C | 8C04EC20-8C058400 |
| D | 8C058400-8C0705C0 |
| PSG | 8C0705C0-8C10B4C8 |
| CSG | 8C10B4C8-8C112CC0 |
| DSG, DSG32 | 8C112CC0-8C119A00 |
| B | 8C119A00-8C26211C |
| B32 | 8C262120-8C325520 |
| BSG, BSG32 | 8C325520-8C380240 |

Before the game: `020000_header` (the cart header, raw data) and
`021000_startup` (an `aip`-like init that calls `__INIT` through
`strt1`'s DSGLH entry), both in IP; `strt1`'s DSGLH, then shinobi's
`ov_main_` handle and `GDFS_`'s (`_gdg_fs_libhdl`, in `0756d8_gdfs`:
1.42J's bytes, GUID `0ae519ac`; R10.1's differs). `__INIT` itself is the first PSG object, `0705c0`, NAOMI's own
startup (R10.1's `strt2` is not linked).

Game units in link order. The order is the DC one with
`system_menu`..`album` after `replay_menu`, `line_nodes` and `nj_buffers`
before the four NAOMI-only units at the end, and no `unused_load` or
`grading` of their own. Sections in brackets are the ones besides P a NAOMI
unit got; where several NAOMI units sit between two shared ones, their C, D
and B were split where each one's code first points, so those cuts are
estimates.

| NAOMI P | Unit | Source | DC (Rev A) unit |
|---|---|---|---|
| 8C020000-8C021000 | `020000_header` | naomi/asm | - |
| 8C021000-8C0210DC | `021000_startup` | naomi/asm | - |
| 8C02117C-8C0211B8 | `010080_main` | src (C) | same |
| 8C0211B8-8C021F0C | `0100bc_sound` | src (C, NAOMI flags) | same |
| 8C021F0C-8C022064 | `010e90_vibration` | src (C) | same |
| 8C022064-8C02219C | `010fe8_heap` | src (C) | same |
| 8C02219C-8C023468 | `011120_asset_queues` | src (C, NAOMI flags) | same |
| 8C023468-8C024EEC | `023468_io` | naomi/asm (C D B), C in progress (`src/core/012324_io.c`; the cabinet's from 8C023BE8, `NAOMI_CHANGE_CABINET_IO`) | `012324_io` |
| 8C024EEC-8C025BB4 | `0129cc_game` | src (C, NAOMI flags) | same |
| 8C025BB4-8C026EF8 | `013ae8_route` | src (C, NAOMI flags) | same |
| 8C026EF8-8C026FE4 | `0149b0_sbinit` | src (C, NAOMI flags) | same |
| - | `1ba1c8_globals` | src (C, NAOMI flags) | same |
| 8C026FE4-8C0270D4 | `014a9c_tasks` | src (C) | same |
| 8C0270D4-8C02749C | `014b8c_backup` | src (C) | same |
| 8C02749C-8C0275AC | `014f54_sprite` | src (C, NAOMI flags) | same |
| 8C0275AC-8C0276D8 | `0275ac_quad_sprite` | naomi/src (C) | - |
| 8C0276D8-8C027FF0 | `015034_text` | src (C) | same |
| 8C027FF0-8C028CE4 | `01594c_attract` | src (C, NAOMI flags) | same |
| 8C028CE4-8C02C87C | `028ce4_title` | naomi/src (C) | `015ab8_title` |
| 8C02C87C-8C02C8B4 | `016108_resgrp_free` | src (C, NAOMI flags) | same |
| 8C02C8B4-8C02D3D0 | `01614c_replay_menu` | src (C, NAOMI flags) | same |
| 8C02D3D0-8C02DD88 | `01b19c_system_menu` | src (C) | same |
| 8C02DD88-8C02EBC0 | `01bb48_vm_game` | src (C) | same |
| 8C02EBC0-8C02F4C8 | `01c980_profile_file` | src (C, NAOMI flags) | same |
| 8C02F4C8-8C02FA28 | `01d290_album` | src (C, NAOMI flags) | same |
| 8C02FA28-8C02FAFC | `016c58_prompt` | src (C) | same |
| 8C02FAFC-8C031410 | `016d2c_course_menu` | src (C, NAOMI flags) | same |
| 8C031410-8C031DB0 | `018644_file_select` | src (C, NAOMI flags) | same |
| 8C031DB0-8C032768 | `0193c8_vm_select` | src (C, NAOMI flags) | same |
| 8C032768-8C032A18 | `019e98_main_menu` | src (C) | same |
| 8C032A18-8C033A6C | `01a148_option` | src (C) | same |
| 8C033A6C-8C0345C4 | `01d7fc_results` | src (C, NAOMI flags) | same |
| 8C0345C4-8C0356FC | `01e27c_practice_menu` | src (C, NAOMI flags) | same |
| 8C0356FC-8C035DAC | `01f3c0_ending` | src (C, NAOMI flags) | same |
| 8C035DAC-8C036DC0 | `01fa78_hud` | src (C, NAOMI flags) | same |
| 8C036DC0-8C03712C | `020214_drive_cue` | src (C, NAOMI flags) | same |
| 8C03712C-8C037288 | `020594_vehicle_model` | src (C) | same |
| 8C037288-8C03736C | `0206f0_intersect` | src (C) | same |
| 8C03736C-8C0373B4 | `0207d4_vec_xz` | src (C) | same |
| 8C0373B4-8C0374AC | `02081c_geom` | src (C) | same |
| 8C0374AC-8C037704 | `020914_ground_query` | src (C) | same |
| 8C037704-8C0382B4 | `020b6c_ground_probe` | src (C) | same |
| 8C0382B4-8C038734 | `02171c_tile_stream` | src (C) | same |
| 8C038734-8C038F34 | `021b9c_tile_draw` | src (C) | same |
| 8C038F34-8C039030 | `02239c_render_queue` | src (C, NAOMI flags) | same |
| 8C039030-8C0397B8 | `022464_render` | src (C, NAOMI flags) | same |
| 8C0397B8-8C039F4C | `022bdc_bus` | src (C, NAOMI flags) | same |
| 8C039F4C-8C03A5B0 | `023310_bus_init` | src (C, NAOMI flags) | same |
| 8C03A5B0-8C03ADA4 | `023938_bus_drive` | src (C) | same |
| 8C03ADA4-8C03AEF8 | `02412c_bus_line` | src (C) | same |
| 8C03AEF8-8C03C0A4 | `024280_bus_input` | src (C, NAOMI flags) | same |
| 8C03C0A4-8C03CDD4 | `024b4c_bus_camera` | src (C, NAOMI flags) | same |
| 8C03CDD4-8C03D0FC | `025870_cinematic` | src (C, NAOMI flags) | same |
| 8C03D0FC-8C03DC74 | `025b98_traffic_drive` | src (C) | same |
| 8C03DC74-8C03EE18 | `026710_traffic` | src (C, NAOMI flags) | same |
| 8C03EE18-8C03F798 | `02786c_bus_draw` | src (C) | same |
| 8C03F798-8C03F844 | `0281ac_signal_draw` | src (C) | same |
| 8C03F844-8C03FF98 | `028258_signal` | src (C) | same |
| 8C03FF98-8C040E54 | `0289ac_pedestrians` | src (C) | same |
| 8C040E54-8C0410B8 | `029868_route_arrows` | src (C) | same |
| 8C0410B8-8C041FF4 | `029acc_scene_objects` | src (C, NAOMI flags) | same |
| 8C041FF4-8C042648 | `02a9fc_message_box` | src (C, NAOMI flags) | same |
| 8C042648-8C0429C0 | `02af78_event` | src (C) | same |
| 8C0429C0-8C044174 | `02b2f0_grading` | src (C, NAOMI flags) | same |
| 8C044174-8C044A00 | `02c884_stop` | src (C, NAOMI flags) | same |
| 8C044A00-8C044B30 | `02d06c_stop_draw` | src (C) | same |
| 8C044B30-8C04589C | `02d19c_passenger` | src (C, NAOMI flags) | same |
| 8C04589C-8C045C3C | `02df3c_traffic_lookahead` | src (C) | same |
| 8C045C3C-8C045D60 | `02e2dc_bus_collision` | src (C) | same |
| 8C045D60-8C045E7C | `02e400_collision` | src (C) | same |
| 8C045E7C-8C046A28 | `02e51c_attr_query` | src (C) | same |
| 8C046A28-8C046C7E | `02f0c8_traffic_path_scan` | src (C) | same |
| 8C046C80-8C0474B0 | `02f320_replay_codec` | src (C) | same |
| - | `04ce10_line_nodes` | asm/decompiled | same |
| - | `235ca0_nj_buffers` | src (C) | same |
| 8C0474B0-8C0475C4 | `0474b0_cart` | naomi/asm (B), C in progress | - |
| 8C0475C4-8C049B60 | `0475c4` | naomi/asm (C D B), C in progress | - |
| 8C049B60-8C049D8C | `049b60_coin` | naomi/src (C) | - |
| 8C049D8C-8C04AB7C | `049d8c_jvs` | naomi/src (C) | - |

Cuts the code settled, against the draft map: the bootstrap named the three
units after `io` (then `input`) one off. `023be8_cabinet` is NAOMI's own (the arcade I/O:
switches, axes, lamps, the vibration player, the motor board), in `io`'s
object (Taken 100: one file's C and D, in SHC's order), `024eec_game` is DC `game` (its
`GameInit`..`GameExit` by name) and `025bb4_route` DC `route` (`s_reline_bus.dat`,
the course tables), with `unused_load`'s one function in it (a tail call
crosses 8C026E2C); their D and B were recut at `init_8c058ae4` and
`var_currentCourseConfig` (C was right). Also the stretch after `hud` belongs to
`hud` (a `bsr` from it to 8C036AEE), the one after `bus_input` to
`bus_input` (its literal pool is past 8C03B818), and `drive_msg` and
`grading` are one unit (`bra` across 8C042B40). B: `sbinit`'s buffers start
at 8C1A763C, so `route`'s B ends there, and everything after them
up to `globals`' own (DC `globals`' B, and `route`'s one item) is
`globals`'. D: `init_bupGameName` (DC `route`'s last D item) had gone to `globals`;
it ends `route`'s D. C: the bootstrap gave `cinematic`'s strings
(8C0565B0-8C056718) to `hud`, whose own C is the 8 bytes before them, and
`ending`'s (8C054FE4-8C056578) to `practice_menu`, and `profile_file`'s
(8C052E28-8C052F5C) and `album`'s (8C052F5C-8C052F84) to `course_menu`;
B: `hud`'s starts at 8C242D9C, the 8 bytes the bootstrap gave `ending` (DC
`hud`'s `var_8c226434`/`var_8c226438`). D: `asset_queues`' four button-remap tables
(8C0584F8-8C0585B8) had gone to `io`.

The scan only places objects with code, so data-only library members are
invisible to it: `_rnext` (D) and `_errno` (B) had been folded into `049d8c_jvs`
until check_naming flagged their names (they now follow `04b554`: `_rnext`
comes after `04b1e4`'s D), and `04c9ec` (NAOMI's `_i_atans`, 4
bytes shorter than R10.1's) had its C constants in `0475c4` until the LIS
data-ownership check found them; `0475c4`'s last D item (`init_8c06fbac`, a
0x60c-byte SH4 routine `04b1ac` copies to 0xadfff000 and runs) is `04b1ac`'s,
its only referrer (nothing between them has D). Others may still hide in the game
units' data under generated names.

Library side: 619 R10.1 members (ninja 359, sg_sd 119, sh4nlfzn 73, shinobi
46, cri_adxs 17, sofdecfx 3, sg_mw 2) and 96 library-side units for what
they do not account for. At the bootstrap, 102 `naomi/asm` units: 44 in
PSG (0x21538 bytes, the largest `0b8ea0`, `0f0320`, `09cc00`, `0f6004`, `076fe4`), 7 in the runtime's P
(0xD9C), 15 in CSG, 15 in DSG, 1 in DSG32, 16 in BSG, 2 in BSG32, 1 each in
C and DSGLH. The units with labels named from an SDK member (its bytes,
or for data and bss the matched object that owns them) carry `@library`
(Taken 90 to 95, 102, 103): 44 of the 102. Of the other 58, 22 hold a placed member
with nothing new to name (statics, or names already there), 5 match only
ambiguously (`04af84`, `072c18`, `09647c`, `0c264c`, `0a6e14`), and 31
match no member: `04b1ac`, `04bca4`, `0583f8`, `076b5c`, `09f230`,
`09f434`, `09f600`, `09f7d4`, `0ab094`, `0c0bc4`, `0c1fbc`, `0c2f6c`,
`0c525c`, `0ede50`, `0f9d20`, `0fa268`, `0fb420`, `10bdc4`,
`10d058`, `10d180`, `112cb0`, `1133e0`, `113750`, `1195a8`, `1195b4`,
`1195c0`, `119970`, `329688`, `332310`, `34f164`, `37dfcc` (`37dfcc` only
within 2 bytes of 1.55J `sg_sd`). Since linked from R10.1 (Taken 164,
165): `04af84`, `072c18`, `09647c`, `1133e0`, `1195b4`, `329688`. Of
the rest, the largest are library from SDK revisions we lack, not ports: `0ab094` is Ninja's
`njLoadTextureLN_` (its exported name, Ninja texture imports only, its two
static loaders reached only from Ninja's `@library` table in `113568`; it
mismatches every DC and R10.1 member, 0x1670-0x1744 bytes), `0fa268` is
`sg_sd`'s stream server (`sdPstmOnMemServer`, `sdPstmGetFlg`, in R10.1's
`sg_sd.lib` under other bytes) and `076b5c` the NAOMI system init (`sy*Init`,
`nlaGetBootFlag`, called only from `@library` units).

Sega's hand-written asm stays asm: `09ff98_syCache` (Shinobi's `syCache_`,
PSG/CSG/BSG) is the leak's `SG_CACHE/roundnear/syCache_.src` (Ver 1.52)
byte for byte, labelled with its names. The leak's `KAEDE/MPSMP_.SRC`
(`_mp_Semaphore*`) is R10.1's `mpsmp_`, linked.

## NAOMI-only units

Built from `naomi/src`:

- `0275ac_quad_sprite` (`QuadSprite`): draws an entry of a quad-texture sprite
  sheet (`NAOMI_CHANGE_QUAD_SPRITE_SHEETS`) with `njDrawQuadTexture`, at its
  own size and with one of its UV sets: `QuadSpriteDraw` at a point (`route`'s
  loading screen, `title`), `QuadSpriteDrawPadded` from a `QuadSpritePadded`,
  grown on every side by its padding (`title`, with -10).
- `049b60_coin` (library, libjamma's `nlacred.c`): the coin chutes and
  counters. `nlaVblankFunction` reads
  the chutes by `jvs`' board count (`nlaJAMMANodes`): none through
  `04b554`'s `nlaJAMMAOldRead`, one or two boards through `jvs`' synchronous polls
  (with two, board 2's then board 1's, whose slot 0 and service bit become
  chute 1 and bit 5), more through `nlaJAMMAReadNoWait` of `nlaJAMMAPrimaryNode`; and unless
  `nlaTestMode` is set adds `0475c4`'s count of them to
  `nlaSystemBackupUpdateFlag` and steps the four counter pulses (12 frames on
  a request: 6 on in `nlaOutput6149PortD`, 6 off, then the request is cleared).
  `nlaUpdateSystemBackup` hands new coins to `0475c4`'s `nlaUpdateCreditData` with interrupts
  masked, and every 16 frames calls its `nlaUpdateTotalTime` (which reads the clock
  at 0xa0710000); either waits while `nlaGetROMDMAStatus` returns nonzero.
  `nlaJAMMACreditInit` clears the state (`io` calls it). What the counts, the
  save and `nlaTestMode` are is inferred.
- `049d8c_jvs` (library, libjamma's `nlajamma.c`): the JVS I/O boards, through `0475c4`'s link
  functions (port, node, length, data). `nlaJAMMAInit` clears the state, addresses
  the boards (reset, then broadcast 0xf1 until the sense line reads 0x8e, up
  to 31; three passes while they succeed), sets `nlaJAMMANodes`,
  identifies each board (ID, revisions, features, up to 10 tries) and builds
  its poll from the features (`nlaJAMMAAutoCommand`: switches 0x20, coins
  0x21, analogs 0x22, rotaries 0x23, keycode 0x24, screen 0x25, hoppers
  0x2e), then polls board 1 twice; with no boards it starts `04b554`'s reader
  instead. `nlaJAMMAReadNoWait` (reads the last reply, sends the next),
  `nlaJAMMARead` (sends and waits) and their two-board `Double` forms send each board's queued
  commands (`nlaJAMMAAddCommand`) with its poll, check the reply (bad ones
  are counted by status and report), let `04b1e4`'s handlers (`nlajfunc.c`'s
  `nlaJAMMAAckFunctionTable`, by command) walk its reports, and read the coin slots (count changes into
  `coins`; a count over 0x1000 queues a decrement 0x30 of the whole count)
  and the first 4 players' service switches (bits 4-7). `io` calls
  `nlaJAMMAInit` and `nlaJAMMASetPrimaryNode`, and reads the boards' state.
  The types' names are the JVS protocol's; the frame header's fields
  (`JvsFrame`) are inferred.
- `04b1e4` (library, libjamma's `nlajfunc.c`, written from Sega's source):
  `jvs`' reply handlers, by command in `nlaJAMMAAckFunctionTable`. Each steps
  a `JvsCursor` past its command (and the command's data) and its report
  (and the report's data, none after a parameter error, 2) and returns the
  report.
- `0c3510_syMmu` (library, Shinobi's `syMmu_.c`, written from Sega's
  source; `#pragma section SG` puts it in PSG/CSG): the MMU's TLB.
  `syMmuInit` turns the MMU on (`urb` is unused: URB 1), `syMmuAddEntry` takes
  the first invalid entry from URB up (0xff when none) and maps a page,
  `syMmuDeleteEntry` invalidates one and `syMmuCacheCtrl` sets one's C and WT
  bits. Every page gets 0x30 (Sega's "PR", also SZ0), so a 1K page maps 4K
  and a 64K one 1M.
- `0a160c_sh4tmr` (library, Shinobi's `SH4TMR_.C`, written from Sega's
  source; PSG/CSG/BSG, carved together from three gap units): the TMU.
  TMU0 runs free at P/64 (`syTmrInit`; a count is 1.28 us), TMU1 counts down
  once (`syTmrInt1Set*`) and TMU2 is the general timer (`syTmrGen*`). With a
  callback the TMU1/TMU2 underflow interrupt calls it through a static
  handler, without one the call waits out the count.
- `0a088c_syChain` (library, Shinobi's `syChain_.c`, written from Sega's
  source; PSG/CSG/BSG): chains of handlers per interrupt event (event >> 4
  indexes `sygChainKeyTbl`, entries from the 255-handler
  `sygChainIsrPool`, a smaller priority first). An event's first handler
  hooks it: VBLANK and HBLANK through Kamui's sync callbacks, Holly's IML4
  events through `syChainClx1Handler` on IRL4 (enabling their mask bit),
  any other through its own vector; its last handler unhooks it (to
  `syIntBrkRteRte` for a vector).
- `0a0f48_sySq` (library, Shinobi's `sySq_.c`, written from Sega's source;
  PSG/CSG/BSG): the store queues through the MMU. With the MMU on,
  `sySqInit` maps work RAM to 0xe0000000 and the TA FIFO (polygon, then
  YUV) to 0xe1000000 in 1M pages (`syMmuAddEntry`), `sySqFinish` deletes
  them; `sySqStart` and `sySqEnd` turn an address into its store queue one
  and back (work RAM back in P1).
- `0c45e4_mpapi` (library, Shinobi's `MPAPI_.C`, written from Sega's
  source; PSG/CSG/DSG/BSG): the Maple driver's API over its context
  `_mp`. `mpdrv_init`/`mpdrv_init_ex` set the send and receive buffers
  up (32-byte aligned, in P2) and start Maple; `mpdrv_frame_send` queues
  each device's next command and starts the frame's DMA,
  `mpdrv_frame_recv_*` read it back under the semaphore (`MPSMP_`); the
  rest sets and gets the driver's modes. NAOMI's sends device A0 no
  automatic commands.
- `0756d8_gdfs` (library, Shinobi's `GDFS_.C`, written from Sega's
  source; PSG/CSG/DSG/DSGLH/BSG): the GD file system's `gdFs*G` behind
  `gdg_fs_lif_tbl`, and `gdg_fs_libhdl`. NAOMI's "rmFs Ver 1.07" build: no
  TOC or CD-DA functions, and `gdFsReqDrvStatG` completes the system handle
  without asking the drive.
- `076b5c_gdfsif` (library, Shinobi's `GDFSIF_.C`, written from Sega's
  source; PSG/CSG/DSG): each `gdFs*` call goes through `gdl_fs_lif`, the
  interface table `gdFsInitOvl` points at `GDFS_`'s `gdg_fs_lif_tbl`
  (returning 0, or `GDD_ERR_INIT`, before it). NAOMI's has no TOC or CD-DA
  calls; its CSG is 1.42J's unused `gdl_fs_lid`.
- `0a76b0_kdapi` (library, Shinobi's `Kdapi_.c`, written from Sega's
  source; PSG/CSG/DSG/BSG): KAEDE, the Maple interface over `MPAPI_`.
  Its `syChain` handlers send a frame on VBLANK (`kdSendFrame`) and read
  it back on the Maple DMA end (`kdRecvFrame`: `_mp`'s devices copied to
  `kdgDevice`, completed commands' callbacks run). `kdSet*` queue a
  command, receiving first if a DMA end came while the semaphore was
  taken; `kdDevGet*Info` decode a device's function definition blocks. In
  gun mode a released light-gun trigger switches its port to
  SDCKB-exclusive mode and can flash the border.
- `073a38_syMalloc` (library, Shinobi's `syMalloc_.c`, written from
  Sega's source; PSG/CSG/BSG): K&R's malloc over one heap, every block
  32-byte aligned and the whole heap put on the free list by
  `syMallocInit`. `malloc`, `free`, `calloc`, `realloc` and their `sy*`
  forms call through `sygMallocIFPtr` (`syMallocChangeIF`; NULL restores
  `sygMallocIF`, the default first-fit allocator), each under IMASK 15.
- `0a0d50_syIntCtrl` (library, Shinobi's `syIntCtrl_.c`, written from
  Sega's source, inline asm included; PSG/CSG): `syIntInit` copies
  `syIntIsr_`'s handlers to VBR+0x000/0x100/0x400/0x600 (the master ISR
  switching to its own stack in `SYD_INT_MODE_INTSTACK`), purges them from
  the operand cache and points every user vector at `syIntBrkRteRte`;
  `syIntEnableInt` sets IMASK and clears SR.BL.
- `076d4c_syhw` (library, Shinobi's `Syhw_.c` as NAOMI's "syHwKn" build
  has it, written from Sega's source; PSG/CSG/DSG): `syHwInit` clears the
  INTC priorities, writes Holly's DMA, interrupt-mask and G2 registers
  from `sygHwRegs`, then starts `syInt`, `sySq`, the caches (from P2),
  the "knG1Smph" lock and the timer; `syHwInit2` starts `syChain` and G2
  and sets G2-DMA's area protection to the 32 MB of main memory.
  `syHwFinish`, under IMASK 15, finishes the lock and `sySq`, writes back
  the operand cache and turns both caches off, from P2.
- `076e8c_syBt` (library, NAOMI's "syBtKn" rewrite of Shinobi's
  `SG_SYBT_`, written from the ROM; PSG/CSG): `syBtExit` runs
  `FUN_8c04b1ac`'s copied routine, then jumps to test mode.
- `076ea4_syCbl` (library, NAOMI's "syCblkn" rewrite of Shinobi's
  `sg_syCbl`, written from the ROM; PSG/CSG/DSG): `syCblCheckCable`
  answers VGA or RGB from the system settings' display mode,
  `syCblCheckBroadcast` always NTSC; `syCblCheck` is `sg_syBrd.c`'s.
- `0a6344_pdvib` (library, Shinobi's `PDVIB_`, from Sega's leaked
  source; PSG/CSG/BSG): the vibration pack's `pdVib*`, NAOMI's Ver 1.02,
  the leak's 2.01 without its frequency floor.
- `073374_pdmain` (library, Shinobi's `PDMAIN_`, from Sega's leaked
  source as is; PSG/CSG/BSG): the controller library's `pd*` (Ver 1.50),
  its server and gun functions.
- `0c2f6c_sd_sys_set_err_callback`, `0f9f74_sd_drv_midi_set_speed`,
  `0fa0b8_sd_drv_pstm_set_pitch`, `09f230_sd_memblk_get_stat` (library,
  sg_sd 2.02.01's members of those names, written from the ROM; PSG, the
  two `sd_drv_*` a BSG host command each): `sdSysSetErrCallback` stores the
  callback unchecked; `sdDrvMidiSetSpeed` and `sdDrvPstmSetPitch` (pitch
  within +-6399, slot -1 for all) send the value biased by 0x8000 as a host
  command; `sdMemBlkGetStat` reads a block's stat, running the server first
  when entered with interrupts masked. `sg_sd_private.h` holds the sound
  library's private types (`sdgWrkPtr`'s work, host commands) as laid out
  from the ROM, under our names.
- `0f9d20_sd_memblk_end_transfer_handller` (library, sg_sd 2.02.01's
  member, written from the ROM; PSG): at a memory block's transfer end,
  marks it finished, runs its callback and starts the next queued block by
  CPU or DMA.
- `09f7d4_sd_snd_mem_get_bank_stat` (library, sg_sd 2.02.01's member,
  written from the ROM; PSG): a bank's place (pointer, size) from the
  work's bank table, by data type and number.
- `10a94c_sd_pstm_get_drct_lev`, `10a9e0_sd_pstm_get_err`,
  `10aaa4_sd_pstm_get_fx_lev`, `10ab4c_sd_pstm_get_pan`,
  `10abf4_sd_pstm_get_pitch`, `10aca0_sd_pstm_get_total_smp_frame`,
  `10ad48_sd_pstm_get_vol` (library, sg_sd 2.02.01's members, written
  from the ROM; PSG): a PCM stream slot's state, read from sound memory.
- `0fa268_sd_pstm_get_flg`, `1099f0_sd_pstm_get_cur_adr`,
  `109aec_sd_pstm_get_stat`, `109bdc_sd_pstm_set_base_prm`,
  `109cf0_sd_pstm_set_drct_lev`, `109db0_sd_pstm_set_fx_ch`,
  `109e94_sd_pstm_set_fx_lev`, `109f54_sd_pstm_set_pan`,
  `10a0ac_sd_pstm_set_pitch`, `10a290_sd_pstm_set_vol` (library, sg_sd
  2.02.01's members, written from the ROM; PSG, the Set ones but
  `sdPstmSetBasePrm` a BSG host command each): the PCM stream port's
  per-slot state and parameters; levels and FX channel go to the driver
  as host commands, pan, volume and pitch (with fades) through the
  `sdDrvPstm*` members.
- `0a75f4_knG1Smph` (library, NAOMI's "knG1Smph Ver 1.00" lock, in no
  leak, written from the ROM; PSG/CSG/BSG): a lock taken with interrupts
  masked, handing out a fresh key each time it is taken; given back only
  with that key.
- `0a678c_gdRmc` (library, NAOMI's "gdRmc Ver 0.90", in no leak, written
  from the ROM; PSG/CSG/DSG/BSG): Sega's GD controller interface
  (`gdc.h`'s `gdGdc*`) over the ROM board: commands are queued for a
  server loop that runs them (`04bca4`), DMA goes through the RMC object
  (`0c3f50`).
- `0fb420` (library, NAOMI's own, in no SDK, written from the ROM; PSG):
  the GD commands' default handler (illegal request), named by `04bca4`'s
  table for every command RMC does not handle.

In progress (C in `naomi/src`, still built from `naomi/asm`):

- `0475c4` (library, libam's `nlam`; all its code in C, 16 of 127 functions
  not matching yet): one object,
  `nlam.c` with the files its version table lists (`backup.c`, `eeprom.c`,
  `userbkup.c`, `usereep.c`, ...). So far: a CRC-16 (`FUN_8c0475c4`, 0x1021
  kept in the top half, seed 0xdebdeb00); the system backup, two copies in the
  backup RAM (0xa0200008 and 0xa0200100, each a CRC over 0xf0 bytes) checked
  at start (`FUN_8c04778c`: 0 both good, 1 or 2 one rewritten from the other, 3
  both cleared); the user backup, two copies of the caller's data (rounded to
  a word, up to 0x3ef4 bytes) after two headers at 0xa02001f8; the EEPROM's
  two 18-byte system records and the user EEPROM (two copies of up to 42 bytes
  in the image's 0x2c..0x80), each checked the same way. The backup RAM
  functions are untested: sh4objtest cannot map 0xa0200000. Then the boot
  ROM's services (`nlaLoadBootService` copies them to 0xac018000 and points
  `var_8c2528fc` at their table; the `nla*` thunks jump through it), the
  cartridge ROM (wait states, `nlaReadROM`/`nlaReadROMDMA`, a CRC over it),
  the MIE's firmware (`FUN_8c0487f8` sets up Maple DMA and `FUN_8c048492`
  sends `init_8c06db48`, Z80 code), the EEPROM over the Maple driver
  (`FUN_8c048a20` reads, `FUN_8c048b1c` writes) and `nlaVersionInfo`. Then
  the system flags and credit settings (packed into the EEPROM image,
  `nlaSetSystemFlagForce`/`nlaCreditConfForce`), the old JAMMA link over
  Maple (`nlaJAMMA*`, `nlaOldJAMMAAccess`, the I/O board's ID), the system
  init (`nlaInitSystemBoot`: DIP switches, backups, EEPROM, the boot ROM's
  credit service) and the backups' and credits' API (`nlaGetCreditData`,
  `nlaCheckCreditEnough`, `nlaUpdateTotalTime`, ...).
- `028ce4_title` (`Title`): the arcade front end, replacing DC's `title`.
  Every function is in C: the rankings screen
  (`showRanking` installs `rankingTask`, whose four modes fade in, slide the
  10 rows in, show them for 300 frames and slide them out; a credit since the
  start ends it, back to `TitleStart`), and the name entry (`showNameEntry`
  loads `name_entry.bin` and installs `nameEntryTask`, whose five modes wait
  for the load, fade in, take letters, confirm and fade out; without a place
  it goes straight to the rankings): a wheel of 31 letters the steering
  turns, the accelerator or the start switch taking the middle letter (END
  accepts the name) and the brake taking one back, the three-letter name
  with a blinking slot, a 31-second timer, the word filter and the finish
  (`IoSetRankName`, then the rankings). Its sprites are
  `QuadSpriteDraw`s from one sheet, `var_rankingSheet_8c1d912c`. Also
  `queueCourseMacFiles`: each course rotates through three object layouts
  (`io` ROM files 0-11), one byte of `var_courseVariants_8c1d9138` per
  course, which `GameInit`'s `TitleResetCourseVariants` resets.
  The stop map (`TitleShowStopMap`, `StopMap`): the course's stops on its
  route map, in three kinds. Kind 0 comes before a run, blinks the first
  stop and starts the course; kind 1 follows `results`' run-end screen and
  shows the stops reached, the next one blinking; kind 2 follows an arcade
  run's last stop (`grading`) and shows them all. Kinds 1 and 2 slide the
  route map in (Shinjuku's for courses 0-1, Wangan's for 2-3) over their
  last 120 frames, then go to the name entry with the stops as the rank. A
  timer or the start switch ends each. Its loading mode: kind 1 reads a
  checksummed 36-byte block from the cartridge, which kind 0 checks and
  frees, setting `var_checksumFailed_8c173cac` on a bad sum; kinds 1 and 2 play MIDI 6
  and 5.
  The course select (`TitleShowCourseSelect`, `CourseSelect`), after
  `io`'s motor setup: its `course.pvr` sheet and the cart's file 12,
  its four modes (loading, fade in, input, fade out) drawing the panels,
  a 16-second countdown and the cart texture's header, the cursor (steered
  between four panels, sliding over 12 frames, the others shaded) and
  `confirmCourse`, which ends it on its timer, the accelerator or start;
  then the course's cart files are queued and its stop map (kind 0) shown.
  The coin prompts the attract and `route`'s loading screen draw
  (`TitleDrawCoinStatus`): with coins, `TitleDrawPrompt` (INSERT COIN,
  the cart's file 15 texture, or PRESS START with the start lamp,
  blinking) and `TitleDrawCredits`; on free play, "FreePlay" and PRESS
  START.
  The title (`TitleStart`, `titleTask`): one handler per `MenuState`
  state (`init_titleStates_8c062168`, 19): the load; the export warning
  (`njPrint`, 300 frames, once: `io`'s `IoMarkWarningShown_8c024996` marks it
  shown); three logos of the title sheet (sprites 1, 5, 0), each faded in,
  held and faded out; the title fading in on a 0xdcdcdc back colour, the
  bus sliding in and the flag rising (a credit or a coin skips to PRESS
  START); PRESS START, which takes a credit (`coin`'s `nlaCheckCreditEnough`) and
  starts the game (`acceptStart`: `IoStartPlay`, then `io`'s
  motor setup) or after 750 frames goes to the attract. On free play start
  works from the first logo on. `TitleStart` (direct: straight to the
  title) also reads a checksummed 52-byte block from the cartridge and
  clears `var_tampered_8c173ca8` only on a good sum; while it is set, PRESS START
  leaks `syMalloc(0x1400)` on about one frame in seven.

- `023468_io`: DC `io`'s object and source, which carries the cabinet's
  I/O from 8C023BE8 on (`NAOMI_CHANGE_CABINET_IO`). The cabinet. `IoInit` clears the
  settings, `IoStart` initialises `jvs` and `coin`, shows the I/O error
  screen if the board falls short (two players, 12 switches, 3 axes, a coin
  chute), loads the backed-up `CabinetSettings` (defaults on a failed read or
  a bad magic) and resets the outputs and the motor link.
  `IoReadSwitches` turns board 1's switch and analog reports into each
  player's held/pressed/released words (`IoGetSwitches`) and the axes
  (`IoGetAxis`, rescaled by `CabinetSettings`' ranges); TEST, or bit 4 of `nlaInput6149[5]` clear, leaves for the
  test mode. `IoSendOutputs` queues
  a general purpose output command (0x32) on the last board: the lamps
  (`IoSetLamps`) and the motor command (`IoMotorSend`),
  bit-reversed and inverted. The motor link handshakes (0xf1 reset, 0xf0
  sync, 0x3f start, each until echoed, 30 tries) through the two players'
  switch bits 15-12, then hands over to the status check (`NAOMI_CHANGE_MOTOR_STATUS`);
  `IoVibStart`/`Step` play a motor type's command patterns, and
  `IoInstallMotorSetup` sends the model letter and the steering centre
  before calling `title`. Also: two ranking tables of 10
  (`IoRankInsert`), play statistics (`IoRecordPlay`), the operator
  settings, the credits chime (`IoUpdateCredits`), a switch code that
  shows the board IDs, the queue of cart files `IoLoadMacFiles` loads,
  and a texture loader for `title`. The command meanings, the settings'
  fields and the rankings' keys are inferred from the code.
- `0474b0_cart` (library, the SDK's `nlasec`, compiled with SHC 5.0): the cartridge's protection chip through the ROM port
  at 0xa05f7000 (offset high half with flags in bits 15-12, low half, data).
  `nlaPFSBDecodeRequest` writes up to 0x10000 bytes at `addr` + 0x20000 with flags
  0xc000; `nlaPFSBDecodeRead` sets an address (in halfwords) and a 16-bit key
  at 0x1fff8-0x1fffc with flags 0x4000 and reads `size` bytes back from
  0x1fffe, high byte first. `title` writes a block to 0x2000000 and reads it
  back decrypted (its checksum buffer). `nlaPFSBAccessBank` (uncalled) ORs
  0x1000 into every high half (`nlaPFSBBank`). The chip is inferred (MAME's 315-5881 model
  has registers at 0x1fff8-0x1fffe and RAM at bit 17).

## Status

- Matches: SHA-1 above; `./build.py matching` (original) and
  `--version reva` still match, and `asm/reva` is unchanged.
- Tooling: `scripts/check_naming.py` (via `scripts/lint.sh`, which runs the
  NAOMI matching build) checks the game units' symbols; function names
  only once a unit's `.src` carries `; @unit <ShortUnit>`. The SDK library
  units in NAOMI_UNITS (`cart`, `0475c4`, `coin`, `jvs`) carry `@library`
  and keep the SDK's names, unchecked; the library-side gap units are
  skipped. A `naomi/src` unit gets the `src/`
  rules (check_naming, check_private_decls) from its C object in the NAOMI
  matching build, once that build compiles it from C.
- No `.INCBIN`. Raw data left in `naomi/asm` for hand-fixing:
  - the cart header (`020000_header`, all `.DATA.L`);
  - code no function start reaches, emitted as `.DATA.W`: game units
    `023468_io` (`io`'s part),
    `0475c4`, `021000_startup` (one halfword); library
    units `04bca4`, `0705c0`, `076b5c`, `076fe4`,
    `09b9a4`, `09cc00`, `0a6344`, `0b5080`, `0b7238`,
    `0b8ea0`, `0bd2e0`, `0bee00`, `0c3f50`, `0c525c`, `0f0320`, `0f6004`
    (unreferenced functions without a prologue, data in P, or jump-table
    targets). `scripts/decode_raw.py` turns a range of them back into
    instructions, pools and labels;
  - `04bca4`'s offsets (runtime, P): the `braf` at 8C04BDA4 goes to gdRmc's
    `FUN_8c0a6b44` (H'0005AD9C), and `FUN_8c04bca4`'s 48 table words are
    offsets from 8C04BCBC to RMC's handlers and `0fb420`. asmsh and lnk take
    them as `_sym-LP_8c04bcbc` (the build matches), but sh4objtest cannot
    read a two-symbol relocation, so they stay numbers;
  - pool words: only words with 0x8C in the top byte that land in a known
    section are pointers; everything else is a number;
  - data sections: every word that looks like a pointer into a known section
    is one (rarely, a number may be named);
  - pointers into an R10.1 object where it exports nothing at or before the
    address stay raw numbers.
- R10.1 objects the scan found but that are not linked (their place went to
  `naomi/asm`): NAOMI Kamui's `kmglobal`, `kmimem`, `kmvtxbuf`, `tactrl`
  (same bytes, but every R10.1 reference to `_kmiDeviceExtension` lands 4
  bytes short of NAOMI's), `kmvertex` (relocations disagree), `kmutil` (its
  build string is from Nov 15 1999, R10.1's Jul 26 1999); `njSystem_`
  (`__nj_version` 0x01200106, R10.1's 0x01100111); `memcpy8_` (inside
  NAOMI Kamui's `kmasm_`); `mw_rnacs`, `sfd_win`, `kmuConvertFBtoBMP`
  (coincidences inside other code); the `sd_snd_mem_write_*` stubs at
  8C0C264C (identical; under Open). `syChain_`, `syIntCtrl_`, `sySq_`,
  `sh4tmr_` and `syMmu_` are R10.1's byte for byte, build strings included,
  and build from C. The bootstrap judged each section on its own, and
  missed data-only members and stubs that relocations tell apart; linked
  since: `sd_midi_set_pitch_`, `sd_midi_set_vol_` (Taken 164), `asinf`,
  `njSetFogColor_`, `njSetFogTable_`, `mpsmp_`, `adx_fcch`,
  `sd_pstm_set_use_slot_num_`, `njGlobal_`, `sd_global_variable_`,
  `sd_buffer_`, `sy_g2_variable_`, `njModelGlobal_` (Taken 165).
- Where several libraries hold the same object (cri_adxs/sofdec/sofdecfx,
  sg_mw/sg_mwa64/sg_mwk2/sg_mwk2a) the bytes and names agree; the template
  takes it from cri_adxs, then sg_mw, then sofdecfx.

## Rev A vs original

| | Rev A | Original |
|---|---|---|
| P sections matched whole (of 71) | 35 | 33 |
| Chunks exact (of 318) | 180 | 177 |
| Exact chunk bytes (of ~130 KB) | 65,926 | 61,730 |

The only units that match whole against Rev A and not against the original are
`01b19c_system_menu` and `02786c_bus_draw`: NAOMI derives from Rev A or later,
not from V1.003. Whole-object matching verifies code only.

## Method (the draft scan)

```sh
dcmatch build-db build/output_matching_reva/src build/output_matching_reva/asm --sdk "TBG RevA" -o reva.json
dcmatch scan naomi.bin --base 0x8c020000 --db reva.json        # whole objects
dcmatch scan naomi.bin --base 0x8c020000 --db db.json --sdk "Katana R10.1"
python3 delink.py naomi.bin --base 8c020000 --range 8C02117C-8C04AB7C
```

## NAOMI changes

Shared units ported from `naomi/asm` to C, each difference a flag in
`src/version.h` (`NAOMI_FIX_` / `NAOMI_CHANGE_`, defaulted on by
`VERSION_NAOMI` through `NAOMI_DEFAULT`). To triage a unit,
`scripts/naomi_cover.py` aligns its Rev A listing with its `naomi/asm` file
function by function, across the whole unit, so a DC function still pairs
with its copy where NAOMI inserts new ones:

| Function | Flag | NAOMI |
|---|---|---|
| `SbInitSystem` | `NAOMI_CHANGE_WORK_RAM_32MB` | The heap runs to 0x8DFFFFFF (DC: 0x8D000000), NAOMI's 32 MB |
| `MessageBoxScroll`, `MessageBoxScrollStart`, `MessageBoxScrollWrapped` | `NAOMI_CHANGE_SCROLLING_MESSAGE_BOX` | New: the current textbox scrolls sideways and wraps at the screen edge (`attract`'s ticker); one more B word, `var_scrollWrapped` |
| `CinematicStartTour` | `NAOMI_CHANGE_TOUR_TEXTBOX_ONE_LINE` | The caption textbox is 0x20 tall (one line; DC 0x40) |
| `ReplayMenuFreeSessionAssets` | `NAOMI_CHANGE_RELINE_BUS` | `CurrentCourse` gains `relineBus_0x50` (`s_`/`w_reline_bus.dat`, loaded by `route` outside the attract demo), freed here unless `var_isAttractDemo` |
| `placeBus`, `BusInitStart` | `NAOMI_CHANGE_RELINE_BUS` | While `var_relining` is set, the bus starts at reline point `var_hudState.relinePoint_0x3c` (`stop`'s `StopGetRelineArea`; 99 = the first stop) instead of the segment's stop, and its camera state is restored, with the doors shut |
| `ReplayMenuFreeSessionAssets`, `driveCueTask` | `NAOMI_CHANGE_CABINET_VIB_PLAYER` | Vibration goes through a pattern player of NAOMI's own in `io`: `IoVibReset_8c0243a2` resets it where DC calls `VibClear`, `IoVibStart_8c0242f4(0)` starts a pattern where `driveCueTask` called `VibStart(1/2)`, and `IoVibStep_8c024332` steps it every frame where it called `VibUpdate` (no port or setting check) |
| `driveCueTask` | `NAOMI_CHANGE_STOP_NAME_ADX` | The stop-name ADX is segment + 30/8/17 (Wangan/Shinjuku/Ome; DC 63/40/17), with no practice-lesson offset (the lesson tests are left, dead) |
| `DriveCueStartReverseBeep`, `DriveCueStopReverseBeep`, `clearReverseBeep`, `DriveCueInit` | `NAOMI_CHANGE_REVERSE_BEEP` | New: `bus_input` starts a MIDI loop (`midiHandles[2]`, sequence 2) on shifting into reverse (gear 5) and stops it on shifting out; `DriveCueState` gains `reverseBeepOn_0x1c` (B 0x20), cleared by `DriveCueInit` |
| `SpriteGetQuadSize` | `NAOMI_CHANGE_QUAD_SPRITE_SHEETS` | New: the width and height of an entry of a quad-texture sprite sheet (byte offsets to entries of size then UVs; `quad_sprite` draws them), for `title` |
| `RenderQueueDrawAlt`, `drawLayer` | `NAOMI_CHANGE_DRAW_CMD_CALL_ALT` | New: queues `DRAW_CMD_CALL_ALT` (7), which `drawLayer` draws as `DRAW_CMD_CALL`; `hud` uses it |
| `initEntryState` | `NAOMI_FIX_TRAFFIC_SPAWN_PAST_PATH_END` | A spawn's path seek that reaches the path's end (-1) or a block the script does not enter with opcode 1 restarts at the first block, distance 2.0 (DC reads past the end); a dead `if (0)` before the check (a guess) shapes the registers |
| `TrafficRunEntryScript` | `NAOMI_CHANGE_TRAFFIC_SPEED_OVERRIDE` | While `asset_queues`' `var_tampered_8c173ca8` (NAOMI's own, unnamed; `title`'s `TitleStart` sets it on a bad cartridge checksum, a tamper flag) is 1, opcode 1 sets the cruise speed to 100 |
| `taskLoadQueuedPvms`, `taskLoadQueuedTexlists` | `NAOMI_CHANGE_CHECKSUM_FAIL_CORRUPTS_LOADS` | While `var_checksumFailed_8c173cac` is 1 (`title` sets it when a 32-byte block's checksum does not match; `game`'s `GameInit` clears it and `var_8c173cb4`, `title`'s checksum buffer), a failed PVM read zeroes two bytes of the buffer at `rand() / 32768 * 50` unless that is a multiple of 10; the texlist loader draws a random number per texture and drops it (the store through `&r` is a guess). Three B words of NAOMI's own after `var_vmBusy` (`var_8c173cb0` unreferenced) |
| `drawVmMenu`, `drawVmWarning`, `fileSelectTask` | `NAOMI_CHANGE_VM_SCREENS_DRAW_NOTHING` | `vm_select`'s draw functions are empty; `file_select`'s (`drawNumber`, `drawFileCard`, `drawFileSelect`) are gone, and `fileSelectTask` no longer calls them. NAOMI's `title` never enters VM select, so neither screen is reachable |
| `FileSelectResetSettingDefaults` | `NAOMI_CHANGE_DEFAULT_VIEW_COCKPIT` | The default view is the cockpit (0; DC 2, third person near) |
| `vmMenuTask` | `NAOMI_CHANGE_VM_SELECT_SKIPS_FILE_SELECT` | The fade out to file select ends without calling `FileSelectEnter` |
| `vmMenuTask` | `NAOMI_CHANGE_MENU_STATE_WORD_0X78` | `MenuState` has a word of NAOMI's own at 0x78 (unidentified; `title` owns the struct), so `bupInfo_0x78` is at 0x7c |
| `var_bootSentinel` | `NAOMI_CHANGE_BOOT_SENTINEL_8_BYTES` | 8 bytes (DC 12): `IoCheckColdBoot`'s `strcpy` of "FortyFive" runs 2 bytes into `io`'s B (`var_8c173d2c`, which nothing reads) |
| `inputManualTask`, `inputAutoTask` | `NAOMI_CHANGE_NO_PAD_VIB_PORT` | No vibration pack lookup on ports 1/2, and no clearing of the pad state when port 0 has no controller; the manual task sets `var_vibport` to -1 every frame, the auto task leaves it (its `else` is empty) |
| `IoInstall`, `inputRawTask` | `NAOMI_CHANGE_INPUT_RAW_TASK` | New: mode 2 installs a task that copies port 0's held buttons as they are (`pdGetPeripheral` is lib unit `073374_pdmain`'s: Shinobi's `PDMAIN_`) |
| `FUN_8c023a4e`, `FUN_8c023ab8`, `FUN_8c023b74`, `FUN_8c023b84` | `NAOMI_CHANGE_MOTOR_STATUS` | New: the motor board's status check (`~` of bits 15-12 of `io`'s two I/O words; 0xff 31 times in a row moves `io`'s link to phase 2, codes E0-E3/E6-E9/EA to phase 1) and its "MOTOR TROUBLE CODE" / "MOTOR NETWORK ERROR" prints; `io`'s motor state machine (`init_motorPhases_8c0585c4`/`init_motorModes_8c0585d8`) calls them. The I/O words are `Uint16[4]`s, the form that matches |
| `motorPhaseStart_8c023be8` to `IoInit_8c024e8e` (57 functions) | `NAOMI_CHANGE_CABINET_IO` | New: the cabinet's I/O, NAOMI's code from 8C023BE8 on in `io`'s object (see `023468_io` above) |
| `BusCameraUpdate` | `NAOMI_CHANGE_ARCADE_VIEW_BUTTON` | The view changes on the cabinet's switch 0x10 (`io`'s `IoGetSwitches_8c024c7e(1, mask)`, pressed switches) instead of the pad's Y, and never in the attract demo |
| `BusCameraUpdate` | `NAOMI_CHANGE_COCKPIT_CAMERA_IN_BUS_FRAME` | The cockpit camera is (0, 2 + pitch offset, 0) through the bus's world matrix (`njCalcPoint`), not its position raised by that height; a dead `if (0)` before `njInitCamera` (a guess) shapes the registers |
| `BusTask` | `NAOMI_CHANGE_ARCADE_BUS_CONTROLS` | Outside the attract demo the cabinet drives the bus: `bus_input`'s `BusInputUpdateCabinet` (NAOMI's own) runs instead of `BusInputUpdate`, switch 4 closes the doors and 8 requests the stop announcement (DC: the pad's A for both; the demo keeps A for the doors), and 2 plays SFX 25. The input call re-reads `var_isAttractDemo` in its else arm |
| `updateGearSelector`, `applyThrottleCabinet`, `applyBrakingCabinet`, `applyBrakingSfxCabinet`, `BusInputUpdateCabinet` | `NAOMI_CHANGE_ARCADE_BUS_CONTROLS` | `bus_input`: the gear selector is a reverse lever (held switch 0x2000 takes gear 5 to 0, 0x1000 gear 0 to 5, starting or stopping the reverse beep; not in the attract demo), for both input paths. New: copies of the pedal functions and `BusInputUpdate` on the cabinet's axes (`io`'s `IoGetAxisRange_8c0249e4` range, `IoGetAxis_8c024c26` reading; deadzone = rest + 16, the peak rescaled to the axis's own maximum), signal switches 0x100/0x200 (toward the side already on does nothing) and wheel (`IoGetSteering_8c024c14`, deadzone 4; DC 8) |
| `BusInputUpdate` | `NAOMI_CHANGE_CABINET_VIB_PLAYER` | Starting the engine plays `io`'s pattern 1 (DC `VibStart(0)`) |
| `BusTask` | `NAOMI_CHANGE_DEMO_BUS_CAMERA` | The demo play mode also takes the bus camera while `attract`'s `var_8c1d9094` (NAOMI's own) is 1 |
| `SceneObjectsStartAssetRequests`, `SceneObjectsInstall` | `NAOMI_CHANGE_SCENE_OBJECT_START_PHASE` | Type-2/3 rows carry a fifth flag byte that their slot keeps (`AssetRequestSlot` grows to 0x1c, `startPhase_0x18`) and their task starts in (DC: phase 0); an empty `default:` first in `SceneObjectsInstall`'s switch (a guess) shapes the scratch registers |
| `ResultsShowRunEndScreen`, `runEndScreenTask`, `runEndScreenHold`, `runEndScreenExit` | `NAOMI_CHANGE_ARCADE_RUN_END_SCREEN` | New: `drive_msg` (`grading`) installs a task that draws the common sprite 0 at (160, 160) for 60 frames, fades out over 20, frees the session assets and calls `title`'s `TitleShowStopMap_8c02ad5c(1)`. Its phase table is D after `init_finishBonusTable`, its 8-byte state B after `var_runFailed`. NAOMI never calls `ResultsShowPassedRun` (the bootstrap left it raw) |
| `fadeOutTask` | `NAOMI_CHANGE_FADE_OUT_HIDES_SCENE` | Ending the hold also clears `var_sceneVisible`, as `RenderDrawFrame`'s fade-out does; a dead `if (0)` in the ramp arm (a guess) shapes the registers |
| `ResGroupFreeAll`, `EndingStart`, `PracticeMenuReturn`, `ProfileFileEnter`, `AlbumEnter`, `CourseMenuReturn`, `installResults` | `NAOMI_CHANGE_COMMON_RESOURCES_RESIDENT` | The common menu resources (`var_menuState.resourceGroupA_0x00`) stay loaded: `ResGroupFreeAll`, `ProfileFileEnter` and `AlbumEnter` no longer free them, and the menus no longer request them (`CourseMenuRequestCommonResources`) |
| `loadSoundFile`, `initSoundDriver`, `downloadSoundBank`, `SndInit` | `NAOMI_CHANGE_SOUND_LOADS_OWN_FILES` | New: `sound` reads `manatee.drv` and `bus.mlt` itself (`loadSoundFile`: open, sector-align, read, then `sdDrvInit` or `sdMultiUnitDownload`); `game` no longer queues them, so `var_sndDrvData`/`var_sndBankData` are gone from B. `downloadSoundBank` is left empty and uncalled |
| `SndSetSoundMode`, `SndGetSoundMode` | `NAOMI_CHANGE_NO_SOUND_MODE_CONFIG` | Empty: no console system config to read or write |
| `SndSetMidiVol` | `NAOMI_CHANGE_MIDI_VOL_STEPS` | The SFX volume steps are 0, 14, .. 127 (DC 0, 25, .. 229) |
| `init_adxfPartitionInfo` | `NAOMI_CHANGE_VOICE_AFS_ONLY` | One ADXF partition, `voice.afs` with 50 files (DC: `bgm.afs`, 80, then `voice.afs`, 1326); `var_adxfWork` is 136 bytes (`MAX_NFILES` 56 or 57 both fit; 56 taken) |
| `updateTask` | `NAOMI_CHANGE_RELINE_BUS` | A nonzero low byte of the map's `markAudioCue_0x3b8` is stored to `HudState.relinePoint_0x3c` (HudState grows to 0x40; `bus_init` reads it) |
| `init_hudPanel` | `NAOMI_FIX_HUD_PANEL_SCREEN_EDGE` | The bottom panel reaches x 640 and y 480 (DC 639, 479) |
| `FUN_8c0365e4`, `FUN_8c0366f4`, `FUN_8c036578`, `FUN_8c036648` | `NAOMI_CHANGE_SEGMENT_START_CARDS` | New: `route`'s load task starts the drive (`GameEnterDrive`, then `IoPollDrive`) through `hud`: on the first segment, and on the second (whose run clock then starts 450 frames before the course config's `ukn_0x0c` time for it), of a day or night course, after 180 frames of card 14/13 of NAOMI's sprite sheet `var_8c1d8d8c` (`globals`) and a fade out |
| `HudInstallOverlay` and 19 helpers, `updateTask` | `NAOMI_CHANGE_HUD_OVERLAY` | New: on the first segment of a day course outside the attract demo (`game`'s `GameEnterDrive` installs it), a task draws guide prompts from two phase tables (`HudOverlayState.mode_0x10`; the phase is bits 8-11 of the map's cue, set by `updateTask`): doors, announce (blinking the cabinet lamp of that switch, `io`'s `IoSetLamps_8c024560`), lane, and sprite-only ones on translucent backdrops; blinking arrows at the signal mark, at each popup for its frames (`updateTask` passes them) and at a new drive instruction; an on-time sign; and once late, `io`'s drain (`IoGetLateDrain_8c0249ac`) off the driver points every 30 frames, with `grading`'s `GradeDrawLateBlink_8c042c94` |
| `CourseMenuRequestCommonResources` | `NAOMI_CHANGE_ARCADE_COMMON_RESOURCES` | Loads `arcade_common_parts.dat`, `arcade_common.dat` and `arcade_common.pvm` (DC: `common_*`); `course_menu`'s C grows by 0x16 |
| `stopSceneTask`, `setCountUpStep` | `NAOMI_CHANGE_NO_STOP_CLOCK_CATCH_UP` | The stop scene ends as soon as its last phase starts: the run clock no longer counts up to the schedule time (`setCountUpStep` is gone) |
| `stopSceneTask` | `NAOMI_CHANGE_STOP_BGM_ADX` | The BGM after a stop is ADX time of day + 4/1 (Wangan/Shinjuku; DC 8/2/5); Ome's case sets no track (the call passes whatever r5 holds) |
| `skipStopTask` | `NAOMI_CHANGE_SKIP_STOP_PLAYS_BGM` | Plays the route's BGM as `stopSceneTask`'s end does (Shinjuku's attract demo: track 2), and leaves the camera mode alone |
| `PassengerStopSceneInit` | `NAOMI_CHANGE_RELINE_BUS` | Relining skips the stop scene (`skipStopTask`); DC: practice mode unless its rules ask for the scene |
| `AttractStart` | `NAOMI_CHANGE_ATTRACT_DEMOS` | Two demos (index 1 then 0: `demo1`, `demo10`) from a 14-entry table of NAOMI's own (DC: 10 of 20) |
| `demoLoadTask`, `AttractStart` | `NAOMI_CHANGE_DEMO_QUEUES` | `AttractStart` collects texture memory (`njGarbageTexture(var_tex, 0xc00)`) and inits the queues for 3 DATs and 1 PVM (DC 1 DAT); the load task frees them after unpacking |
| `AttractRequestAssets`, `AttractInstallGuide` and 20 helpers | `NAOMI_CHANGE_ATTRACT_GUIDE` | New: `route` requests `add_demo_parts.dat`/`.dat`/`.pvm` into `var_8c1d9094.res_0x04` (16 bytes: the demo bus camera word, then the resource group), and `game`'s `GameEnterDrive` installs a task over the demo player (where DC installed `attractDemoTask`): demo 1 runs the cinematic tour, demo 0 a guide of twelve phases (scrolling prompts: close the doors, accelerate, drive safely, announce, signal, brake; bobbing arrows and blinking sprites, the demo paused while a prompt is up, `var_8c1d9094` giving it the bus camera). Either ends after its time (the tour's 1800 frames), on switch 0x80 (free play: `var_8c1d8d60` 1; else when `0475c4`'s `nlaCheckCreditEnough` allows, starting a game through `io`'s `IoStartPlay_8c024976`/`IoInstallMotorSetup_8c024514`), or when player 0's credit or remain (`var_creditInfo_8c1d8d20`) passes its value at the start (to the title); one empty uncalled function (`FUN_8c0280f8`) |
| `var_loadingResourceGroup` | `NAOMI_CHANGE_ARCADE_LOADING_SCREEN` | Gone from `globals`' B, and `game` no longer requests `loading.pvm`/`load_parts.dat`/`loading.dat`: NAOMI's `route` draws a loading screen of its own (`load_arcade.pvr`/`.bin`, quad textures). `route`'s and `io`'s DC uses are under the flag; `GameInit` requests `route`'s instead (`RouteRequestLoadingScreen`) |
| `route` data, `requestCourseAssets` | `NAOMI_CHANGE_ARCADE_COURSES` | NAOMI's course tables (segments, stop counts, scene objects, a 49th course); each `CourseConfig` gains `schedules_0x68`, three schedules, and `requestCourseAssets` stores to `ukn_0x0c` the one `io`'s operator setting picks (`IoGetOperatorSettings_8c0249be`, `OperatorSettings.schedule_0x00`) |
| `requestCourseAssets` | `NAOMI_CHANGE_COMMON_DIR` | Shinjuku's and Wangan's courses load from `\COMMON` (DC `\SD_COMMON` etc.); the PVR directories and Ome's stay |
| `requestCourseAssets`, `routeLoadTask` | `NAOMI_CHANGE_ARCADE_MAC_FILES` | The four mac files are queued only in the attract demo; the load task calls `io`'s `IoLoadMacFiles_8c024012` (unpacks the entries registered with it) before relocating them |
| `requestCourseAssets`, `routeLoadTask` | `NAOMI_CHANGE_RELINE_BUS` | Outside the attract demo, `s_`/`w_reline_bus.dat` into `relineBus_0x50` (Shinjuku/Wangan); the load task's end clears `HudState.relinePoint_0x3c` |
| `RouteFreeVehicleAssets`, `segmentReloadTask` | `NAOMI_CHANGE_NO_INTERIOR_TEXTURE_CACHE` | The interior's textures are neither released from nor loaded into the texture cache |
| `RouteInstallSegmentReload` | `NAOMI_CHANGE_SEGMENT_REFUND_SETTING` | A segment boundary refunds `io`'s `IoGetSegmentRefund_8c0249b8()` driver points (an operator setting; DC 30) |
| `requestVehicleAssets`, `routeLoadTask` | `NAOMI_CHANGE_ATTRACT_GUIDE` | The attract demo also requests the guide's assets (`AttractRequestAssets`); when the start switch went down during its loading screen (`var_loadingStarted_8c1d90a4`), the load task's end drops the demo (render queue, overlay, `io`'s `IoStartPlay_8c024976`/`IoInstallMotorSetup_8c024514`) instead of entering the drive |
| `routeLoadTask`, `segmentReloadTask` | `NAOMI_CHANGE_SEGMENT_START_CARDS` | Outside the attract demo the tasks end in `hud`'s `FUN_8c0365e4`/`FUN_8c0366f4` instead of `GameEnterDrive`; the segment reload first sets `RunState.scheduleTime_0x14` from the course's `ukn_0x0c` for the next stop |
| `routeLoadTask`, `segmentReloadTask` | `NAOMI_CHANGE_CABINET_VIB_PLAYER` | `io`'s `IoVibReset_8c0243a2` after the first queue pass starts |
| `RouteRequestLoadingScreen` and 8 helpers; the three load tasks, `RouteInstallLoad`, `RouteInstallSegmentReload` | `NAOMI_CHANGE_ARCADE_LOADING_SCREEN` | New: `load_arcade.pvr`/`.bin` (`var_loadingScreen`, `LoadingScreen`), drawn through `quad_sprite`'s `QuadSpriteDraw` on a 0xfff5b757 back color: a frame, a 90-frame timer bar blinking every 10, nine dots with a walking gap, then (table `init_8c061edc`) the route's map at the current segment or, in the attract demo, a panel whose start switch can begin a game (`var_loadingStarted_8c1d90a4`). The tasks draw it every frame and hold in a new state until the timer runs out; `routeLoadTask` gains `ROUTE_LOAD_STATE_EXIT` and `segmentReloadTask` `SEGMENT_RELOAD_STATE_HOLD` |
| `RouteFreeQuadSheet`, `RouteRequestQuadSheet` | `NAOMI_CHANGE_QUAD_SPRITE_SHEETS` | New: free, and queue from `\SYSTEM`, a quad-texture sprite sheet (`QuadSheet`: texlist, names, entries `.bin`) |
| `pickWaitingPassengers` | `NAOMI_CHANGE_ALL_STOP_CANDIDATES_WAIT` | Every candidate spot gets a passenger (up to 16; DC: a random 1..candidates) |
| `StopSetup` | `NAOMI_CHANGE_NO_EVENT_STOPS` | No `EventScanCandidates`: story-event segments no longer force a stop. Also holds the dead `if (0) { totalSegments = 1; }`, a shim for an unknown edit (`naomi_decisions.md`, Taken 48) |
| `StopSetup` | `NAOMI_CHANGE_STOP_SETUP_SCHEDULE` | The run clock starts 450 before the course schedule's (`ukn_0x0c`) entry for the previous stop segment, and the schedule time is entry 1; no practice-mode case |
| `StopUpdateArrival` | `NAOMI_CHANGE_STOP_ARRIVAL_RADIUS_5` | Stopping within 5.0 of the stop arrives (DC 3.0; the running-minimum check stays 3.0) |
| `FUN_8c044618` | `NAOMI_CHANGE_UNUSED_STOP_ADVANCE_ATAN2F` | New, uncalled: `StopAdvance` from the current segment, its headings from `atan2f` (scaled by 65536 / `TWO_PI`) instead of `njArcTan2` |
| `StopGetRelineArea`, `StopDrawMarker` | `NAOMI_CHANGE_RELINE_BUS`, `NAOMI_CHANGE_ATTRACT_GUIDE` | New: a reline point's `PathRecord` from `relineBus_0x50` (99: the first stop's area, from `lineBus_0x08`), for `bus_init`. `drawStopMarker` is public: `attract`'s guide draws the marker |
| `pauseUpdate`, `pauseTask`, `pauseToggleTask` | `NAOMI_CHANGE_NO_PAUSE` | No pause menu (`pauseUpdate` is gone; its data stays), no Start freeze, and no return to the title on a soft reset in either root task |
| `runStartViewTask`, `GameEnterDrive` | `NAOMI_CHANGE_RELINE_BUS` | A reline start takes no mirror once the doors shut, as an Ome start does, and ends the reline; while relining `GameEnterDrive` also calls `grading`'s `GradeRestoreReline_8c044042` |
| `GameEnterDrive`, `GameInit` | `NAOMI_CHANGE_ATTRACT_GUIDE` | The attract demo calls `AttractInstallGuide` where DC installed `attractDemoTask` (gone), the demo player and the tour; `GameInit` calls `AttractClearBusCamera` |
| `GameEnterDrive` | `NAOMI_CHANGE_HUD_OVERLAY` | The first segment of a day course, outside the attract demo, installs the overlay (`HudInstallOverlay(var_route)`) |
| `GameStartCourse` | `NAOMI_CHANGE_COURSE_START_MANUAL_DRIVE` | A course starts in manual drive mode (DC: the saved `driveMode_0xc5`) |
| `bootTask` | `NAOMI_CHANGE_SOUND_LOADS_OWN_FILES` | Once `GameInit`'s assets are in, it hands over to the title at once (DC: a second pass for `manatee.drv`/`bus.mlt`) |
| `bootTask` | `NAOMI_CHANGE_TITLE_ROM_TEXTURE` | Before `TitleStart`, `title`'s `TitleLoadPromptTexture_8c02b8a4` reads entry 15 of `io`'s cartridge ROM table (`init_macFiles_8c0585e0`) into a 256x256 RGB565 texture of `title`'s (global index 200011) |
| `GameInit`, `GameMain` | `NAOMI_CHANGE_ARCADE_IO` | `io`'s JVS I/O: `GameInit` starts it first (`IoInit_8c024e8e`) and brings it up last (`IoStart_8c024e4c`: the I/O board check, whose failure shows an error screen; `var_creditInfo_8c1d8d20` cleared; the motor link reset); every frame `GameMain` first runs `coin`'s `nlaVblankFunction`, reads the switches (`IoReadSwitches_8c024dd4`; on TEST it exits the system and jumps through a BIOS vector, `0475c4`'s `nlaJumpTestMode`: the test mode, inferred), checks the board every 1800 frames (`IoCheckLink_8c023d52`), sends the outputs (`IoSendOutputs_8c0245a0`) and runs `nlaUpdateSystemBackup`. `GameMain` also reserves 0xE0 bytes of frame nothing touches (an unused `char[0xe0]`, a guess) |
| `GameMain` | `NAOMI_CHANGE_COIN_CREDITS` | Once sound is up (`var_midiHandles[0]`), `IoUpdateCredits_8c024ba0` copies the credit state into `var_creditInfo_8c1d8d20` and, unless free play, plays MIDI SFX 24 on a coin or a service credit (up to 9 credits) |
| `GameMain` | `NAOMI_CHANGE_MOTOR_STATUS` | After the tasks, steps `io`'s motor link (`IoMotorUpdate_8c023d34`) unless operator setting byte `IoGetMotorType_8c0249b2` is 3 or more |
| `GameInit` | `NAOMI_CHANGE_GRAPHICS_MEMORY` | 0x2C0000 bytes of texture memory (DC 0x100000); vertex buffers 960000/320000/320000/480000/30000 (DC 800000/320000/320000/320000/20000) |
| `GameInit` | `NAOMI_CHANGE_CABINET_VIB_PLAYER` | `io`'s `IoVibReset_8c0243a2` where DC calls `VibClear` |
| `GameInit` | `NAOMI_CHANGE_INIT_PRINT` | `njInitPrint(NULL, 0x80, 0)` and `njPrintSize(16)` (DC: only the debug-menu build inits njPrint) |
| `GameInit` | `NAOMI_CHANGE_BOOT_ASSETS` | Queues 19/8/1/9 (DC 16/8/0/8); the door motion from `\COMMON` (DC `\SD_COMMON`); `warning_parts.dat`/`warning.dat`/`warning.pvm` into `var_8c1d8d8c` |
| `GameInit` | `NAOMI_CHANGE_COMMON_RESOURCES_RESIDENT` | Requests the common menu resources once, at boot (`CourseMenuRequestCommonResources`) |
| `GameInit` | `NAOMI_CHANGE_COURSE_VARIANTS` | Last, `title`'s `TitleResetCourseVariants_8c02a2ce` starts every course over from its first object layout (`var_courseVariants_8c1d9138`: the layout bytes 0, the last course -1) |
| `GameInit` | `NAOMI_CHANGE_BOOT_RANDOM_SEED` | `njRandomSeed` from `0475c4`'s `nlaGetTotalTime` (the cabinet's running time, from the backup RAM) |
| `GameInit` | `NAOMI_CHANGE_CHECKSUM_FAIL_CORRUPTS_LOADS` | Clears `var_checksumFailed_8c173cac` and `var_8c173cb4` (a pointer: `title`'s checksum buffer) |
| `adjustPoints`, the graders, `runPhaseTask`, the glyph rows (D) | `NAOMI_CHANGE_ARCADE_PENALTIES` | `grading`'s penalties are -10 to -30 (DC up to -200): collisions -20/-25/-30, off course -10/-20/-30, wrong way, signal violation and near miss -30, door and a repeated wrong lane -20, the rest -10; each banner row gains the number's glyphs |
| `adjustPoints` | `NAOMI_CHANGE_LOST_POINTS_TALLY` | Each penalty also goes to `io`'s `IoSubtractTally_8c0246ea` (a tally of its own) |
| `adjustPoints` | `NAOMI_CHANGE_FIRST_SEGMENT_FREE` | The points stay put on a day course's first segment (the guided one); the penalty is still counted and shown |
| `gradeFrame`, `driveMsgDraw`, `GradeInstall`, `GradeDrawLateBlink` and 4 helpers | `NAOMI_CHANGE_LATE_DRAIN` | Running late drains `io`'s `IoGetLateDrain_8c0249ac()` points every 30 frames (DC 1, only with a drive mark up), into the tally too, and blinks msgSet 0x1d's banner (14 of every 28 frames, `var_lateBlinkOn`/`var_lateBlinkTimer`, B after `var_wallHitBits`) until the bus is on time; `hud`'s overlay also calls `GradeDrawLateBlink` |
| `handleBump` | `NAOMI_CHANGE_BUMP_COOLDOWN` | A pedestrian near miss counts only once the collision cooldown has run out, and arms the cooldowns (DC: every frame, and it locks collision penalties out) |
| `gradeIntersection`, `gradeFrame` | `NAOMI_CHANGE_NO_BLOCKING_PENALTIES` | No `INSTR_BLOCK_INTERSECTION`: neither the stale-signal check nor the 60 s idle start (`hasMoved_0x5c` is set every frame) |
| `gradeFrame` | `NAOMI_CHANGE_ANNOUNCE_RULE_ALWAYS` | A missed announcement is docked in practice drills too (DC: only with rule bit 0) |
| `gradeFrame` | `NAOMI_CHANGE_ARCADE_BUS_CONTROLS` | Full throttle is `io`'s pedal axis (`IoGetAxis_8c024c26(1)`) at 0xfa or more (DC: the pad's R at 0xff) |
| `gradeFrame` | `NAOMI_CHANGE_SEGMENT_REFUND_SETTING` | The instruction bonus is `io`'s `IoGetSegmentRefund_8c0249b8()` (DC 20) |
| `knockBackPlayer`, `gradeFrame`, `runPhaseTask` | `NAOMI_CHANGE_CABINET_VIB_PLAYER` | Collisions and wall hits play `io`'s patterns 3/4/5, hard braking 2 (DC `VibStart(4/5/6)`, `VibStart(3)`) |
| `driveMsgDraw` | `NAOMI_CHANGE_RUN_PASSED_SPRITE` | A passed run draws the common sprite 2 at (160, 160) (DC: the mark sheet's 0x78 at the origin) |
| `driveMsgDraw` | `NAOMI_CHANGE_DRIVE_MSG_QUAD_ATTR` | The banners' quad texture attribute is 0x0a8f (DC 0x0a8d) |
| `runPhaseTask`, `onFadeStopEnded`, `driveEndFadeTask` | `NAOMI_CHANGE_ARCADE_RUN_END_SCREEN` | Running out of points in phase 2 sets `FADE_NO_CALLBACK` (in phase 3 it stores no callback, repeating phase 2's stores), a stop ends in `onFadeStopEnded` in every play mode (no practice or failed-run callbacks; `onFadeRunFailed` is gone), and phase 4 uninstalls the task and, with no callback, shows `ResultsShowRunEndScreen`; the drive end fade shows it too (DC: passed-run results or the course menu), and a passed run outside game mode 0 goes to `title`'s `TitleShowStopMap_8c02ad5c(2)`. `runPhaseTask` also holds a dead laneB store, a shim for an unknown reference (`naomi_decisions.md`, Taken 55) |
| `runPhaseTask` | `NAOMI_CHANGE_NO_PAD_VIB_PORT` | The vibration stop is unconditional (an empty `if` on the port is left) |
| `gradeOffCourseSevere`, `runPhaseTask`, `GradeRestoreReline`, `saveReline`, `onFadeReline` | `NAOMI_CHANGE_RELINE_BUS` | New: running fully off course relines the bus: phase 6 fades out, phase 7 sets `var_relining` and `onFadeReline` saves the drive mark, stop phase and announcement state (`RelineSave`, B last), tears the drive down and re-enters it; `GameEnterDrive` restores them (`GradeRestoreReline`). Relining to the first stop (99) costs another 30 |
| `globals` | `NAOMI_CHANGE_RELINE_BUS`, `NAOMI_CHANGE_ATTRACT_GUIDE`, `NAOMI_CHANGE_SEGMENT_START_CARDS`/`NAOMI_CHANGE_HUD_OVERLAY` | B gains, last, `var_relining`, `var_creditInfo_8c1d8d20` (108 bytes, libam's `NLA_CREDIT_INFO`) and `var_8c1d8d8c` |

## Rev A flags in NAOMI

| Flag | Function | NAOMI |
|---|---|---|
| `REV_A_FIX_ROUTE_LOAD_STALE_POINTERS` | `RouteInstallLoad`, `RouteInstallUnusedLoad` | **Rev A**: both installs (`route`'s 8C026624 and 8C0269DC) clear `var_routeModelIndexes` and `var_viewParams` |
| `REV_A_FIX_VMU_RUN_REPORT_GAME_MODE` | `SystemMenuWriteToVmu` | **Rev A**: exact at 8C02D4A0 (original: 221 bytes differ) |
| `REV_A_CHANGE_FAR_MIRROR_NIGHT_LIGHT` | `drawMirror` | **Rev A**: `BusDrawUpdateModels` exact at 8C03EF04, 0x358 bytes (original 0x2E4) |
| `REV_A_FIX_HUD_MARK_TIMER_INIT` | `HudSpawnTask` | **Rev A**: the extra `mov.l @(pc),r2` for `var_hudMark+8` is present (8C0364E8), rest identical bar PC displacements |
| `REV_A_FIX_MIRROR_ODD_LANE` | `BusInputUpdate` | **Rev A**: 0x4B6 bytes at 8C03B362 (original 0x49A); two `mov #0/#1,r4` immediates differ, so it is not byte-identical |
| `REV_A_CHANGE_LANE_STRADDLE_RULE` | `gradeLaneUse` | **Rev A**: NAOMI's `grading` builds from the C with it |
| `REV_A_FIX_FAILED_RUN_DAY_GAME_MODE` | `onFadeRunFailed` | none: NAOMI's `grading` has no `onFadeRunFailed` (`NAOMI_CHANGE_ARCADE_RUN_END_SCREEN`) |
| `REV_A_CHANGE_GAME_INIT_SKIP_UNUSED_VARS` | `GameInit` | **Rev A**: NAOMI's `game` builds from the C with it (no stores to `var_8c226434`/`var_8c226438`) |
| `REV_A_FIX_START_STOP_INDEX_RESET` | `GameStartSelectedCourse` | **Rev A**: identical to Rev A's but for addresses |
| `REV_A_CHANGE_SAVE_DAYS_CLAMP` | `FileSelectIsSaveValid` | **Rev A**: identical to Rev A (0x62 bytes at 8C0315D0, two PC displacements differ); original is 0x5E |
| `REV_A_FIX_STOP_SETUP_SEGMENT_REREAD` | `StopSetup` | **Rev A**: NAOMI's `stop` builds from the C with it (`StopSetup` rereads the segment table before the extra picks) |
| `REV_A_CHANGE_TRAFFIC_PITCH_SPEED_LIMIT` | `BusDrawPlaceEntity` | **Rev A**: exact at 8C03F25C |
| `REV_A_CHANGE_TRIAL_VERSION_DIALOG` | `course_menu` data | **Rev A**: both trial-version lines are in NAOMI's C (8C054B44, 8C054B84), absent from the original |

Twelve of the thirteen are Rev A; none is the original form; the
thirteenth's function is not in NAOMI. The shared units build with `VERSION_NAOMI`, whose flag
defaults are Rev A's; of them only `system_menu` and `bus_draw` have flags.
