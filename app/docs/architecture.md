# Smartwatch OS Architecture (LVGL + C++)

## 1) Overview

This document defines the system architecture for a smartwatch OS inspired by Android patterns, implemented with LVGL and C++.

### Design goals
- Clear separation of UI, logic, and system orchestration
- Deterministic input behavior from physical buttons
- Low memory and power overhead for embedded targets
- Safe lifecycle and crash recovery behavior
- Scalable app model (launcher apps, notification apps, services)

---

## 2) Layered Architecture

### A. HAL Layer (`watch/hal`)
Hardware abstraction for:
- Display + touch/input device registration
- Physical buttons (Up/Down/Enter/Esc)
- Sensor access (HR, accelerometer, etc.)
- Timers, RTC, vibration, battery, BLE bridge hooks
- Logging facility for low-level diagnostics (`watch/hal/logger`)

HAL exposes stable C/C++ interfaces so upper layers are hardware-agnostic.

HAL logging policy:
- Keep log API lightweight and usable from C and C++
- Support levels: Debug, Info, Warn, Error
- Route HAL bootstrap/device errors through logger for early visibility

Example usage:
```cpp
Log::set_default(Log::Level::kInfo);
const auto logger = Log::make("HAL");
logger.set_level(Log::Level::kDebug);
logger.info("a = %d", value);
```

### B. System Layer (`watch/system`)
Core OS orchestration:
- `ActivityManager`: owns activity stack and navigation flow
- `InputManager`: maps physical input to LVGL keys/system actions
- `PowerManager`: sleep/awake states and frame throttling policies
- `NotificationManager`: notification queue, routing, wake rules
- `AppRegistry`: installed app metadata and launch entry points

### C. Application Framework Layer
App runtime primitives:
- `App` (manifest-like container)
- `Activity` (logic controller + lifecycle)
- `Screen` (view-only LVGL composition)
- `Service` (background task execution)
- Event bus for decoupled communication

### D. UI Layer (LVGL)
- LVGL object tree per active screen
- Group-based focus navigation for button-only operation
- Theme/style policy controlled centrally to keep consistency

---

## 3) Core Runtime Components

## `System`
Responsibilities:
- Start/push/pop activities
- Keep exactly one active (resumed) activity
- Dispatch input to foreground activity/screen
- Handle global back behavior (`Esc`)

## `App`
Manifest-style metadata:
- `app_id`
- `name`
- `icon`
- `is_launcher`
- `is_noti`
- `default_activity_id`
- `permissions` (optional extension)

## `Activity`
Business and navigation logic unit.

Lifecycle contract:
- `onCreate()` → one-time initialization
- `onStart()` → becoming visible
- `onResume()` → entering foreground/interactable state
- `onPause()` → losing focus/foreground
- `onStop()` → no longer visible
- `onDestroy()` → cleanup and release

Owns or coordinates:
- Current `Screen`
- State for current flow
- Service interaction and event subscription

## `Screen`
UI-only layer.
- Creates LVGL root container (`lv_obj_t*`)
- Creates and owns focus group (`lv_group_t*`)
- Binds LVGL callbacks and translates to high-level events
- Must not contain business logic

## `Service`
Background worker unit for long-lived or periodic tasks.
Examples:
- Sensor polling
- BLE sync
- Alarm scheduling
- Notification fetch/transform

---

## 4) Input Model (Physical Buttons)

| Physical Button | LVGL Mapping  | Primary Action                     | System Intercept |
|-----------------|---------------|------------------------------------|------------------|
| Up              | `LV_KEY_PREV` | Move focus backward                | No               |
| Down            | `LV_KEY_NEXT` | Move focus forward                 | No               |
| Enter           | `LV_KEY_ENTER`| Trigger click on focused widget    | No               |
| Esc             | custom        | Back/close                         | Yes (`popActivity`) |

Rules:
- Up/Down/Enter route to active screen group
- Esc is processed by `System` first
- If stack has one activity, Esc goes to home or screen-off policy

---

## 5) Activity Stack & Navigation

### Start flow
1. Caller requests `System::startActivity(target_id)`
2. `ActivityManager` resolves factory from registry
3. Create activity instance
4. Call `onCreate()` once
5. Build screen and LVGL tree (`screen->onCreated()` or equivalent)
6. Push to stack
7. Transition lifecycle:
   - Previous top: `onPause()` / `onStop()` as needed
   - New top: `onStart()` then `onResume()`
8. Load UI (`screen->load()`)

### Back flow (`Esc`)
1. System receives Esc
2. Top activity gets optional consume callback (if needed)
3. If not consumed, `popActivity()`
4. Popped activity lifecycle: `onPause()` → `onStop()` → `onDestroy()`
5. Resume previous activity: `onStart()`/`onResume()` (depending on state)

---

## 6) Event Architecture

Use a lightweight event bus to reduce direct coupling:

Event categories:
- `ButtonEvent`
- `SensorEvent`
- `TimerEvent`
- `SystemEvent` (battery low, charging, sleep/wake)
- `NotificationEvent`

Guidelines:
- Activities subscribe/unsubscribe with lifecycle boundaries
- Services publish events; UI reacts through Activity mediation
- Avoid direct Screen ↔ HAL dependencies

---

## 7) Power & Memory Strategy

### Power
- Screen-off mode reduces LVGL refresh/update frequency
- Suspend non-critical services when idle
- Define wake sources (button press, alarm, notification)
- Battery thresholds trigger policy changes (sampling rate, brightness, sync)

### Memory
- Avoid dynamic churn in frequent UI paths
- Reuse LVGL objects for recurring screens where practical
- Prefer bounded containers for queues and recent notifications
- Enforce cleanup in `onDestroy()` and service stop hooks

---

## 8) Persistence & Recovery

Persistence contracts:
- Settings KV store (user/system preferences)
- App-scoped storage for app state
- Last-known navigation state for optional restore

Recovery:
- Watchdog integration for deadlock/hang protection
- Panic screen for fatal error context
- Safe mode after repeated startup crash (disable non-core apps)

---

## 9) Recommended Folder Ownership

- `watch/hal/` → hardware abstraction and board/simulator bindings
- `watch/system/` → managers (`ActivityManager`, `InputManager`, etc.)
- `watch/app/` (recommended to add) → app framework abstractions (`App`, `Activity`, `Screen`, `Service`)
- `ui/` → shared widgets/themes/style helpers

---

## 10) Non-Functional Constraints

- Single-threaded LVGL access unless strict synchronization is introduced
- Deterministic frame/input loop timing
- Fast startup (minimal boot path before first render)
- Graceful degradation under low battery and low memory

---

## 11) Minimal Contracts (Suggested)

```cpp
class IActivity {
 public:
  virtual ~IActivity() = default;
  virtual void OnCreate() = 0;
  virtual void OnStart() = 0;
  virtual void OnResume() = 0;
  virtual void OnPause() = 0;
  virtual void OnStop() = 0;
  virtual void OnDestroy() = 0;
};

class IScreen {
 public:
  virtual ~IScreen() = default;
  virtual void Build() = 0;
  virtual void Load() = 0;
};

class IService {
 public:
  virtual ~IService() = default;
  virtual void Start() = 0;
  virtual void Stop() = 0;
};
```

These interfaces are intentionally minimal and can be extended as implementation evolves.
