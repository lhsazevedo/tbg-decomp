# Disc data files

Some of the disc's data files were C, compiled with SHC and linked at address
0, so their pointers are file offsets the game relocates on load (e.g.
`relocateMessageText_8c02a9fc` for the `*_TEXT.DAT` files). Their sources live
in `data/<DIR>/<file>.c` and include the game header that owns their types.

`./build.py` builds each into `build/output/disc/<folder>/<FILE>`, for every
disc folder holding a copy:

- `shc -code=asm` with `build/shc_data.sub`: the game's flags, but
  `-string=data` (`-string=const` pools identical literals, which the
  originals don't).
- An `.ALIGN 4` before every label and before `.END`: the originals
  4-align every object, and their size. SHC's `.RES` padding is dropped,
  as it is sized for its own packing.
- `asmsh`, then `lnk` with `build/lnk_data.sub`: section D at 0.
- `elf2bin -s 0`.
- For an `NJIN` entry (what the game loads with `AsqRequestNj_8c011492`:
  the course's attr, atari, line and `*_X` grids), the image framed as a
  Ninja chunk: `NJIN`, its size, the image, then `POF0`, its size and the
  offsets of the image's pointers (the SDK's `libusers.pdf`, App. C). The
  offsets are the object's internal relocations, read with
  `sh4objtest inspect`.

`scripts/check_disc_data.sh` compares the outputs byte for byte with the disc
at `$TBG_DISC_ROOT`, from the environment or `.env` (skipped when unset);
`scripts/build_gdi.sh` copies them over the disc root.

## Adding a file

1. Generate its C from the disc file with a throwaway script (never by hand):
   `extern` declarations for every array, then the pointer tables, then the
   arrays, in file order, with any terminators written out. Text stays raw
   Shift-JIS. A file indexed by word offsets rather than pointers (the
   sprite `*.DAT`s) is one struct, its indexes written as
   `offsetof(struct ending, g0) / 4`. A slot with no list (MARK.DAT) is an
   `int blankN[4]` member of -1s. A type ending in a variable-length
   array has a macro taking its length, e.g. `DAT_BLOB(n)` for the `*.BAD`s.
2. Add it to `DATA_FILES` in `build.py` with its disc name, folders and
   format (`RAW` or `NJIN`), one entry per name if the disc has it under several (one source per
   distinct content, named after all of them, e.g. `o_op_mac_signal`).
   Its `data/` folder is that of its disc folders: `SYSTEM`, `COMMON` (all
   six `*_COMMON`), or a route's pair (`S_COMMON` for `SD_`/`SN_COMMON`).
3. Run `scripts/check_disc_data.sh`.
