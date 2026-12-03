#!/usr/bin/env python3
"""Build the test objects the run needs and run the suite.

Usage: run_tests.py [--version naomi] [sh4objtest suite options] [test file or dir]
--parallel defaults to 2 workers; pass --workers=N for more (the full suites before landing: 4).
"""
import argparse
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build"
SUITES = {"orig": "tests.php", "naomi": "naomi/tests.php"}


def lock(f):
    """Block until we hold an exclusive lock on f; released when f closes."""
    if os.name == "nt":
        import msvcrt
        while True:
            try:
                msvcrt.locking(f.fileno(), msvcrt.LK_LOCK, 1)
                return
            except OSError:  # LK_LOCK gives up after ~10s
                pass
    else:
        import fcntl
        fcntl.flock(f, fcntl.LOCK_EX)


def main():
    parser = argparse.ArgumentParser(add_help=False)
    parser.add_argument("--version", choices=SUITES, default="orig")
    args, rest = parser.parse_known_args()
    # Other projects' agents share this machine: --parallel alone gets 2 workers.
    if ("-p" in rest or "--parallel" in rest) and not any(r.startswith("--workers") for r in rest):
        rest.append("--workers=2")

    tools = os.pathsep.join([str(BUILD / "tools"), os.environ.get("PATH", "")])
    sh4objtest = shutil.which("sh4objtest", path=tools)
    if not sh4objtest:
        sys.exit("sh4objtest not found; run scripts/install_tools.py")

    # --list names the objects the selected tests run against: only those get built.
    suite_file = ROOT / SUITES[args.version]
    listed = subprocess.run([sh4objtest, "suite", "-s", suite_file, *rest, "--list", "--format=json"],
                            stdout=subprocess.PIPE, text=True)
    if listed.returncode:
        print(listed.stdout, end="", file=sys.stderr)
        sys.exit(listed.returncode)
    objects = sorted({item["objectFile"] for item in json.loads(listed.stdout)})

    BUILD.mkdir(exist_ok=True)
    # Two concurrent runs would rebuild an object while the other reads it.
    with open(BUILD / ".test.lock", "a") as f:
        lock(f)
        build = subprocess.run([sys.executable, ROOT / "build.py", "test", "--version", args.version, *objects])
        if build.returncode:
            sys.exit(build.returncode)
        suite = subprocess.run([sh4objtest, "suite", "-s", suite_file, *rest])
    if suite.returncode:
        # A test file whose worker dies (PHP fatal) is left out of the
        # summary, which can still read "N passed"; only the status tells.
        print(f"FAIL: sh4objtest exited with status {suite.returncode}", file=sys.stderr)
    sys.exit(suite.returncode)


if __name__ == "__main__":
    main()
