#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Build and package the Peanuts Native guest module and its window patch."""
import argparse
import os
from pathlib import Path
import struct
import subprocess
from zipfile import ZIP_DEFLATED, ZipFile, ZipInfo


ROOT = Path(__file__).resolve().parent
TITLE_ID = "0100B04011742000"
BUILD_ID = "C9A3DD7702075ECD90101F45553895822804D38F"
ARCHIVE = "MHRise-16.0.2-Peanuts-Nova-4x3-Layout-Test-r2.zip"
NSO_HEADER_SIZE = 0x100

WINDOW_CHANGES = (
    (0x6B0F8B8, 3, 960),
    (0x6B0FA84, 2, 1440),
    (0x6BC9F10, 24, 960),
    (0x6BC9E4C, 22, 1440),
)


def tool(root, path):
    candidate = root / path
    if os.name == "nt":
        candidate = candidate.with_suffix(".exe")
    if not candidate.is_file():
        raise SystemExit(f"Missing devkitPro tool: {candidate}")
    return candidate


def build_module(devkitpro):
    gcc = tool(devkitpro, "devkitA64/bin/aarch64-none-elf-gcc")
    elf2nso = tool(devkitpro, "tools/bin/elf2nso")
    (ROOT / "out").mkdir(exist_ok=True)
    flags = ["-Os", "-fPIC", "-ffixed-x18", "-fvisibility=hidden", "-fno-stack-protector",
             "-ffreestanding", "-fno-asynchronous-unwind-tables", "-mno-outline-atomics",
             "-Wall", "-Wextra", "-Werror"]
    objects = []
    for source in ("module.S", "layout.c", "original.S"):
        output = "out/" + Path(source).stem + ".o"
        subprocess.run([gcc, *flags, "-c", source, "-o", output], cwd=ROOT, check=True)
        objects.append(output)
    subprocess.run(
        [gcc, "-shared", "-nostdlib",
         "-Wl,-T,module.ld,-init,mod_init,--no-undefined,--build-id=sha1,--hash-style=sysv",
         *objects, "-o", "out/layout.elf"],
        cwd=ROOT, check=True,
    )
    subprocess.run([elf2nso, "out/layout.elf", "out/subsdk9"], cwd=ROOT, check=True)
    return (ROOT / "out/subsdk9").read_bytes()


def window_patch():
    patch = bytearray(b"IPS32")
    for address, register, size in WINDOW_CHANGES:
        instruction = 0x52800000 | (size << 5) | register  # movz wN, #size
        patch += struct.pack(">IH", address + NSO_HEADER_SIZE, 4)
        patch += struct.pack("<I", instruction)
    patch += b"EEOF"
    return bytes(patch)


def write_archive(module):
    path = ROOT / "dist" / ARCHIVE
    path.parent.mkdir(exist_ok=True)
    entries = {
        f"atmosphere/exefs_patches/Nova 4x3/{BUILD_ID}.ips": window_patch(),
        f"atmosphere/contents/{TITLE_ID}/exefs/subsdk9": module,
        "README.md": (ROOT / "README.md").read_bytes(),
        "LICENSE": (ROOT / "LICENSE").read_bytes(),
    }
    with ZipFile(path, "w") as archive:
        for name, data in entries.items():
            member = ZipInfo(name)
            member.external_attr = 0o100644 << 16
            archive.writestr(member, data, compress_type=ZIP_DEFLATED, compresslevel=9)
    return path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--devkitpro", type=Path, default=os.environ.get("DEVKITPRO"))
    args = parser.parse_args()
    if args.devkitpro is None:
        parser.error("Set DEVKITPRO or pass --devkitpro")
    module = build_module(args.devkitpro.resolve())
    print(write_archive(module))


if __name__ == "__main__":
    main()
