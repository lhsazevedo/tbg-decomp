# Disc data files

Some of the disc's data files were C, compiled with SHC and linked at address
0, so their pointers are file offsets the game relocates on load (e.g.
`relocateMessageText_8c02a9fc` for the `*_TEXT.DAT` files). Their sources live
in `data/<DIR>/<file>.c` and include the game header that owns their types.

`./build.py` builds each into `build/output/disc/<folder>/<FILE>`, for every
disc folder holding a copy:

- `shc` with `build/shc_data.sub`: the game's flags, but `-string=data`
  (`-string=const` pools identical literals, which the originals don't).
- `lnk` with `build/lnk_data.sub`: section D at 0.
- `elf2bin -s 0`, then zero-padded to a multiple of 4 bytes, as every disc
  file is.

`scripts/check_disc_data.sh` compares the outputs byte for byte with the disc
at `$TBG_DISC_ROOT` (skipped when unset); `scripts/build_gdi.sh` copies them
over the disc root.

## Adding a file

1. Generate its C from the disc file with a throwaway script (never by hand):
   `extern` declarations for every array, then the pointer tables, then the
   arrays, in file order, with any terminators written out. Text stays raw
   Shift-JIS. A file indexed by word offsets rather than pointers (the
   sprite `*.DAT`s) is one struct, its indexes written as
   `offsetof(struct ending, g0) / 4`. A slot with no list (MARK.DAT) is an
   `int blankN[4]` member of -1s.
2. Add it to `DATA_FILES` in `build.py` with its disc name and folders.
3. Run `scripts/check_disc_data.sh`.
