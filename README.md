# tinympris.h

A small stb-style single-header C/C++ library for the [MPRIS](https://specifications.freedesktop.org/mpris/latest/Player_Interface.html)
(Media Player Remote Interfacing Specification) D-Bus interface. It connects to the D-Bus
session bus, tracks every running MPRIS player, and reports metadata/playback-state changes
through a single callback. It can also send basic playback control commands (play, pause,
seek, ...).

- Single header, no build step: drop `tinympris.h` into your project.
- Poll-based, single-threaded: Call `tinympris_process()` from your own loop.
- Requires [libdbus](https://www.freedesktop.org/wiki/Software/dbus/) (`-ldbus-1`) and a
  running D-Bus session daemon.

## Usage

```c
#define TINYMPRIS_IMPLEMENTATION
#include "tinympris.h"
```

Do this in exactly one C or C++ file. Everywhere else, just `#include "tinympris.h"`.

## Example

```c
#define TINYMPRIS_IMPLEMENTATION
#include "tinympris.h"
#include <stdio.h>

static void on_event(tinympris_event_type event, const tinympris_player* player, void* user_data) {
    (void)user_data;
    if (event == TINYMPRIS_EVENT_PLAYER_REMOVED) {
        printf("%s disappeared\n", player->bus_name);
        return;
    }
    printf("%s: %s (%.1fs)\n", player->identity,
           player->metadata.title ? player->metadata.title : "(no title)",
           (double)player->position_us / 1000000.0);
}

int main(void) {
    tinympris_ctx* ctx = tinympris_init(on_event, NULL);
    if (!ctx) return 1;

    for (int i = 0; i < 100; i++) {
        tinympris_process(ctx, 100); /* pumps D-Bus, fires on_event as needed */
    }

    tinympris_shutdown(ctx);
    return 0;
}
```

Build (adjust as needed):

```sh
gcc -Wall -Wextra example.c -o example $(pkg-config --cflags --libs dbus-1)
```

See [tinympris_demo.c](tinympris_demo.c) for a full example, and the comments in
[tinympris.h](tinympris.h) for the full API (player list access, playback controls, etc).

## License

zlib license, see the header comment in `tinympris.h`.
