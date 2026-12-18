# GNU Make / NMAKE. Override PYTHON=python3 on Unix.
PYTHON=python

all: web linux windows test

rom:
	$(PYTHON) tools/compile.py

web:
	$(PYTHON) tools/build.py web

linux:
	$(PYTHON) tools/build.py linux

windows:
	$(PYTHON) tools/build.py windows

test: web
	$(PYTHON) tests/run.py

desktop: rom
	cc -std=c11 -O2 -Icore -Idist platform/sdl.c core/vm.c -o dist/abyss-sdl `sdl2-config --cflags --libs`

