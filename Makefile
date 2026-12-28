# Makefile for madbomber

# by Bill Kendrick
# bill@newbreedsoftware.com
# https://www.newbreedsoftware.com/madbomber/

# October 25, 1999 - December 28, 2026


VER_VERSION=0.3.0
VER_DATE=$(shell date +"%Y.%m.%d")


# User-definable stuff:

BIN_PREFIX=/usr/local/bin/
DATA_PREFIX=/usr/local/share/madbomber/


# Defaults for Linux:

TARGET=madbomber
TARGET_DEF=LINUX
SDL_CFLAGS := $(shell pkg-config sdl3 --cflags)
SDL_LDFLAGS := $(shell pkg-config sdl3 --libs)


# Sound-related definitions:

MIXER=-lSDL3_mixer
IMAGE=-lSDL3_image
NOSOUNDFLAG=__SOUND


# Stuff we pass to the compiler:

CFLAGS=-Wall $(SDL_CFLAGS) \
	-DDATA_PREFIX=\"$(DATA_PREFIX)\" -D$(NOSOUNDFLAG) -D$(TARGET_DEF) \
	-DVER_VERSION=\"$(VER_VERSION)\" \
	-DVER_DATE=\"$(VER_DATE)\"

SDL_LIB=$(MIXER) $(IMAGE) $(SDL_LDFLAGS)


# Make commands:

.PHONY: all
all:	$(TARGET)

.PHONY: install
install:
	mkdir -p $(DATA_PREFIX)
	cp -r data/* $(DATA_PREFIX)
	chmod -R a+rX,g-w,o-w $(DATA_PREFIX)
	cp madbomber $(BIN_PREFIX)
	chmod a+rx,g-w,o-w $(BIN_PREFIX)/madbomber

.PHONY: nosound
nosound:
	make $(TARGET) MIXER= NOSOUNDFLAG=NOSOUND

# FIXME: Update for SDL3, if it's even still useful!?
.PHONY: win32
win32:
	make TARGET_DEF=WIN32 TARGET=madbomber.exe \
		DATA_PREFIX=data/ IMAGE="-lSDL_image -lpng -lz"
	cp /usr/local/cross-tools/i386-mingw32/lib/SDL*.dll .
	chmod 644 SDL*.dll

.PHONY: clean
clean:
	-rm madbomber madbomber.exe
	-rm *.o
	-rm SDL*.dll

.PHONY: releaseclean
releaseclean:
	rm -r build/madbomber-$(VER_VERSION)

.PHONY: releasedir
releasedir: build/madbomber-$(VER_VERSION)

build/madbomber-$(VER_VERSION):
	mkdir -p build/madbomber-$(VER_VERSION)
	@find . -follow \
	     \( -wholename '*/.git' -o -name .gitignore -o -name 'madbomber.o' -o -name 'build' -o -name '*~' \) \
	     -prune -o -type f -exec cp --parents -vdp \{\} build/madbomber-$(VER_VERSION)/ \;

.PHONY: release
release:        releasedir
	cd build ; tar -czf madbomber-$(VER_VERSION).tar.gz madbomber-$(VER_VERSION)


# Main executable:

$(TARGET):	madbomber.o
	$(CC) $(CFLAGS) madbomber.o -o $(TARGET) $(SDL_LIB) -lm


# Main object:

madbomber.o:	madbomber.c
