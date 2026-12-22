#!/bin/sh
# Windows build (MSYS2, x64 or ARM64 with clang): the client, the server and
# the bot with upstream's own Win32 code (winconsole.c, winkbd.c, Winsock),
# plus asciiverse/0verkill-play.c, which does what asciiverse/0verkill-play
# does on Unix. configure runs only for config.h; the programs are compiled
# here from the Makefile's object lists (Makefile.in), as the old Visual C++
# projects (0verkill.dsp, Server.dsp, Bot.dsp) did with WIN32 defined.
#   CC=clang sh asciiverse/build-windows.sh   -> 0verkill.exe server.exe
#                                                bot.exe 0verkill-play.exe
set -eu
cd "$(dirname "$0")/.."
cc="${CC:-cc}"
autoreconf -fi >/dev/null 2>&1
./configure CC="$cc" >/dev/null
f="-O2 -std=gnu11 -DWIN32 -D_CONSOLE -DNDEBUG -DHAVE_CONFIG_H -w -Wno-error=implicit-function-declaration -Wno-error=int-conversion -Wno-error=incompatible-pointer-types"
common="data.c hash.c time.c net.c crc32.c md5.c md5hl.c error.c"
$cc $f -DCLIENT client.c sprite.c blit.c console.c kbd.c help.c $common \
  -static -o 0verkill.exe -lws2_32
$cc $f -DSERVER server.c sprite.c blit.c console.c kbd.c $common \
  -static -o server.exe -lws2_32
$cc $f bot.c sprite.c $common -static -o bot.exe -lws2_32
$cc -O2 -municode -static -o 0verkill-play.exe asciiverse/0verkill-play.c
strip 0verkill.exe server.exe bot.exe 0verkill-play.exe
for e in 0verkill server bot 0verkill-play; do
  echo "$e.exe:"; objdump -p "$e.exe" | sed -n 's/^[[:space:]]*DLL Name: /  /p'
done
