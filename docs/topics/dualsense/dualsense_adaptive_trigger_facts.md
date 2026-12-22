# DualSense adaptive trigger — hard facts

Only verified/measured facts. No assumptions, no code descriptions,
no history. Each fact is one line, marked with its source (`measured`,
`code`, `reverse-engineered`, `community`).

Links to details:
- Implementation and debugging history — [`weapon_haptic_and_adaptive_trigger.md`](../../../archive/new_game_devlog/weapon_haptic_and_adaptive_trigger.md)
- Test tool — `new_game/src/engine/input/weapon_feel_test.cpp` (lives in the `dualsence_test` branch, not in main)
- Full audit of the library's effect implementations vs. the Nielk1 spec — [`dualsense_lib_pr_notes.md`](../../../archive/new_game_devlog/dualsense_libs_reference/dualsense_lib_pr_notes.md), section 6.6
- Reverse-engineered packing of all effects — [Nielk1 gist (HTML)](https://gist.github.com/Nielk1/6d54cc2c00d2201ccb8c2720ad7538db) / [raw](https://gist.githubusercontent.com/Nielk1/6d54cc2c00d2201ccb8c2720ad7538db/raw)
- Independent confirmations of the spec:
  - [DualSenseX/DSX UDP API example](https://github.com/Paliverse/DualSenseX) — a commercial product, the parameter ranges for Weapon/Bow/Galloping are identical to Nielk1
  - [Ohjurot/DualSense-Windows (DS5W)](https://github.com/Ohjurot/DualSense-Windows) — an open-source C++ library, reads the feedback offsets 0x29/0x2A exactly the way we patch them

## Hardware Weapon25 effect

- **Click rate limit ≈ 300 ms** (measured 2026-04-15, refined 2026-04-17).
  If R2 is pressed more often than once every ~300 ms, the hardware Weapon25 motor
  doesn't have time to re-arm. Clicks start to drop out. At intervals
  below **~200 ms** the clicks **don't fire at all**, and the resistance in
  the trigger disappears too — the motor simply can't react in time.
  Source: `weapon_feel_test` observation mode, taps at different tempos with
  visual control of `last gap`. In the 200-300 ms range clicks come
  irregularly (sometimes yes, sometimes no), stable only at ≥300 ms.

- **The effect automatically "desyncs" during fast firing even
  without commands from the PC** (measured 2026-04-15).
  We sent `mode=AIM_GUN` once and touched nothing else. With
  fast tapping the clicks still start to drop out — this is an **internal
  hardware problem**, not our HID race.

- **UPDATE (2026-04-17): the ~300 ms rate limit was an artifact of the vendored
  library, not of the hardware itself.** The earlier measurements (2026-04-15) were made
  while we used `dualsense-multiplatform` with its broken Weapon25
  packing. The hardware received broken parameters and partially
  glitched — hence the unstable clicks on fast taps. After migrating
  to our own `libDualsense` with the correct packing, **clicks fire
  reliably on every press even at the player's fastest possible
  tapping**, without any software tricks (mode=NONE pulses,
  timeouts, etc.). The motor has no noticeable internal rate limit
  when it receives valid HID packets.

  **Design consequence**: OpenChaos's PC-side logic doesn't do
  motor-reset tricks. Mode=AIM_GUN is held continuously while the weapon
  is ready. The cooldown gate (`fire_cooldown_ms` in `WeaponFeelProfile`)
  is needed only to sync with the game-side Timer1 (so there's no
  click without a shot during the weapon's cooldown), not for the motor.

- **Weapon25 effect parameters — the real spec** (reverse-engineered,
  source: [Nielk1 gist](https://gist.github.com/Nielk1/6d54cc2c00d2201ccb8c2720ad7538db)
  + [raw text](https://gist.githubusercontent.com/Nielk1/6d54cc2c00d2201ccb8c2720ad7538db/raw)).
  - `startPosition`: **2-7** — start point of the effect zone in a 16-bit
    bitmap
  - `endPosition`: `startPosition+1`..**8** — end point of the zone
  - `strength`: **0-8** — resistance/click strength (goes on the wire as
    `strength-1`)
  Wire format:
  ```
  byte[0] = 0x25
  byte[1] = low  8 bits of ((1 << startPosition) | (1 << endPosition))
  byte[2] = high 8 bits of ((1 << startPosition) | (1 << endPosition))
  byte[3] = strength - 1
  ```

- **The original `dualsense-multiplatform` Weapon25 packing is broken**
  (measured 2026-04-16 via an A/B test).
  The `Weapon25()` function in `GamepadTrigger.h` packs the parameters like this:
  ```
  byte[1] = (StartZone << 4) | (Amplitude & 0x0F)
  byte[2] = Behavior
  byte[3] = Trigger & 0x0F
  ```
  This **does not match** the real Sony spec (see above). The hardware
  receives a spurious bitmap concatenated from the 4-bit fields
  `StartZone` and `Amplitude` — and apparently either ignores such
  input or produces behavior close to the default regardless of the
  parameters. Confirmed experimentally: the same test
  values `(2, 8, 8, 0)` with the original packing give a weak
  deep click (like the "default"), and after fixing the packing — strong
  resistance over the whole trigger travel at maximum strength. The difference
  is reproducible and obvious.

- **There is a separate effect `Limited_Weapon` (0x12)** (community RE,
  not verified empirically).
  A different mode code (`0x12`), not 0x25. Uses raw direct packing
  (no bitmap): `byte[1]=startPosition`, `byte[2]=endPosition`,
  `byte[3]=strength`. The range checks are stricter: `startPosition >= 16`,
  `endPosition` within `[start, start+100]`. In the
  `dualsense-multiplatform` library it is **not implemented at all** — no
  `SetLimited_Weapon12()` and no mode handling. Not used yet
  in OpenChaos, not investigated, not tested. Mentioned for
  completeness.

- **Audit of ALL trigger effect functions in the library against the Nielk1 spec**
  (measured 2026-04-16). Most functions with bitmap packing
  (Bow22, Weapon25, MachineGun26, Machine27) are **broken the same way as
  Weapon25** — they don't build the correct bitmap, they write raw values or
  magic numbers. Only `Off`, `Resistance (0x01)`, `GameCube (0x02)`
  are implemented correctly (these are raw-packing effects). Galloping partially
  works (bitmap ok, feet encoding broken). Full audit —
  [`dualsense_lib_pr_notes.md`](../../../archive/new_game_devlog/dualsense_libs_reference/dualsense_lib_pr_notes.md), section 6.6
  and [`dualsense_protocol_reference.md`](dualsense_protocol_reference.md),
  section 4.1. **Practical consequence**: no complex effect of the library
  can be trusted without checking its packing against the spec.

- **The trigger feedback status byte exists in the input report and works**
  (measured 2026-04-15 after a local library patch).
  Byte layout: bits 0-3 = state nybble, bit 4 = effect-active flag.
  Offsets in the normalized buffer: R2 = `41`, L2 = `42`. Source of the
  offsets: nondebug/dualsense reverse-engineering. The behavior of
  bit 4 (act) was verified empirically on a DualSense over Bluetooth
  on Windows 11.

  - **bit 4 (act) — works as expected.** `act=1` exactly in the trigger's
    resistance zone (the motor is active), `act=0` the rest of the time.
    The transition `act: 1 → 0` happens **at the moment of the physical click**
    (or when the player lifts the finger off the trigger without reaching the click).
    This is a **direct signal from the hardware**, fire detection can be built
    without guessing from the r2 position.

  - **Clean click-detection logic**: the edge `act 1→0`
    together with r2 going up (rising) = the click physically
    happened. If r2 is falling at the same moment — it's a release, not
    a click.

- **The state nybble (bits 0-3) does NOT behave as described in the Nielk1
  gist** (measured 2026-04-15/16).
  The gist claims the values are `0` = before the zone, `1` = inside,
  `2` = after the zone. **On real hardware the values are 3-9** depending
  on the zone, not 0-2.

  After applying the patched Weapon25 packing (correct bitmap) it is visible
  that the nybble **changes in proportion to the trigger position inside the effect
  zone**: with the zone `[2,8]` the values go ~3 at idle, rise to 8
  when pressed through, 9 after the click. With the zone `[4,6]` the values are mostly 5-6,
  plus 9 after the click. So it is more of a
  position-in-zone indicator than the simple 3-state logic from the gist.

  Jitter is observed at idle — the values randomly jump between two
  neighbors, e.g. 2 and 3. This doesn't change the overall semantics, but
  means the nybble can't be used as an exact position indicator
  without smoothing. Empirical observations (DualSense BT, Windows):

  | State | Nybble value |
  |-----------|-----------------|
  | Idle, trigger fully released | mostly `5`, sometimes `4` |
  | Free travel of the trigger before the zone | `4`/`5`, pressing here has no effect |
  | In the resistance zone (act=1) | mostly `5`, occasionally `4` |
  | Pressing deeper, right before the click | `5` → `6` |
  | Very deep, just before the break | `7` sometimes flickers |
  | After the click, trigger pressed through | always `9` |
  | Lifting the trigger from pressed-through | `9` → sharply `7` (with a tactile micro-pulse of the motor) → `6` → `5` |
  | `8` | never observed |

  Since the nybble values don't match the documentation, for
  click detection **we use bit 4 (the act flag)**, not the nybble. The nybble
  can be studied further as an indicator of a finer motor state
  (e.g. the transition to `9` = "just fired, not yet
  re-armed"), but we don't need that yet.

## Feedback reporting depends on the effect family

- **"Full" effects report the `act` bit and the position nybble, the "simple" /
  "limited" variants don't** (measured 2026-04-17, Windows 11 Pro via
  F11 → DualSense → TRIGGERS tester of the input debug panel).

  Group A — **report** feedback status (both parts — act bit 4
  and nybble bits 0-3):
  - `Feedback` (0x21)
  - `Weapon` (0x25)
  - `Vibration` (0x26)
  - `Bow` (0x22)
  - `Machine` (0x27)
  - `Galloping` (0x23)

  Group B — **DON'T report** feedback status (neither act nor nybble):
  - `Simple_Feedback` (0x01)
  - `Simple_Weapon` (0x02)
  - `Simple_Vibration` (0x06)
  - `Limited_Feedback` (0x11)
  - `Limited_Weapon` (0x12)

  Group B effects physically work on the motor (the resistance
  / click / vibration can be felt), but the controller **doesn't send
  diagnostics** — bytes 0x29/0x2A stay in the idle state as if
  the effect were off.

- **Functionally there's no noticeable tactile difference between groups A/B** for
  effects of the same kind — Weapon / Simple_Weapon / Limited_Weapon
  feel the same in the hand with comparable parameters. The difference
  is effectively only the presence/absence of `act`+nybble in the input report.

  **Practical consequence**: for any logic that wants to know
  the moment an effect fires (fire detection via the edge
  `act 1→0`, progress indicators, etc.) — use
  the full-name effects from group A. The Simple/Limited variants are suitable
  only if the effect-active signal isn't needed.

## Behavior across controller revisions

- **The standard DualSense behaves the same on all revisions**
  (community knowledge).
  Sony standardized the adaptive trigger effects as part of the PS5
  platform API. All revisions CFI-ZCT1/CFI-ZCT1W etc. have the same
  trigger firmware. Empirical measurements (click point, click rate
  limit) are universal and don't depend on the specific controller.
  The DualSense Edge is a premium version with mechanically different triggers, but
  the same HID effects.

## HID transport

- **Bluetooth round-trip latency ≈ 7-30 ms** for the DualSense (community).
  Not measured on our specific controller, a well-known
  characteristic of BT HID.

- **R2 is sampled once per game tick (~30 Hz, ~33 ms)** (code).
  Intermediate values between ticks are not visible. Physical trigger movement
  faster than one tick is "instant" for us (0 → 254 in one poll).

## What we **don't know** and would like to measure

- The exact `r2` value at the moment of the physical click (the start_zone point).
  Now that the `act` bit works it can be done automatically: record r2
  at the moment of the `act: 1→0` transition with a rising r2.
- Whether there's a motor engagement delay after `mode=AIM_GUN`. Plan:
  a hardware delay test (see `weapon_haptic_and_adaptive_trigger.md`,
  not done yet, possibly overlaps with the rate-limit fact above).
- The real mapping of our parameters `Amplitude`/`Behavior`/`Trigger`
  to the spec's `endPosition`/`strength`. Can be checked by varying them
  one at a time in test mode and observing what changes to the touch.
- **Cross-platform / cross-transport validation of the feedback byte layout —
  DONE** (2026-04-15). All 6 combinations (3 OS × 2 transports)
  showed identical behavior:
  - ✅ DualSense BT + Windows 11 Pro
  - ✅ DualSense USB + Windows 11 Pro
  - ✅ DualSense BT + macOS
  - ✅ DualSense USB + macOS
  - ✅ DualSense BT + Steam Deck (Linux)
  - ✅ DualSense USB + Steam Deck (Linux)
  The offsets `41/42` and the layout `bit 4 = act, bits 0-3 = state` are
  universal. The patch is ready for a PR upstream.
