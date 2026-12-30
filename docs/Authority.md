# LOCKED.md — Authority

---

## Authoritative Documents

- `Design_Principles.md`
- `Provisioning.md`
- `Reference.md`
- `Diagnostics.md`

`README.md` remains the human-friendly narrative overview and is not authoritative on its own — where it conflicts with these documents, these documents win.

---

## Locked Behaviors

- Motion only occurs when presence is not detected nearby (mmWave near/far gate), except the `arrival_s` seconds right after someone arrives (fw 17), a stare (`reveal: "stare"`) and the easter egg
- GitHub manifest is authoritative when reachable
- Local fallback (cached manifest + video) used only when offline — never a visible error state
- Wi-Fi setup on the touchscreen (network list + keyboard), entered only at first boot (no saved network) or when the saved network has been missing for 1 hour; opened automatically it stays up until a network connects (a missed 5-minute window had cost an hour at Kevin's); "Not now" hides it for 1 h and it keeps returning hourly; opened by hand from diagnostics it closes after 5 min untouched; closes itself if the saved network returns
- No sound output is used or expected (hardware has no speaker)
- Intro is the static `tz_intro.png` until `intro_motion` is manually set to `true`; until then captions also appear instantly (no fade or slide) — the only motion is the presence-gated scene itself. The same flag unlocks the caption fade
- Scenes move only once `scene_motion` in `state.json` is manually set to `true`; while it is `false` (or missing) every scene holds still as if someone were watching, whatever the sensor reads (the first week at Kevin's). Diagnostics Preview still moves
- Twilight Zone intro stays exclusive until Severance `intro_ratio` reaches 1.0
- Severance content only enters rotation on or after its `release_date`
- Retired scenes never redraw directly — only re-enter via Reserve once Reserve is low
- Light-only scenes (`presence: "rest"`) show frame 0 — lights off — whenever presence is detected
- The daily scene change happens at `change_at` (09:30) on the frame's clock, never on presence
- Frames play only from their SD card, mirrored from `device_index.json`
- Reserve injects longest-waiting first, into the back half of the Active order

---

## Change Control

To modify a locked behavior or reference fact:

1. Explicit unlock decision (stated plainly, not inferred)
2. Update the relevant document (`Design_Principles.md`, `Provisioning.md`, `Reference.md`, or `Diagnostics.md`)
3. Re-lock here with a dated note

---

## Change Log

- 2026-10-08: Unlocked `Reference.md` repo structure — moved to the `living-photos` repo, dropped `aura/` (Praise Kier is a separate repo), added `docs/` and the manifest wrapper. Re-locked.
- 2026-10-08: Unlocked `Reference.md` manifest schema — `caption` (string) replaced by `captions` (array), rotated in order per showing via `times_shown`. Re-locked.
- 2026-10-08: Added intro files (`tz_intro.png` static, `tz_intro.mp4` moving) and `intro_motion` flag in `state.json`. Re-locked.
- 2026-10-10: Unlocked `Reference.md` repo structure and rotation — scene rotation and the Severance crossfade now run centrally on GitHub (daily Action, `tools/rotate.py`), writing `rotation.json`, which every frame and the PC viewer follow. Added pool values `pending` and `retired_final`; aired-episode count is derived from Severance `release_date`s. Re-locked.
- 2026-10-10: Unlocked the Severance crossfade rule (Tony's decision) — replaced "intro_ratio = aired/total, one TZ scene retired per episode" with an ease-in curve, share = 0.05 + 0.95·(aired/total)², applied to both scenes and intro, spread evenly across days; Severance-only at the finale. Re-locked.
- 2026-10-10: Unlocked the conveyor (Tony's decision) — Reserve → Active injection now takes the longest-waiting scene first and places it in the back half of the Active order (was: random scene, random slot). 400-day test with 30 scenes: gaps 23–65 days (was up to 116), 11–15 showings each (was 8–17), all 30 seen in 39 days (was 71). Re-locked.
- 2026-10-10: Unlocked `Reference.md` repo structure and manifest schema (Tony's decision) — complete 30-scene set on GitHub: added `still` (every scene), `video: null` for still-only scenes, `presence` (`freeze` | `rest`), `device` (frame-ready copies); added `stills/`, `device/`, `intros/device/`, `device_index.json`, `tools/build_device.py` and the Build device files Action. Recorded the 09:30 daily change and light-scene rest behavior as locked. Re-locked.

- 2026-10-10: Unlocked provisioning (Tony's decision) — replaced device-hosted Wi-Fi + web page (entered on missing credentials or held BOOT) with touchscreen setup: network list + on-screen keyboard, at first boot and again only when the saved network has been missing for 1 hour. Safeguards: the saved network keeps being retried while setup is up and setup closes itself when it returns; "Not now" (or 5 minutes untouched) goes back to the scene and waits 24 h before asking again. Also updated `Design_Principles.md` ("never forces reprovisioning" → 1-hour rule). Internet time (SNTP) on US Eastern. Re-locked.
- 2026-10-13: Unlocked (Tony's decision) — automatic setup no longer hides itself after 5 min untouched; it stays up until a network connects or "Not now" is tapped (fw 12). Re-locked.
- 2026-10-10: Unlocked the setup snooze (Tony's decision) — "Not now" / 5 min untouched now hides setup for **1 hour** (was 24 h), so it keeps asking hourly until a network is entered: without Wi-Fi a frame gets no new scenes or rotation. Re-locked.
- 2026-10-11: Unlocked `Reference.md` manifest schema (Tony's decision) — added `motion` (`loop` default | `once`). A `once` clip plays a single time while nobody is present, then holds its last frame for the rest of the day (first use: `twz_003`, the train-platform reflection turns and stares). `rotate.py` passes it through in `rotation.json`. Re-locked.
- 2026-10-11: Added to the motion-unlock rule (Tony's decision) — captions appear instantly, with no fade or slide-in, until `intro_motion` is set to `true`, so nothing reveals that the frame moves; the caption fade comes back with the same switch. Re-locked.
- 2026-10-11: Added `scene_motion` to `state.json` (Tony's decision) — scenes hold still until it is set to `true`, so the frame passes as an ordinary photo for the first week; flipped on GitHub, it reaches the frame with the next sync (no firmware update). Firmware build 7. Re-locked.
- 2026-11-11: Turned on `intro_motion` and the easter egg (Tony's decision), egg `max_cm` 50 → 40. Reports showed Kevin sits ~35 cm away (p10/median 35–55 cm) and inside 50 cm for a third to two-thirds of each hour, so 40 cm fires on a lean-in, not normal work. `reveal` stays hidden until the egg is caught.
- 2026-12-29: Glow before each burst (Tony, fw 23) — Kevin doesn't seem to notice the motion (frame sits behind/left of him). The backlight is on/off only (already full), so the picture itself washes toward white (`ambient.glow` 110 of 255) over 4 s (`glow_ms`); the motion starts 1 s in. `glow_ms` 0 turns it off.
- 2026-12-18: Day plan settled (Tony, fw 22): after each daytime intro (every 2–3 h) the scene plays once (~6 s), then freezes. Arrival move off (`arrival_s` 0) — it fired 20–80×/day from sensor dropouts and would make the frame feel busy. Rest unchanged: dark morning → intro → new scene moves; bursts every 60–90 min; stare; wink; dark after hours.
- 2026-12-18: Morning wakes dark → intro (Tony, fw 21): no 2-minute wait (`intro_settle_s` 0 — he might turn away). Today's scene is due at 06:00 (`rotate.py` CHANGE_AT, was 09:30); until Kevin first comes within 45 cm the screen stays **dark** (`ambient.dark_until_arrival`), so no frozen leftover scene. His arrival lights the screen with the intro → new scene → one burst. Dark only for that first arrival; lit for the rest of the day.
- 2026-12-18: Morning order fixed (Tony, fw 20): intro first. After 09:30 the previous scene stays until Kevin has been within 45 cm for 2 min; then intro (6 s) → new scene → one burst → freeze. Random intros (every 2–3 h) unchanged: intro, then back to the frozen scene.
- 2026-12-18: Intro moved (Tony's decision, fw 19) — Kevin wasn't noticing it on arrival. The morning change now skips the intro; it plays once he has stayed within 45 cm for 2 min, and again at random every 2–3 h while he is within 45 cm. Intro shows 6 s (was 4).
- 2026-12-07: Ambient motion (open item 8) built in fw 18 and switched on (Tony's decision): bursts every 60–90 min (1–2 plays, freeze where stopped); the daily scene change waits after `change_at` until a real person comes within 45 cm, then intro → new scene → one burst. If nobody comes that day, the previous scene stays.
- 2026-12-07: Stare reveal turned on (`reveal: "stare"`, Tony's decision) after a week of fw 17 shadow counts: Kevin's longest stare-clock run while working was 17 s vs 45 s needed, `stare_would` 0. `stare_far_cm` 65 → 45 because Kevin sits 35–75 cm from the frame, so sitting back now ends a stare.
- 2026-11-29: Unlocked "motion only while nobody is near" (Tony's decision) — fw 17 lets the scene keep moving `arrival_s` (5 s) after someone arrives, so Kevin notices the motion, then it freezes. Also in fw 17: report counts for the egg and the stare (the stare has its own, tighter close-and-still clock, counted even while hidden), and a ghost filter (`sensor.real_energy` 30,000) after reports showed faint static readings at 35/105/315 cm waking the screen overnight while Kevin was away (Nov 20–29). Reports also showed the egg clock (40 cm) reached 30 s on several workdays, so the egg has likely already played. Re-locked.
- 2026-11-11: Revised open item 8 (Tony's decision) — ambient bursts every 60–90 min (was 10–30); after the reveal the daily scene change waits for Kevin's arrival within ~40–45 cm, with the intro played on arrival.

---

## Current Open Items (Not Yet Locked)

1. ~~Caliper measurement of sensor PCB → retention redesign~~ — base with keeper printed 2026-10-09
2. ~~First ffmpeg ping-pong test~~ — done 2026-10-11 (8 Kling clips processed)
3. ~~GitHub Action script for automated crossfade/retirement bookkeeping~~ — built 2026-10-10 (daily rotation)
4. Severance season 3 premiere date + episode count (external dependency, unlocks the crossfade trigger date)
5. ~~Remaining Twilight Zone scene concepts~~ — all 30 in the manifest 2026-10-10 (9 living, 21 still-only until their Kling clips are made)
6. "Kevin discovers the mechanism" easter-egg scene — now on the list (2026-10-11): the clip, and what triggers it
7. Kling clips for the 13 still-only TZ scenes; Severance clips as episodes air
8. Ambient motion for when motion is left on long-term (decided 2026-11-03, revised 2026-11-11, **built in fw 18, on 2026-12-07**) — once the secret is out (`reveal` = `stare`), the frame acts like a living painting:
   - **Daily arrival** (Tony's decision 2026-11-11): the scene change no longer flips at 09:30. It waits for Kevin's first arrival of the day, counted when someone comes within ~40–45 cm (catches him walking up to the frame, not a doorway walk-by). On arrival the intro plays, then the new scene comes up, plays a burst, and freezes.
   - **Bursts every 60–90 min at random** (was 10–30 min; Tony: more often is distracting). The scene plays once or twice, then stops.
   - When a burst ends it **freezes on the frame where it stopped** (not back to the still). The ping-pong clips let the next burst resume from that frame with no jump.
   - **Staring still works**: close and still for `stare_s` brings the scene to life on demand, whatever the burst timer is doing.
   - **Quiet hours**: holds still overnight and when the office is closed.
   - Timing, arrival distance and quiet hours to live in `state.json` so they can be tuned from GitHub; needs a firmware build.
