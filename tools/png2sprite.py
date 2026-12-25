#!/usr/bin/env python3

# Converts a PNG to a C byte list holding an uncompressed 32-bit sprite file, laid out like
# the files in the ROM's main filesystem: size, compression type (0 = none), sprite data.
# usage: png2sprite.py in.png out.inc.c

import struct
import sys

import png

MAX_SIZE = 0x8000  # size of titleBanner in src/title_banner.c


def main():
    width, height, rows, _ = png.Reader(filename=sys.argv[1]).asRGBA8()
    pixels = b"".join(bytes(row) for row in rows)

    # header: frame table, animation table, pixels, palette, then counts and format
    data_offset = 0x2C
    end = data_offset + len(pixels)
    sprite = struct.pack(">4I", 0x20, data_offset, data_offset, end)
    sprite += struct.pack(">5H", 1, 0, width, height, 32)
    sprite += bytes(6)
    # frame: pixel offset, size, center
    sprite += struct.pack(">I4H", data_offset, width, height, width // 2, height // 2)
    sprite += pixels

    out = struct.pack(">2I", len(sprite), 0) + sprite
    if len(out) > MAX_SIZE:
        sys.exit(f"{sys.argv[1]}: {width}x{height} is too big, the limit is {(MAX_SIZE - 8 - data_offset) // 4} pixels")

    with open(sys.argv[2], "w") as f:
        for i in range(0, len(out), 16):
            f.write("".join(f"0x{b:02X}, " for b in out[i:i + 16]).rstrip() + "\n")


if __name__ == "__main__":
    main()
