# libFLAC for Hira-V

Upstream FLAC **1.5.0** (tag `1.5.0`, https://github.com/xiph/flac), as Hira-V's `flac.lib` carries it: libFLAC, the
reference FLAC decoder and encoder. Only libFLAC is built, which is under Xiph.Org's BSD-3-Clause licence
(`COPYING.Xiph`). Hira-V's own glue (`software/lib/flac/`, MPL-2.0) and build rules (`software/lib/flac/build.cfg`,
and the host tests' `emu/Makefile`) are in the Hira-V tree; nothing here builds on its own. Documentation:
`docs/FLAC.md` in the Hira-V tree.

| | |
|---|---|
| Upstream | https://github.com/xiph/flac |
| Version | **FLAC 1.5.0** (tag `1.5.0`, commit `1507800d`); this branch `hirav` on top |
| Licence | libFLAC: BSD-3-Clause (`COPYING.Xiph`) |

## What is built

`hirav/sources.mk` lists what Hira-V compiles: fifteen files of `src/libFLAC` (the stream decoder and encoder, the
bit reader and writer, LPC, CRC, MD5, windows, format), with `hirav/config.h` in place of what CMake or `configure`
would write.

Not built: the command-line tools `flac` and `metaflac` and the other programs and helper libraries, which upstream
licenses under the GPL or LGPL (`COPYING.GPL`, `COPYING.LGPL`); the documentation, under the GNU FDL (`COPYING.FDL`);
libFLAC++; and, of libFLAC itself, the metadata editing interfaces (`metadata_*.c`, which work on files on disk), the
Ogg FLAC layer (`ogg_*.c`: Hira-V's ogg.lib carries FLAC in Ogg), and the x86 and ARM intrinsics.

`hirav/config.h`: little-endian, 64-bit words on RV64 and 32-bit on RV32, no Ogg, no intrinsics or assembly (libFLAC
has none for RISC-V), no threads, version string `1.5.0`. flac.lib feeds libFLAC from memory, so none of its file
I/O is used. On RV32, Hira-V's build compiles libFLAC's C with `int32_t` as `int` (newlib's riscv32 `int32_t` is
`long`, and libFLAC passes `int *` as `FLAC__int32 *`).

## What `hirav` changes

A Hira-V library is one copy of code and data shared by every process, so it may have nothing writable. libFLAC's
three writable globals are made `const`; everything else libFLAC keeps is in the caller's objects. Each change is
marked `hirav:`.

| File | Change |
|---|---|
| `include/FLAC/format.h`, `src/libFLAC/format.c` | `FLAC__VERSION_STRING` and `FLAC__VENDOR_STRING` are `const char *const` (were `const char *`) |
| `include/FLAC/export.h`, `src/libFLAC/stream_decoder.c` | `FLAC_API_SUPPORTS_OGG_FLAC` is `const int` (was `int`) |
| `hirav/config.h`, `hirav/sources.mk` | new: the configuration and the source list (above) |

Nothing else of upstream's is changed.

## What it provides

**flac.lib** (Hira-V's `software/lib/flac/`): decode and encode FLAC a frame at a time from memory, and the MD5 of
what was decoded. It exports only its own interface (`flac.hpp`); libFLAC's symbols stay inside it. Native `.flac`
files are read and written by a separate library of Hira-V's own, `flacfile.lib`, which does not use libFLAC.
Programs on top: `FLAC-Codec.app` (FLAC decode and encode nodes for the stream graph) and `flactool.app` (a command-line
tool: information, MD5 check, WAV in and out, benchmarks, a conformance run over a folder).

## Tested

- **Host tests** (Hira-V's `emu/hosttests/flac_test.cpp`, `flac_codec_test.cpp`): the IETF CELLAR working group's
  FLAC decoder test files, all 64 `subset` files decoded identically to libFLAC's own file decoder with every MD5
  exact; round trips over 1 to 8 channels, 8 to 32 bits, 8 to 192 kHz and several compression levels and block
  sizes, every sample back; damaged and cut frames. Deliberate faults (mutants) each make the tests fail.
- **The K3** (Hira-V 0.5): `flactool` over the `subset` files, 64 of 64 MD5-exact, at about 61x real time over the
  set; CD audio decodes at about 210x real time, and encodes at 245x (level 0), 37x (level 5) and 8.9x (level 8).
  Files it encoded read back identically.
- Other machines (the Tang, the Pioneer, the VisionFive 2, the Blackhole, QEMU): not yet recorded. flac.lib is built
  for every machine.

## Licence

libFLAC is under the BSD-3-Clause licence in `COPYING.Xiph`. Hira-V's glue in the Hira-V tree is under the Mozilla
Public License 2.0. Hira-V's own files here (`hirav/`, `port.cfg`, `LICENSE.txt` and this file) are under the Mozilla Public License 2.0
too; `LICENSE.txt` says which licence covers which part of this repository.
