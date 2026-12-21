#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# (YELL) The listening-test archive for the FM-1 (docs/PRUEBAS-DE-OIDO.md): songs 1..4 of LIBRARY, one per YELL kit
# (SYNTH POP, ELECTROPUNK, POST PUNK, EBM FACTORY), sections A BASE, B FULL, C KIT, D BASS; songs 5..8 empty. The settings
# and the user presets come from the owner's own backup (BASE), so the restore keeps them as they were in it.
# A restore replaces everything on the FM-1: make a fresh backup first and restore it after the tests.
#
#   python3 tools/kit_test_backup.py BASE.json OUT_DIR
#   python3 tools/kit_test_backup.py --vacio BASE.json OUT_DIR    (an empty FM-1: YELL-proyecto-vacio.json, see below)
#   python3 tools/kit_test_backup.py --presets BASE.json OUT_DIR  (YELL 0.0.4's presets: YELL-pruebas-presets.json, songs 1
#                                                                  GORE and 2 WIND, see tests/kit_test_backup.c build_p)
#
# Writes OUT_DIR/YELL-pruebas-kits.json (restore it with the web editor: BACKUP > RESTORE) and OUT_DIR/wav/ (each
# section played by the firmware's code on the PC, 4 bars). Builds tests/kit_test_backup.c, which makes the sections
# with the firmware's own code and checks them through the editor's restore into a simulated flash.
# --vacio: every song empty, the current music what NEW PROJECT leaves (YELL's power-on sounds, no notes), the settings
# and user presets of BASE kept: to start the FM-1 again from nothing.
import base64
import datetime
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
IDS = list(range(0, 11)) + list(range(40, 72))        # editor_backup.c ED_BK_IDS (8 songs)
BASE_KEEP = (1, 6, 7, 8, 9)                            # settings, user presets, FM6 patches


def main():
    args = sys.argv[1:]
    empty = "--vacio" in args
    presets = "--presets" in args
    args = [a for a in args if a not in ("--vacio", "--presets")]
    if len(args) != 2:
        sys.exit("usage: kit_test_backup.py [--vacio | --presets] BASE.json OUT_DIR")
    base_path, out = args
    base = json.load(open(base_path))
    if base.get("format") != "felucca-backup" or base.get("version") != 1:
        sys.exit("%s is not a backup of the editor" % base_path)
    src = open(os.path.join(ROOT, "firmware/src/felucca.c")).read()
    ver = re.search(r'#define FELUCCA_VERSION "([^"]+)"', src).group(1)
    gen = os.path.join(ROOT, "build/gen")
    if not os.path.isdir(gen):
        sys.path.insert(0, os.path.join(ROOT, "tools"))
        import build
        build.generate()
    with tempfile.TemporaryDirectory() as tmp:
        bdir = os.path.join(tmp, "base")
        os.makedirs(bdir)
        for o in base["objects"]:
            if o["id"] in BASE_KEEP and o["size"]:
                data = base64.b64decode(o["data"])
                if len(data) != o["size"] or zlib.crc32(data) != o["crc"]:
                    sys.exit("object %d of the base fails its checksum" % o["id"])
                open(os.path.join(bdir, "%d.bin" % o["id"]), "wb").write(data)
        exe = os.path.join(tmp, "kit_test_backup")
        subprocess.run(["cc", "-O2", "-w", "-Wno-error=implicit-function-declaration", "-I" + gen,
                        "-I" + os.path.join(ROOT, "firmware/src"), "-I" + os.path.join(ROOT, "tests"), "-o", exe,
                        os.path.join(ROOT, "tests/kit_test_backup.c"), "-lm"], check=True)
        gdir = os.path.join(tmp, "out")
        run = subprocess.run([exe, bdir, gdir] + (["empty"] if empty else ["presets"] if presets else []),
                             capture_output=True, text=True)
        print(run.stdout, end="")
        if run.returncode:
            sys.exit(run.stderr or "the sections failed their checks")
        objects = []
        for i in IDS:
            data = open(os.path.join(gdir, "obj", "%d.bin" % i), "rb").read()
            objects.append({"id": i, "size": len(data), "crc": zlib.crc32(data),
                            "data": base64.b64encode(data).decode("ascii")})
        os.makedirs(out, exist_ok=True)
        archive = {"format": "felucca-backup", "version": 1, "firmware": "JIANT " + ver,
                   "created": datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%dT%H:%M:%S.000Z"),
                   "objects": objects}
        path = os.path.join(out, "YELL-proyecto-vacio.json" if empty else
                            "YELL-pruebas-presets.json" if presets else "YELL-pruebas-kits.json")
        json.dump(archive, open(path, "w"), separators=(",", ":"))
        if empty:
            print("wrote", path)
            return
        wav = os.path.join(out, "wav")
        shutil.rmtree(wav, ignore_errors=True)
        shutil.copytree(os.path.join(gdir, "wav"), wav)
    print("wrote", path, "and", wav)


if __name__ == "__main__":
    main()
