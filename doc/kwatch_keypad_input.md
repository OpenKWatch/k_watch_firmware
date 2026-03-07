# KWatch LVGL Keypad Input (Event Mode)

## Goal
Create an out-of-tree driver `kwatch,lvgl-keypad-input` to replace `zephyr,lvgl-keypad-input` without modifying Zephyr sources, and reduce idle power by avoiding timer-based keypad polling.

## Why This Saves Power
- Default LVGL indev mode is timer mode (`LV_INDEV_MODE_TIMER`), which wakes periodically.
- Event mode (`LV_INDEV_MODE_EVENT`) pauses indev read timer and reads only when a key event arrives.
- For watch use-cases with long idle periods, this usually reduces wakeups and current draw.

## Scope
- Copy only keypad + common logic from `zephyr/modules/lvgl/input/`.
- Ignore pointer/button/encoder drivers.
- Register your own compatible and init path.

## Proposed File Layout
- `k_watch_firmware/drivers/lvgl_input/CMakeLists.txt`
- `k_watch_firmware/drivers/lvgl_input/Kconfig`
- `k_watch_firmware/drivers/lvgl_input/kwatch_lvgl_common_input.h`
- `k_watch_firmware/drivers/lvgl_input/kwatch_lvgl_common_input.c`
- `k_watch_firmware/drivers/lvgl_input/kwatch_lvgl_keypad_input.h`
- `k_watch_firmware/drivers/lvgl_input/kwatch_lvgl_keypad_input.c`
- `k_watch_firmware/dts/bindings/input/kwatch,lvgl-keypad-input.yaml`

## Integration Wiring
1. Add subdirectory in `k_watch_firmware/drivers/CMakeLists.txt`:
```cmake
add_subdirectory_ifdef(CONFIG_KWATCH_LVGL_INPUT lvgl_input)
```
2. Source Kconfig in `k_watch_firmware/drivers/Kconfig`:
```kconfig
rsource "lvgl_input/Kconfig"
```
3. In `k_watch_firmware/drivers/lvgl_input/Kconfig`, add:
```kconfig
menu "KWatch LVGL Input"

config KWATCH_LVGL_INPUT
	bool "KWatch LVGL input drivers"
	depends on LVGL && INPUT
	default y

config KWATCH_LVGL_KEYPAD_INPUT
	bool "KWatch LVGL keypad input"
	depends on KWATCH_LVGL_INPUT
	default y

config KWATCH_LVGL_KEYPAD_INPUT_MSGQ_COUNT
	int "Keypad queue message count"
	default 8
	depends on KWATCH_LVGL_KEYPAD_INPUT

endmenu
```

## Devicetree Migration
1. Create binding `k_watch_firmware/dts/bindings/input/kwatch,lvgl-keypad-input.yaml` using Zephyr keypad binding as template.
2. In board DTS (`k_watch_firmware/boards/boards/k_watch/k_watch/k_watch.dts`), change:
```dts
compatible = "zephyr,lvgl-keypad-input";
```
to:
```dts
compatible = "kwatch,lvgl-keypad-input";
```
3. Keep properties the same (`input`, `input-codes`, `lvgl-codes`, optional `display`).

## Driver Design (Event Mode)
1. Copy Zephyr logic for code mapping + msgq buffering.
2. After creating/registering indev, set event mode:
```c
lv_indev_set_mode(common_data->indev, LV_INDEV_MODE_EVENT);
```
3. On input callback:
- Map key code.
- Push `lv_indev_data_t` into msgq.
- Submit a work item (not ISR direct call).
4. In work handler:
- `lvgl_lock();`
- `lv_indev_read(common_data->indev);`
- `lvgl_unlock();`

## Thread Safety Rules
- Do not call `lv_indev_read()` from ISR.
- Prefer a dedicated `k_work` or `k_work_delayable` per device.
- Protect LVGL calls with `lvgl_lock()/lvgl_unlock()` when mutex is enabled in your config.
- Keep read callback non-blocking (`k_msgq_get(..., K_NO_WAIT)`).

## Minimal Flow
1. GPIO/button interrupt -> Zephyr input event.
2. `kwatch_lvgl_keypad_process_event()` enqueues translated LVGL key event.
3. Driver submits work.
4. Work calls `lv_indev_read()` once in LVGL context.
5. LVGL consumes queue item and updates focused widget/group.

## Suggested Implementation Order
1. Copy and rename `lvgl_common_input.*` and `lvgl_keypad_input.*` into `drivers/lvgl_input/`.
2. Replace DT compat macros from `zephyr_lvgl_keypad_input` to `kwatch_lvgl_keypad_input`.
3. Add event-mode switch in init.
4. Add work item trigger path in keypad event callback.
5. Add DTS binding + DTS compatible update.
6. Build and verify key press/release behavior.
7. Measure idle current before/after.

## Validation Checklist
- Build succeeds with no Zephyr tree modifications.
- `kwatch,lvgl-keypad-input` node probes and registers.
- Key press/release works for all mapped keys.
- No LVGL API called from ISR context.
- Idle wakeups reduced vs old driver.
- Long press/repeat behavior still correct.

## Notes
- Keep old Zephyr keypad node disabled or removed to avoid double registration.
- If events are dropped, increase `CONFIG_KWATCH_LVGL_KEYPAD_INPUT_MSGQ_COUNT`.
- If UI thread ownership differs in your app, run work on the same context that safely calls LVGL.
