# Thin wrapper over build.sh (see docs/BUILD.md).
#   make            build and check the ROM SHA-1 (= ./build.sh)
#   make clean      remove everything the build writes
#   make progress   build, then the objdiff progress report
.PHONY: all clean progress

all:
	./build.sh

clean:
	rm -rf asm build build.ninja objdiff.json .ninja_log .ninja_deps

progress: all
	.venv/bin/ninja progress
