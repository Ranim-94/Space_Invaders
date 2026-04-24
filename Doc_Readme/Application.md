# Application Class — Notes

## Table of Contents

- [Application Class — Notes](#application-class--notes)
  - [Table of Contents](#table-of-contents)
  - [Overview](#overview)
  - [Members](#members)
    - [m\_window](#m_window)
    - [m\_clock](#m_clock)
    - [m\_frame\_rate\_target](#m_frame_rate_target)
  - [Constructor and Initializer List](#constructor-and-initializer-list)
  - [run() Method](#run-method)
    - [Why m\_clock.restart() at the start of run()](#why-m_clockrestart-at-the-start-of-run)
    - [Frame Rate Timing Logic](#frame-rate-timing-logic)
    - [Logging the Estimated Frame Rate](#logging-the-estimated-frame-rate)

---

## Overview

`Application` is the top-level class that owns the SFML window, manages the game loop, and controls the frame rate timing. It lives in `Light_Years_Eng/core/Application.cpp`.

---

## Members

### m_window

```cpp
sf::RenderWindow m_window;
```

The SFML window. Initialized in the constructor's initializer list with a resolution of `1024x600` and title `"Light Years"`:

```cpp
m_window{sf::VideoMode({1024, 600}), "Light Years"}
```

The main game loop runs as long as `m_window.isOpen()` returns `true`.

---

### m_clock

```cpp
sf::Clock m_clock;
```

An SFML high-resolution clock used to measure elapsed time each frame. 

**Key behavior:** `sf::Clock` starts ticking **automatically upon construction** — no explicit initialization is needed. Since `m_clock` is a member of `Application` and is not listed in the initializer list, C++ **default-constructs** it automatically when the `Application` object is created. This means `m_clock` is already measuring time from the moment `Application` is instantiated in `main.cpp`.

---

### m_frame_rate_target

```cpp
float m_frame_rate_target;
```

The desired frame rate in frames per second. Initialized to `60.f`:

```cpp
m_frame_rate_target{60.f}
```

Used to compute `target_delta_time`:

```cpp
float target_delta_time = 1.f / this->m_frame_rate_target;  // = ~0.01666s
```

---

## Constructor and Initializer List

```cpp
Application::Application():
    m_window{sf::VideoMode({1024, 600}), "Light Years"},
    m_frame_rate_target{60.f}
{
    // m_clock is NOT listed here but is default-constructed
    // automatically, and begins ticking immediately.
}
```

Members not listed in the initializer list (like `m_clock`) are **default-constructed** by C++ automatically. For `sf::Clock`, its default constructor starts the clock, so `m_clock` is already running before `run()` is ever called.

---

## run() Method

### Why m_clock.restart() at the start of run()

```cpp
void Application::run(void){
    this->m_clock.restart();  // <-- discard startup elapsed time
    ...
}
```

Since `m_clock` starts ticking when `Application` is constructed, there is elapsed time accumulated between construction and the moment `run()` is called (object creation, other initialization work, etc.).

Without this `restart()`, the very first call to `m_clock.restart()` inside the loop would return that startup elapsed time — potentially causing **multiple ticks to fire immediately** at launch if the startup time exceeded `target_delta_time` (~16ms).

**Calling `m_clock.restart()` here discards all startup elapsed time and ensures the loop starts measuring cleanly from zero.**

> Note: On fast machines with minimal initialization, skipping this line still works because the startup time is negligible. But it is a correct defensive measure, especially for heavier initialization scenarios.

---

### Frame Rate Timing Logic

```cpp
float accum_time = 0;
float target_delta_time = 1.f / this->m_frame_rate_target;  // ~0.01666s at 60fps

while(this->m_window.isOpen()){

    // ... event polling ...

    accum_time += this->m_clock.restart().asSeconds();

    if(accum_time > target_delta_time){
        // one tick has elapsed — do game update here
        accum_time -= target_delta_time;
    }
}
```

Each loop iteration:
1. `m_clock.restart()` returns elapsed time since the last call and resets the clock.
2. That elapsed time is added to `accum_time`.
3. Once `accum_time` exceeds `target_delta_time`, a logical tick fires and `target_delta_time` is subtracted — the remainder carries over to the next iteration.

---

### Logging the Estimated Frame Rate

To log the estimated frame rate correctly, `accum_time` must be read **before** subtracting `target_delta_time`. After subtraction, `accum_time` holds only the tiny remainder — dividing `1.0f` by it gives a huge erroneous number.

**Wrong (logs near-zero remainder → huge numbers):**
```cpp
if(accum_time > target_delta_time){
    accum_time -= target_delta_time;       // remainder is near zero
    std::cout << 1.0f / accum_time;        // -> 256508, 543392, ...
}
```

**Correct (log before subtracting):**
```cpp
if(accum_time > target_delta_time){
    std::cout << 1.0f / accum_time;        // -> ~60
    accum_time -= target_delta_time;
}
```

This gives a value close to `60` as expected.
