# Q3ARailgun

A port of the **Quake III Arena** GPL source code to a modern, cross-platform build:
**CMake + SDL2 + OpenGL**, running on **Linux, macOS and Windows** from a single codebase.

This is a fan project built on top of id Software's 2005 GPL source release. It is not
affiliated with or endorsed by id Software, ZeniMax or Bethesda.

## Features

- **CMake build** replacing the original Visual Studio / Cons / Makefile builds.
- **SDL2 backend** (`src/sdl/`) for the window, OpenGL context, keyboard/mouse input and
  audio, replacing the original GLX/OSS (Linux) and Win32/DirectX code.
- **64-bit builds** on all three platforms.
- **Windows**: built with MinGW-w64, reusing the original `src/win32/` platform layer
  (startup, console, networking) on top of the SDL2 backend. Fullscreen uses a
  borderless window at the desktop resolution, so the display mode is never changed,
  and the game is DPI-aware.
- Game modules (`qagame`, `cgame`, `ui`) are built as native shared libraries. The
  engine also runs the original QVMs from the game data with the bytecode interpreter
  (the x86 JIT is disabled: `NO_VM_COMPILED`).

## Requirements

You need the original **Quake III Arena game data** (`baseq3/pak0.pk3` ... `pak8.pk3`),
e.g. from a retail or Steam copy of the game. The game data is **not** covered by the
GPL and is not included in this repository.

Build dependencies:

- CMake 3.16+
- A C compiler (GCC or Clang)
- SDL2 development files
- OpenGL

## Building

### Linux

```bash
# Debian/Ubuntu
sudo apt install build-essential cmake libsdl2-dev libgl1-mesa-dev

cmake -S . -B build
cmake --build build
```

### macOS

```bash
brew install cmake sdl2

cmake -S . -B build
cmake --build build
```

### Windows (MSYS2 / MinGW-w64)

From the **MSYS2 MinGW64** shell:

```bash
pacman -S --needed mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake \
                   mingw-w64-x86_64-ninja mingw-w64-x86_64-SDL2

cmake -S . -B build -G Ninja
cmake --build build
```

`SDL2.dll` is copied next to the executable automatically.

## Running

The binaries are written to `build/src/`:

| File | Description |
|---|---|
| `Q3ARailgun` / `Q3ARailgun.exe` | The engine (client + server) |
| `qagamex86_64` | Game logic module |
| `cgamex86_64` | Client game module |
| `uix86_64` | User interface module |

Put your `baseq3` folder next to the executable and start it:

```bash
cd build/src
./Q3ARailgun
```

Alternatively, point the engine at an existing installation:

```bash
./Q3ARailgun +set fs_cdpath /path/to/quake3
```

Useful cvars: `r_fullscreen 0|1`, `r_mode` (windowed resolution),
`in_mouse 0|1`.

## Project layout

```
src/
├── botlib/     bot AI library
├── cgame/      client game module
├── client/     client engine (input, sound, cinematics, screen)
├── game/       server game module (game logic, bot AI glue)
├── jpeg-6/     IJG JPEG library
├── q3_ui/      user interface module
├── qcommon/    shared engine code (filesystem, VM, network, collision)
├── renderer/   OpenGL renderer
├── sdl/        SDL2 window, input, OpenGL and audio backend
├── server/     server engine
├── unix/       Linux/macOS platform layer
└── win32/      Windows platform layer
```

## Credits

- **[id Software](https://github.com/id-Software/Quake-III-Arena)**: Quake III Arena,
  released under the GNU GPL v2 in 2005. All of the engine and game code in this
  repository comes from that release. See [`README.txt`](README.txt) for id's original
  release notes.
- **[SDL2](https://www.libsdl.org/)**: platform abstraction for the window, input and
  audio.

Third-party code from the original release (see [`README.txt`](README.txt) for the full
notices):

- **zlib / unzip**: Copyright (C) 1998 Gilles Vollant; zlib is Copyright (C) 1995-1998
  Jean-loup Gailly and Mark Adler.
- **MD4 Message-Digest Algorithm**: Copyright (C) 1991-2, RSA Data Security, Inc.
  Derived from the RSA Data Security, Inc. MD4 Message-Digest Algorithm.
- **Standard C library replacement routines** (`bg_lib.c`): Copyright (c) 1992, 1993
  The Regents of the University of California.
- **ADPCM coder/decoder**: Copyright 1992 by Stichting Mathematisch Centrum, Amsterdam,
  The Netherlands.
- **JPEG library**: Copyright (C) 1991-1995, Thomas G. Lane. This software is based in
  part on the work of the Independent JPEG Group. Changes in this project:
  `src/jpeg-6/jmorecfg.h` defines `INT32` as `int` on Windows, to match the Windows SDK
  headers.

Quake III Arena is a trademark of id Software. The game data, names and artwork belong to
their respective owners.

## License

This project is licensed under the **GNU General Public License v2**, the same license as
the original source release. See [`COPYING.txt`](COPYING.txt). Some files are under other
licenses, listed above and in [`README.txt`](README.txt).
