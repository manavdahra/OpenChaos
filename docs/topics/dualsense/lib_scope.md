# libDualsense — library scope (what belongs here vs. in the consumer)

A doctrinal note: what is allowed to live inside `libDualsense/`
and what isn't.

## The rule

libDualsense is a **functional wire-level DualSense API**. It
contains only what a consumer (game, engine, application)
**would actually call in production** to drive a DualSense
over HID.

**Inside the library:**
- Opening/closing the device, input/output reports, adaptive
  triggers, feature reports, the `test_command` primitive, factory-data
  getters, IMU calibration helpers.
- Normalization of raw bytes that **any** consumer would otherwise
  implement again (stick axis → ±1.0, trigger → 0..1). This is
  functionality, not diagnostics — it makes the API user/code-friendly
  without losing flexibility (the raw fields stay available too).

**Outside the library (in the consumer):**
- Diagnostic wrappers for the sake of wrappers.
- Anything that exists only to **check the library itself** or
  to prepare a test scenario.

## Practical examples of what does NOT go into the library

- Playing a 1 kHz test tone through the controller's speaker / jack —
  implemented in the in-game tester via the public `test_command(Audio,
  ...)`, file
  [`../../new_game/src/engine/debug/input_debug/input_debug_dualsense.cpp`](../../../new_game/src/engine/debug/input_debug/input_debug_dualsense.cpp)
  (`send_audio_test_tone` / `audio_test_tone_force_off`).
- Probe helpers like "does vibration work on this connection right now"
  (the consumer can set `OutputState::rumble_*` itself).
- Debug prints, hex-dump helpers, pretty-print for `InputState`.
- Any convenience wrapper whose only motivation is
  "it's easier to call from the tester this way".

## Practical examples of what DOES go into the library

- Everything that encodes a real HID operation: open device, send output
  report, parse input report, get firmware info, apply IMU
  calibration to a raw sample.
- `normalize_stick_axis()` / `normalize_trigger()` in `ds_input.h` —
  the formula is the same for every consumer, there's no point in
  duplicating it.

## Decision rule

Before adding something to `libDualsense/`, ask yourself:

> **Will a real consumer call this in production, or
> only to make sure the library behaves correctly?**

If the latter — it goes into the tester / game / diagnostic application,
not into the library.

## Why

- The library must be minimal and reusable across consumers.
- Tester-specific wrappers bloat the API and blur the line between
  "what the game does" and "what the tester checks".
- Consumers can always compose the public primitives
  (`test_command`, `device_send_output`, …) for any diagnostic
  scenario — and that's exactly how it's done in our in-game tester.

## History

- **2026-04-18** — the principle was recorded after the assistant proposed
  adding `ds_audio_test.h` (1 kHz test tone wrappers) to the library itself;
  the user rejected it with the wording (translated) "the library is only for implementing
  functionality, extra wrappers and other junk aren't needed there —
  let the game implement it". The test tone moved to the in-game tester,
  built from the existing public `test_command()`.
