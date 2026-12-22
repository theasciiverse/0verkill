# Changes from upstream

This is the Asciiverse packaging of 0verkill by Brainsoft (Brain, Clock and
others, 2000; GPL-2.0), version 0.16pre2.

Lineage:
- Brainsoft's 0.16 sources, imported by Marek Vasut in 2008.
- [hackndev/0verkill](https://github.com/hackndev/0verkill) (2008 to 2010):
  compiler-warning fixes and small corrections; remote `hackndev`.
- [ravener/0verkill](https://github.com/ravener/0verkill) (2021 to 2026),
  "takes over from where hackndev left off": a fixed md5 checksum, an
  out-of-bounds memory access fix, and the `extern` declarations GCC 10 and
  newer need. This is `upstream`, and the `asciiverse` branch starts from it.

The md5 fix changes the network checksum, so these builds do not play with
old 0.16 servers, only with each other.

## Code

None of ours.

## Packaging (new files)

- `asciiverse/0verkill-play`: the start script. With no arguments it starts
  a server and two bots and connects the client to them, and stops server
  and bots when the client ends (a watcher covers a closed terminal too).
  With arguments it runs just the client (`-i <host>` joins a server
  elsewhere). Works from an av install and from the system packages.
- `asciiverse/build.sh`: static Linux builds in Alpine, macOS builds per
  architecture. Only the client, server and bot are built.
- `asciiverse/nfpm.yaml`: .deb, .rpm, .apk and Arch packages; server and
  bot are installed as 0verkill-server and 0verkill-bot.
- `asciiverse/record-preview.py`: records the catalog preview, a local game.
- `.github/workflows/release.yml`: builds all of it on a tag.

## Windows (x64 and ARM64, since v0.16-av.2)

Upstream's own Win32 code (`winconsole.c`, `winkbd.c`, Winsock), last
built with Visual C++ 6, built again in MSYS2 with clang (UCRT64 for x64,
CLANGARM64 for ARM64) and linked statically:

- `asciiverse/build-windows.sh`: runs `configure` only for `config.h`,
  then compiles the client, server and bot from the Makefile's object
  lists with `WIN32` defined, as the old `.dsp` projects did (the bot
  needs `sprite.c` there). Every `.exe` imports only Windows' own DLLs.
- `asciiverse/0verkill-play.c` (`0verkill-play.exe`, what av launches):
  does what `asciiverse/0verkill-play` does: a server of its own on the
  first free port from 6666 to 6676, the bots Brain and Clock, then the
  client; the server and bots are in a job object, so they end with it.
  With arguments it starts the client with them.
- `server.c`: the Windows-only forward declaration of `server()` is
  `static`, like the function (Visual C++ allowed the mismatch, gcc and
  clang do not).
- `cfg.h`: declares `ReportStatusToSCMgr()` (in `server.c`) for the
  Windows server's `EXIT()`; clang refuses the implicit declaration.
- `client.c`: on Windows the settings file (`.0verkill`) goes to
  `%APPDATA%\0verkill`, not the current folder, which is the install
  folder av replaces on updates.
- Small numbers kept in `void *` fields (sprite positions) are cut to 32
  bits on 64-bit Windows; they all fit in 24 bits, so nothing is lost.

- macOS archives in v0.16-av.2 are v0.16-av.1's, carried over unchanged
  (the macos-carry job): GitHub's Mac runners were oversubscribed, and
  nothing the Mac build compiles changed (every code change is inside
  `WIN32`).

## Not built

- The X11 client, the level editor and the AVI tools.

## Ours

- **How to play it, at the top of README.md.** A short note on installing and
  starting it with av, or from a release archive; the original text follows
  unchanged.
