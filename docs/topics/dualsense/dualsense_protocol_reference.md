# DualSense protocol reference

A reference for working with the DualSense from OpenChaos. Sony never released
official public documentation — everything below is **the result of community
reverse-engineering**, checked across sources. Where a specific
fact comes from is stated.

See also:
- [`dualsense_adaptive_trigger_facts.md`](dualsense_adaptive_trigger_facts.md) — our own empirical measurements
- [`weapon_haptic_and_adaptive_trigger.md`](../../../archive/new_game_devlog/weapon_haptic_and_adaptive_trigger.md) — the history of debugging the adaptive trigger in the project
- Our wrapper: [`new_game/src/engine/platform/ds_bridge.cpp`](../../../new_game/src/engine/platform/ds_bridge.cpp)
- The library used: `new_game/libs/dualsense-multiplatform/`

## 1. Connection and transport

The DualSense supports **USB** and **Bluetooth**.

- **USB**: full functionality — sticks, triggers, gyro, haptics,
  adaptive triggers, speaker, microphone, touchpad, lightbar.
- **Bluetooth**: all the same, **but**: haptics and audio passthrough to the
  3.5mm jack/built-in speaker **don't work** over BT. Adaptive triggers
  work over BT, but **it depends on the game/driver implementation** —
  some games/drivers can't cope with the BT timings.
- **BT round-trip latency**: typically 7-30 ms for an HID round trip.
- In our project `dualsense-multiplatform` abstracts the transport,
  but this must be kept in mind for timing-sensitive effects.

## 2. Input report (controller → PC)

### USB layout (Report ID 0x01, 64 bytes)

Bytes are given **relative to the start of the payload** (after the Report ID).
Offsets may differ by 1 if counted from the Report ID byte.

| Offset | Size | Field |
|--------|--------|------|
| 0x00 | 1 | Left stick X (0..255, 128 = center) |
| 0x01 | 1 | Left stick Y (inverted) |
| 0x02 | 1 | Right stick X |
| 0x03 | 1 | Right stick Y |
| 0x04 | 1 | **L2 trigger analog** (0..255) |
| 0x05 | 1 | **R2 trigger analog** (0..255) |
| 0x06 | 1 | Sequence counter |
| 0x07 | 1 | Buttons: dpad (low nibble) + face buttons (high nibble) |
| 0x08 | 1 | L1/R1/L2btn/R2btn/Create/Options/L3/R3 |
| 0x09 | 1 | PS/Touchpad/Mute/Edge buttons |
| 0x0A-0x0D | 4 | Timestamp |
| 0x0E-0x13 | 6 | Gyroscope (X, Y, Z, signed 16-bit) |
| 0x14-0x19 | 6 | Accelerometer (X, Y, Z, signed 16-bit) |
| 0x1A-0x1D | 4 | Sensor timestamp |
| 0x20-0x27 | 8 | Touchpad (2 fingers) |
| 0x29 | 1 | **TriggerRightStatus** (high nibble = state nybble) |
| 0x2A | 1 | **TriggerLeftStatus** |
| 0x34 | 1 | Battery level (low nibble = 0..10) |
| 0x35 | 1 | Headset/charging/mic flags |

