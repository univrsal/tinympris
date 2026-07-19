/* tinympris_demo.c -- minimal usage example for tinympris.h
 *
 * Build:
 *   gcc -Wall -Wextra tinympris_demo.c -o tinympris_demo $(pkg-config --cflags --libs dbus-1)
 *
 * Run any MPRIS-compatible player (mpv, VLC, browser media session, Spotify, ...) while this
 * is running to see events printed.
 */
#define TINYMPRIS_IMPLEMENTATION
#include "tinympris.h"

#include <signal.h>
#include <stdio.h>

static volatile sig_atomic_t g_running = 1;

static void handle_sigint(int sig) {
    (void)sig;
    g_running = 0;
}

static const char* status_str(tinympris_playback_status s) {
    switch (s) {
        case TINYMPRIS_STATUS_PLAYING: return "Playing";
        case TINYMPRIS_STATUS_PAUSED:  return "Paused";
        case TINYMPRIS_STATUS_STOPPED: return "Stopped";
        default:                       return "Unknown";
    }
}

static void on_event(tinympris_event_type event, const tinympris_player* player, void* user_data) {
    (void)user_data;

    const char* event_name =
        event == TINYMPRIS_EVENT_PLAYER_ADDED   ? "ADDED"   :
        event == TINYMPRIS_EVENT_PLAYER_REMOVED ? "REMOVED" : "UPDATED";

    printf("[%s] %s (%s)\n", event_name, player->identity, player->bus_name);

    if (event == TINYMPRIS_EVENT_PLAYER_REMOVED) {
        return;
    }

    printf("  status:   %s\n", status_str(player->status));
    printf("  title:    %s\n", player->metadata.title ? player->metadata.title : "(none)");
    printf("  album:    %s\n", player->metadata.album ? player->metadata.album : "(none)");

    if (player->metadata.artist_count > 0) {
        printf("  artists: ");
        for (size_t i = 0; i < player->metadata.artist_count; i++) {
            printf("%s%s", i ? ", " : " ", player->metadata.artists[i]);
        }
        printf("\n");
    } else {
        printf("  artists:  (none)\n");
    }

    printf("  art url:  %s\n", player->metadata.art_url ? player->metadata.art_url : "(none)");
    printf("  position: %.1fs\n\n", (double)player->position_us / 1000000.0);
}

int main(void) {
    signal(SIGINT, handle_sigint);

    tinympris_ctx* ctx = tinympris_init(on_event, NULL);
    if (!ctx) {
        fprintf(stderr, "Failed to connect to the D-Bus session bus\n");
        return 1;
    }

    printf("Listening for MPRIS players (Ctrl+C to quit)...\n");
    printf("Tracked at startup: %zu\n\n", tinympris_get_player_count(ctx));

    while (g_running) {
        if (tinympris_process(ctx, 100) != 0) {
            fprintf(stderr, "D-Bus connection error\n");
            break;
        }
    }

    tinympris_shutdown(ctx);
    return 0;
}
