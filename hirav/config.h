/* hirav/config.h -- libFLAC's configuration for Hira-V (flac.lib, software/lib/flac; docs/FLAC.md) and for the host
 * tests that compile the same sources (emu/hosttests/flac_test.cpp). Only src/libFLAC is built: the BSD-3-Clause
 * library, never the GPL tools (src/flac, src/metaflac) of this repository. No Ogg (Hira-V's ogg.lib carries FLAC in
 * Ogg), no threads, no intrinsics (libFLAC has none for RISC-V), no file I/O used (flac.lib feeds it memory). */
#ifndef HIRAV_FLAC_CONFIG_H
#define HIRAV_FLAC_CONFIG_H
#define CPU_IS_BIG_ENDIAN 0
#define CPU_IS_LITTLE_ENDIAN 1
#if defined(__riscv_xlen) && __riscv_xlen == 32
#define ENABLE_64_BIT_WORDS 0
#else
#define ENABLE_64_BIT_WORDS 1
#endif
#define OGG_FOUND 0
#define FLAC__HAS_OGG 0
#define FLAC__HAS_X86INTRIN 0
#define FLAC__HAS_NEONINTRIN 0
#define FLAC__HAS_A64NEONINTRIN 0
#define FLAC__NO_ASM 1
#define HAVE_BSWAP16 1
#define HAVE_BSWAP32 1
#define HAVE_LROUND 1
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define HAVE_INTTYPES_H 1
#define HAVE_FSEEKO 1
#define PACKAGE_VERSION "1.5.0"
#define FLAC__NO_DLL 1
#endif
