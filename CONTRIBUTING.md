# Contributing

The rules for changes are in [`AGENTS.md`](AGENTS.md); they apply to people and coding agents
alike. The compiler facts the code relies on are in [`docs/MATCHING.md`](docs/MATCHING.md), and
every function name with its evidence is in
[`docs/FUNCTION_NAMES.md`](docs/FUNCTION_NAMES.md).

## Setup

Linux or WSL2, in a path without spaces. Debian/Ubuntu:

```sh
sudo dpkg --add-architecture i386 && sudo apt update
sudo apt install -y libc6:i386 libstdc++6:i386 build-essential flex bison curl git \
    python3-venv binutils-mips-linux-gnu clang uncrustify
mkdir -p baserom
cp "/path/to/Eternal Ring.iso" baserom/er_us.iso    # your own disc image; never committed
./build.sh
```

The first `./build.sh` runs `tools/setup.sh` (the Python venv with clang-format 21.1.8, the
period compilers, ld 2.10) and extracts the ELF from the disc. In an older checkout, pick up new
Python requirements with `.venv/bin/pip install -r tools/requirements.txt`. `clang` (any recent
release; the floors were set with 21.1.8) is used by `tools/lint.py`, `uncrustify` by
`tools/format.py`.

## Before every commit

```sh
FORMAT_UNCRUSTIFY=1 .venv/bin/python tools/format.py   # the uncrustify pass is part of the style
./build.sh                                             # ends with "build/er.rom: OK (matches retail)"
.venv/bin/python tools/lint.py                         # ends with "LINT OK"
```

Rename a function with `tools/rename.py OLD NEW --certainty N --evidence "..."`. To have
`git blame` skip the commit that formatted the whole tree:
`git config blame.ignoreRevsFile .git-blame-ignore-revs`.
