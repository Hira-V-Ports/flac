# hirav/sources.mk -- the libFLAC sources flac.lib is built from (software/Makefile's FLAC section, and the host tests
# in emu/Makefile): src/libFLAC only (BSD-3-Clause). Not: the metadata editing interfaces (metadata_*.c: files on
# disk), the Ogg aspect (ogg_*.c), the x86 and ARM intrinsics. LIBFLAC: this directory, as the includer names it.
FLAC_LIB_SRCS := src/libFLAC/bitmath.c src/libFLAC/bitreader.c src/libFLAC/bitwriter.c src/libFLAC/cpu.c src/libFLAC/crc.c \
                 src/libFLAC/fixed.c src/libFLAC/float.c src/libFLAC/format.c src/libFLAC/lpc.c src/libFLAC/md5.c \
                 src/libFLAC/memory.c src/libFLAC/stream_decoder.c src/libFLAC/stream_encoder.c \
                 src/libFLAC/stream_encoder_framing.c src/libFLAC/window.c
FLAC_LIB_INC  = -I$(LIBFLAC)/hirav -I$(LIBFLAC)/include -I$(LIBFLAC)/src/libFLAC/include
FLAC_LIB_DEFS := -DHAVE_CONFIG_H -DNDEBUG
