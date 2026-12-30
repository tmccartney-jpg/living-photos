#pragma once
// Remote tuning from state.json (synced from GitHub), re-read every 30 s:
//
//   "sensor": {
//     "mode": "sensor" | "frame",   sensor = the sensor's own present/absent (default)
//                                   frame  = the frame compares gate energies with the lists below
//     "max_gate": 4,                gates 0..max_gate count (0.7 m each)
//     "trigger": [..],              energy that makes a gate count as someone there
//     "hold": [..],                 lower energy that keeps it counting (optional; default = trigger)
//     "away_after_s": 10,           clear this long before the scene may move
//     "real_energy": 30000          (fw 17) a person must show a gate energy this high at least once
//                                   (walking in) before quiet hours wake the screen or the egg /
//                                   stare clocks run. Filters faint static "ghost" readings.
//                                   0 / missing = no filter (as before)
//   },
//   "reveal": "hidden" | "stare",   hidden = scenes move only while nobody is near (default)
//                                   stare  = also come alive when someone stands close and still
//                                            for "stare_s" seconds; it goes back to sleep once they have
//                                            been farther than "stare_far_cm" for "stare_grace_s" seconds
//   "stare_s": 15,
//   "stare_far_cm": 65,             (default 65: Kevin's chair is ~75-90 cm away, so sitting back down ends it)
//   "stare_grace_s": 5,
//   "stare_max_cm": 40,             (fw 17) the stare's own "close and still": within this distance ...
//   "stare_jitter_cm": 15,          ... distance wandering less than this over 5 s ...
//   "stare_still_max": 12000,       ... no gate energy above this. Missing = the egg's values.
//                                   The stare clock also runs while reveal is "hidden" and the
//                                   report counts how often it would have fired (stare_would).
//   "ambient": {                    (fw 18) living painting, once the secret is out
//     "enabled": true,
//     "burst_min": 60, "burst_max": 90,  a burst every 60-90 min at random while someone's there
//     "burst_plays": 2,             each burst plays the clip 1..2 times, then freezes where it stopped
//     "daily_on_arrival": true,     the day's new scene waits (after change_at) until someone comes
//     "arrival_cm": 45,             within arrival_cm; then new scene, one burst, freeze
//     "intro_settle_s": 120,        (fw 20) after change_at, the new scene waits until someone has
//                                   stayed within arrival_cm this long; then intro -> new scene -> burst
//     "intro_min": 120, "intro_max": 180,  (fw 19) and comes back at random every 120-180 min
//                                   while someone is within arrival_cm (0 = off)
//     "intro_s": 6,                 (fw 19) how long the intro shows (default 4)
//     "glow_ms": 4000,              (fw 23) before each burst the picture glows brighter (washes toward
//     "glow": 110,                  white, peak 0-255) for glow_ms, the motion starting 1 s in (0 = off)
//     "intro_wink": true,           (fw 25) every intro (startup, morning, daytime) plays the wink clip
//     "morning_wink": true,         (fw 24) the morning intro plays the wink clip (easter_egg.clip) instead of the still
//     "dark_until_arrival": true    (fw 21) while the day's new scene waits for someone, the screen
//                                   is dark; it lights with the intro when they come within arrival_cm
//   },
//   "arrival_s": 5,                 (fw 17) when someone arrives the scene keeps moving this long,
//                                   then freezes (0 / missing = freeze at once, as before)
//   "quiet": {                      (fw 15) screen dark outside office hours, wakes when someone is seen
//     "enabled": true,
//     "awake_from": "08:00",        lit from ...
//     "awake_to": "18:00",          ... until (local time, US Eastern)
//     "days": [1,2,3,4,5],          days it is lit (0 = Sunday ... 6 = Saturday)
//     "linger_min": 2               after someone was seen, stay lit this long
//   },                              missing / enabled false = always lit (as before)
//   "easter_egg": {                 (its max_cm / jitter_cm / still_max also define "close and still"
//                                    for the stare)
//     "enabled": false,
//     "max_cm": 80,                 someone this close ...
//     "jitter_cm": 15,              ... whose distance wanders less than this over 5 s ...
//     "still_max": 65535,           ... with no gate energy above this ...
//     "hold_s": 30,                 ... for this long fires the egg
//     "every_h": 24,                at most once per this many hours
//     "clip": "intros/device/tz_egg.lpv"   played once over the scene (needs scene_motion on)
//   }
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "hmmd.h"

typedef struct {
    bool frame_decides;
    int max_gate;
    uint32_t trigger[HMMD_GATES];
    uint32_t hold[HMMD_GATES];
    uint32_t away_ms;
    uint32_t real_energy;             // fw 17 ghost filter (0 = off)
    uint32_t arrival_s;               // fw 17 motion after arrival
    bool ambient_on, daily_on_arrival; // fw 18 ambient motion
    uint32_t burst_min_s, burst_max_s;
    int burst_plays, arrival_cm;
    uint32_t intro_settle_s, intro_min_s, intro_max_s, intro_ms;   // fw 19
    bool dark_until_arrival;          // fw 21
    bool morning_wink;                // fw 24: the morning intro (first arrival, also after a restart) is the wink clip
    bool intro_wink;                  // fw 25: every intro is the wink clip
    uint32_t glow_ms; int glow_peak;  // fw 23

    bool egg_enabled;
    int egg_max_cm, egg_jitter_cm;
    uint32_t egg_still_max, egg_hold_s, egg_every_h;
    char egg_clip[96];                // full SD path

    bool stare_mode;                  // reveal == "stare"
    uint32_t stare_s;
    int stare_far_cm;                 // farther than this ...
    uint32_t stare_grace_s;           // ... for this long ends the stare
    int stare_max_cm, stare_jitter_cm; // fw 17: the stare's own close-and-still
    uint32_t stare_still_max;

    bool quiet_on;                    // quiet hours (fw 15)
    int awake_from_min, awake_to_min; // minutes after midnight
    uint8_t awake_days;               // bit 0 = Sunday ... bit 6 = Saturday
    uint32_t linger_s;
} tuning_t;

typedef struct {
    bool enabled;
    int still_s, need_s;              // progress toward firing
    int dist_cm, range_cm;
    uint32_t peak;
    int cooldown_min;                 // minutes until it may fire again (0 = ready)
    bool stare_mode, stare_active;    // reveal "stare"; someone is watching it come alive
    int stare_need_s;
    int stare_still_s;                // fw 17: the stare's own clock (runs even while hidden)
    bool real;                        // a real person (energy >= real_energy) seen this visit
    uint32_t egg_fired, egg_played;   // totals since boot
    uint32_t stare_starts, stare_would;
} egg_status_t;

bool stare_active(void);              // frame: scene should move although someone is present
bool quiet_dark(void);
bool quiet_hours_dark(void);          // fw 21: dark because of quiet hours only (not the morning wait)
void tuning_morning_hold(bool on);    // fw 21: frame says the day's scene is waiting for an arrival               // quiet hours: screen is dark, frame holds still

void tuning_start(void);              // after sdcard_start()
void tuning_get(tuning_t *out);
bool tuning_ready(void);              // fw 26: settings loaded since boot
void egg_get_status(egg_status_t *out);
// Frame: true once when the egg has just fired (within 2 s); copies the clip path.
bool egg_take(char *clip, size_t len);
void egg_note_played(void);           // frame: the egg clip actually played