⚠️ **Trigger feedback status byte** (USB offsets 41/42, BT 42/43 — after
stripping the Report ID; in the library's normalized buffer — 41/42 for R2/L2):

- **bit 4 (act flag)** — `1` if the trigger is in the active effect
  zone (the motor is engaged/working), `0` if not in the zone. **A direct
  signal that the effect is physically working right now.**
- **bits 0-3 (state nybble)** — the motor's internal state machine.
  Originally the community documentation (Nielk1 gist) described it as
  3 values: 0 = before the zone, 1 = inside, 2 = after. **On real hardware
  the values are 4-9**, the scheme is much more complex. See the empirical table in
  [`dualsense_adaptive_trigger_facts.md`](dualsense_adaptive_trigger_facts.md).

**How to use it**: to detect that a click happened, use **bit 4**:
a transition `act: 1 → 0` together with a rising r2 = the click physically
happened. A transition `act: 1 → 0` with a falling r2 = release without a click.

Supported by the effects `Off` (0x05), `Feedback` (0x21), `Weapon`
(0x25), `Vibration` (0x26). For other effects (`Bow`, `Galloping`)
the byte's behavior is undocumented.

### Bluetooth layout

The BT input report has a different Report ID and shifted offsets, but the same
semantics. The layout needs to be checked separately when working with raw HID.
In our case `dualsense-multiplatform` abstracts this.

## 3. Output report (PC → controller)

The PC sends a large output report containing:

- Lightbar RGB
- Player indicator LED
- Slow rumble (LRA voice-coil) and fast rumble (haptic)
- Left and right trigger effect: mode + parameter bytes
- Mute LED, audio settings, microphone control

The output report structure is large (~78 bytes). Each trigger effect
takes a block of ~10 bytes: the first byte = mode code, the rest = parameters.
For the exact offsets see `dualsense-multiplatform/.../GamepadTrigger.h`.

## 4. Adaptive trigger effect modes

Each effect has a unique mode code, placed in the first byte of the
trigger effect block. The `<meaning><hex code>` names are a community convention,
not Sony's.

| Mode | Name (per the Nielk1 gist) | Description |
|------|-----------------------|----------|
| 0x00 | Off (legacy) | No effect (the old way) |
| 0x01 | Simple_Feedback | Raw `position, strength` — smooth resistance |
| 0x02 | Simple_Weapon | Raw `startPosition, endPosition, strength` — a click |
| 0x05 | Off | No effect (recommended) |
| 0x06 | Simple_Vibration | Raw `frequency, amplitude, position` |
| 0x11 | Limited_Feedback | Raw with limits |
| 0x12 | Limited_Weapon | Raw with strict limits |
| 0x21 | **Feedback** | Linear resistance, bitmap-based per-zone control |
| 0x22 | Bow | Bowstring tension — resistance zone + snap force |
| 0x23 | Galloping | Imitation of a galloping horse |
| 0x25 | **Weapon** | Pistol trigger click point |
| 0x26 | **Vibration** | Trigger vibration in a zone |
| 0x27 | Machine | Complex vibration with period/frequency |

There are also "Multiple position" and "Slope" variants of effects 0x21/0x26
with an array of values for 10 zones or linear interpolation.

**⚠️ Feedback reporting:** only the full-name effects (bold in the table
above: Feedback 0x21, Weapon 0x25, Vibration 0x26 + Bow 0x22,
Galloping 0x23, Machine 0x27) send the `act` bit and the position nybble in
input-report bytes 0x29/0x2A. Simple_* (0x01/0x02/0x06) and Limited_*
(0x11/0x12) work tactilely, but **don't report** feedback
diagnostics. Details and empirical observations —
[`dualsense_adaptive_trigger_facts.md`](dualsense_adaptive_trigger_facts.md),
section "Feedback reporting depends on the effect family".

### 4.1 Implementation status in `dualsense-multiplatform`

The library is vendored in `new_game/libs/dualsense-multiplatform/` and has
**widespread problems with trigger effect packing**. The full audit with
details lives in
[`dualsense_lib_pr_notes.md`](../../../archive/new_game_devlog/dualsense_libs_reference/dualsense_lib_pr_notes.md), section 6.6.
Short summary:

| Library function | Mode | Status | Comment |
|--------------|------|--------|-------------|
| `Off` | 0x00 | ✅ ok | Just resets the mode |
| `Resistance` | 0x01 | ✅ ok | Matches `Simple_Feedback` — raw packing, all correct |
| `GameCube` | 0x02 | ✅ ok | A hard-coded Simple_Weapon preset, packing is correct |
| `Bow22` | 0x22 | ❌ broken | Doesn't build the bitmap, writes a raw StartZone instead of the correct layout |
| `Galloping23` | 0x23 | ⚠️ partial | The bitmap is correct, but the feet encoding is wrong + an integer div bug |
| `Weapon25` | 0x25 | ❌ broken | The function is broken, we have a local fix via OPENCHAOS-PATCH |
| `MachineGun26` | 0x26 | ❌ broken | Magic numbers that don't match the Vibration spec at all |
| `Machine27` | 0x27 | ❌ broken | No endPosition parameter, no bitmap, no feature parity |
| `CustomTrigger` | 0xFF | ✅ ok | Raw bytes, the caller is responsible |

**Missing entirely**: `Simple_Vibration (0x06)`, `Limited_Feedback (0x11)`,
`Limited_Weapon (0x12)`, a **correct** `Feedback (0x21)` (linear
resistance), a correct `Vibration (0x26)` (there's only the broken
`MachineGun26`), and all `MultiplePosition*` / `SlopeFeedback` variants.

**Practical consequences** for OpenChaos:
- `Weapon25` — works only with our patch.
- `Resistance (0x01)` / `GameCube (0x02)` — the only unpatched
  effects that can be used "as is".
- If we want to use the **real Feedback (0x21)** for the brake
  in a car — an implementation has to be added to the library. Currently it uses
  `Resistance (0x01)`, which is close in meaning but a different effect.
- If we want **trigger vibration** for the AK47 — `MachineGun26` in its current
  form is unusable, a correct `Vibration (0x26)` packing is needed.
- `Bow`, `Galloping`, `Machine27` — don't work, must not be used.

### Weapon (0x25) — the real parameter spec

Source: [Nielk1 gist](https://gist.github.com/Nielk1/6d54cc2c00d2201ccb8c2720ad7538db).

```
byte0 = effect mode (0x25)
byte1 = startPosition  (2..7)         — where the click zone starts
byte2 = endPosition    (start+1..8)   — where the click zone ends
byte3 = strength       (0..8)         — resistance/click strength
```

The trigger is divided into **8 zones** (zone 0 = fully released, zone 8 =
fully pressed). The effect works only in `[startPosition, endPosition]`.
The trigger is free before startPosition, resists + clicks inside, free
after endPosition.

⚠️ Our library `dualsense-multiplatform` names the parameters
`StartZone, Amplitude, Behavior, Trigger` and packs them slightly differently:
```
compose[0] = StartZone << 4 | (Amplitude & 0x0F)
compose[1] = Behavior
compose[2] = Trigger & 0x0F
```
How our names map to the real spec is **not fully understood**.
Possibly `Amplitude` is `endPosition`, and `Behavior`/`Trigger` are
`strength` or a combination of them. Needs validation by experiment.

### MachineGun (0x26) — parameters

```
byte1 = startPosition
byte2 = behavior flag (0x03 if Behavior > 0)
...
byte4 = amplitude bits (depends on the Amplitude param)
byte5 = more amplitude bits
byte9 = frequency
```
The effect is continuous trigger vibration in a zone. Good for automatic weapons.

### Feedback (0x21), Resistance — parameters

```
byte1 = startPosition (2..9)
byte2 = strength (0..8)
```
Smooth resistance from a point to the end of travel, without a click. Good for
the car brake.

## 5. Haptics

The DualSense has two voice-coil actuators (LRA), not classic ERM
motors like the Xbox. This gives **wideband** vibration able to
follow an audio signal.

**Two haptic modes:**

1. **Simple rumble** — two uint8_t values (slow / fast motor), like
   the DualShock 4. Compatible with ordinary rumble APIs.
2. **Audio-haptic** — a Sony-exclusive mode. The PC sends **PCM audio**
   that goes straight to the voice coils. Gives real tactile
   textures (shots, footsteps, rain). Requires the Sony API/driver,
   **doesn't work over BT**, and community libraries support it poorly.

Our project uses an envelope-based approach: we compute the RMS
envelope of the weapon's WAV sample once and play it back as a simple rumble.
Not real audio-haptic, but it gives a per-weapon "texture" without the
complexity of the Sony API. Details — `weapon_haptic_and_adaptive_trigger.md`.

## 6. What our library `dualsense-multiplatform` provides

**What it has:**
- USB and BT connection, transport abstraction
- Reading sticks, triggers, buttons, gyro/accel, touchpad, battery
- Lightbar, player LED, mute LED
- Simple rumble (slow/fast)
- All adaptive trigger modes as methods (`SetWeapon25`,
  `SetMachineGun26`, `SetResistance`, `SetBow22`, `SetGalloping23`,
  `SetFeedback21`, `SetVibration26`, `TriggerOff`)
- Touchpad multi-touch

**What upstream does NOT have:**
- ❌ Audio-haptic mode (PCM into the voice coils) — not implemented.
- ❌ Exact documentation of what the `Behavior`, `Trigger` parameters mean in
  `SetWeapon25` — the code comments are vague.

**Local patches in our vendored copy:**
- ✅ **Trigger feedback status** is now read from the input report
  (changes in `GamepadInput.h::DualSenseRaw` + `InputContext.h`). For the whole
  mechanics of the patch, the rationale, tests and instructions for preparing a PR
  upstream, see [`dualsense_lib_pr_notes.md`](../../../archive/new_game_devlog/dualsense_libs_reference/dualsense_lib_pr_notes.md).

## 7. Useful links

- [Game Controller Collective Wiki — Sony DualSense](https://controllers.fandom.com/wiki/Sony_DualSense) — a community wiki about the DualSense. Has sections on Input Reports, Output Reports, Feature Reports, and Data Structures with C++11 definitions (enum Direction, PowerState, TriggerLeftStatus/TriggerRightStatus etc.). WebFetch to fandom returns 403, so it has to be opened in a browser.
- [nondebug/dualsense GitHub](https://github.com/nondebug/dualsense) — detailed information about the HID layout
- [Nielk1 trigger effect factories gist](https://gist.github.com/Nielk1/6d54cc2c00d2201ccb8c2720ad7538db) — the real parameter spec of all trigger effects. The main source of truth for the byte packing of each effect.
- [Nielk1 gist — raw](https://gist.githubusercontent.com/Nielk1/6d54cc2c00d2201ccb8c2720ad7538db/raw) — the raw text of the same file, sometimes needed instead of the HTML version if WebFetch returns 403
- [DualSenseX/DSX UDP API example](https://github.com/Paliverse/DualSenseX) — a popular commercial PC tool for the DualSense (1.5k stars, continued on Steam as DSX). The tool itself is closed, but its public UDP API example confirms the parameter ranges from the Nielk1 spec for Weapon (0x25) and other effects. Useful as an independent source of truth on the semantics of trigger effect parameters.
- [`Ohjurot/DualSense-Windows`](https://github.com/Ohjurot/DualSense-Windows) — a 400⭐ open-source C++ library (DS5W). Independently confirms the feedback offsets 0x29/0x2A (in `DS5_Input.cpp`). Output packing is limited to 3 effects: `ContinuousResistance (0x01)` raw, `SectionResistance (0x02)` raw, `EffectEx (0x26)` — a non-standard layout with 3 forces (begin/middle/end) that differs from the Nielk1 bitmap-based variant of the same mode. Interesting as evidence that mode 0x26 may support several working packings.
- [SensePost DualSense Reverse Engineering blog](https://sensepost.com/blog/2020/dualsense-reverse-engineering/) — the original pioneering RE work
- [DualSenseX](https://github.com/Paliverse/DualSenseX) — an open-source PC tool, implementations can be peeked at
- [dogtopus DualSense descriptor gist](https://gist.github.com/dogtopus/894da226d73afb3bdd195df41b3a26aa) — HID descriptor

## 8. Quick reference: typical tasks

**"I want to add a new adaptive trigger effect for a weapon"**
→ Change the `WeaponFeelProfile` for the needed `SPECIAL_*` in
   `weapon_feel_init()`. The `trigger_start_zone` and
   `trigger_amplitude` parameters go straight into `ds_trigger_weapon()`.
   For completely different effects (vibration on bursts etc.) — add
   a new mode to `gamepad.cpp::TriggerMode` and `apply_trigger_mode()`.

**"I want to know whether a physical click happened"**
→ Currently impossible, the library doesn't read the trigger feedback nybble. Options:
  (a) patch the library to read offsets 0x29/0x2A
  (b) our empirical calibration via `weapon_feel_test` SPACE-sampling

**"I want a longer vibration per shot"**
→ Tune `WeaponFeelProfile.haptic_max_seconds` and `haptic_gain`/`ceiling`.
   Remember: it must be shorter than the cooldown between shots in a burst, otherwise it blends
   into a buzz.

**"I want to tune the car brake"**
→ `apply_trigger_mode(TRIGGER_MODE_CAR)` in `gamepad.cpp` uses
   `ds_trigger_resistance()` (this is Feedback 0x21). Parameters — startPosition
   and strength.
