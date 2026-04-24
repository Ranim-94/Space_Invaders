
# Entry Point and Project Separation

## Table of Contents

- [Entry Point and Project Separation](#entry-point-and-project-separation)
  - [Table of Contents](#table-of-contents)
  - [Context](#context)
  - [Project Separation Part 1: Creating a Library](#project-separation-part-1-creating-a-library)
    - [Step 1: Set `Light_Years_Eng` as a Static Library Project](#step-1-set-light_years_eng-as-a-static-library-project)
    - [Step 2: Add a Project Reference](#step-2-add-a-project-reference)
    - [Step 3: Add the Include Path](#step-3-add-the-include-path)
    - [Step 4: Add the Library to the Linker](#step-4-add-the-library-to-the-linker)
    - [Step 5: Verify Build Order](#step-5-verify-build-order)
  - [Project Sepration Part 2: Entry Point](#project-sepration-part-2-entry-point)
    - [The Design Goal](#the-design-goal)
    - [The `extern` Declaration](#the-extern-declaration)
    - [`Entery_Point.cpp` — The Engine's `main()`](#entery_pointcpp--the-engines-main)
    - [The Game Side — Fulfilling the Contract](#the-game-side--fulfilling-the-contract)
    - [Full Runtime Flow](#full-runtime-flow)
    - [Entry\_Point.cpp a different implementation](#entry_pointcpp-a-different-implementation)
      - [Clarification on Polymorphism and Object Slicing](#clarification-on-polymorphism-and-object-slicing)
    - [Summary Table](#summary-table)

---

## Context

This document contains an explanation about transitioning from having only executable project, to have 2 projects: 
1. engine project, which compiled to a **library** and not an executable
2. game project: which is the final executable, and it relies on the library in point 1.

The final strcture is shown in [Figure 1](#fig1)


<div id="fig1">
<img src="../Figures_VsCode/Entry_Point/engine_game_project_separation.png" alt="Widget Types" width="450">
<p><strong>Figure 1:</strong> Entry Point and Project Separation</p>
</div>

## Project Separation Part 1: Creating a Library

This section explains how to configure Eclipse so that `Light_Years_Eng` compiles as a static library, and how to link it into the `Space_invader_game` project.

### Step 1: Set `Light_Years_Eng` as a Static Library Project

In the `Light_Years_Eng` project (if not already done):
1. Right-click the project → **Properties**
2. Go to **C/C++ Build → Settings**
3. Under **Artifact**, set **Artifact Type** to `Static Library`
4. The output will be something like `libLight_Years_Eng.a`

### Step 2: Add a Project Reference

In the `Space_invader_game` project:
1. Right-click the project → **Properties**
2. Go to **C/C++ General → Paths and Symbols**
3. Under the **References** tab → check `Light_Years_Eng`

This ensures Eclipse builds the library before the game project.

### Step 3: Add the Include Path

Still in `Space_invader_game` **Properties**:
1. **C/C++ General → Paths and Symbols → Includes tab**
2. Click **Add...** → enter the path to the library headers, e.g.:
   ```
   ${workspace_loc}/Light_Years_Eng
   ```

### Step 4: Add the Library to the Linker

1. Go to **C/C++ Build → Settings → GCC C++ Linker → Libraries**
2. In **Libraries (`-l`)** → click **Add** → enter:
   ```
   Light_Years_Eng
   ```
   *(Eclipse resolves this to `libLight_Years_Eng.a` automatically)*
3. In **Library search path (`-L`)** → click **Add** → enter the path to the `.a` output, e.g.:
   ```
   ${workspace_loc}/Light_Years_Eng/Debug
   ```

### Step 5: Verify Build Order

1. Go to **Project → Properties → Project References**
2. Ensure `Light_Years_Eng` is checked — this guarantees it is compiled first before the game project.

After this setup, Eclipse will automatically rebuild the static library when it changes and link it into the `Space_invader_game` binary.

---

## Project Sepration Part 2: Entry Point

### The Design Goal

The purpose of the entry point pattern is that the **engine owns `main()`**, and the game programmer never writes one. The game project only provides game-specific logic, and the engine takes care of driving the application loop.

### The `extern` Declaration

In `Entery_Point.h` (engine side):

```cpp
extern ly::Application* GetApplication();
```

Breaking this down:

```cpp
extern   ly::Application*   GetApplication  (void);
  │              │                │            │
  │              │                │            └─ takes no arguments
  │              │                └─ function name
  │              └─ return type: a POINTER to an object of type Application
  └─ defined elsewhere (in the game project)
```

- `extern` tells the compiler: *"This function exists, but its definition lives in another translation unit (another `.cpp` file)."*
- Since `GetApplication()` is **never defined inside the engine**, `extern` is the engine's contract to the outside world: *"whoever uses this engine must provide this function."*
- The return type `ly::Application*` is simply a **pointer to an instance of the `Application` class**, which lives in the `ly` namespace.

### `Entery_Point.cpp` — The Engine's `main()`

```cpp
#include "Entery_Point.h"
#include "framework/Application.h"

int main() {
    ly::Application* app = GetApplication();  // calls into the game
    app->run();                               // engine drives the loop
    delete app;                               // engine controls lifetime
}
```

- `app` is declared as `Application*` (a pointer), but it actually points to a game-specific subclass (e.g. `Game_App`).
- A **pointer** is required here for two reasons:
  1. **Polymorphism** — so that `app->run()` correctly calls overridden methods in the subclass. Using a plain value (`Application app = ...`) would cause **object slicing**, losing all game-specific data.
  2. **Lifetime control** — the engine explicitly calls `delete app`, giving it full control over when the object is destroyed.

### The Game Side — Fulfilling the Contract

The game programmer implements `GetApplication()` once:

```cpp
// somewhere in Space_invader_game
ly::Application* GetApplication() {
    return new ly::Game_App{};
}
```

Where `Game_App` inherits from `Application`:

```cpp
// GameApplication.h
namespace ly {
    class Game_App : public Application {
        // game-specific logic here
    };
}
```

### Full Runtime Flow

```
main()  [Engine — Entery_Point.cpp]
  └─► calls GetApplication()        ← defined by the GAME project
        └─► returns new Game_App{}  (subclass of Application)
  └─► calls app->run()              ← engine drives the application loop
  └─► calls delete app              ← engine cleans up
```

### Entry_Point.cpp a different implementation

Suppose that instead of `ly::Application*`, the engine used the concrete subclass type directly:

```cpp
ly::Game_App* app = GetApplication();  // using the subclass type
app->run();
delete app;
```

This would **technically work** — `run()` and all virtual calls would still dispatch correctly since `Game_App` inherits everything from `Application`. However, it **breaks the architecture** for the following reason:

`Entery_Point.cpp` lives in the **engine**. If it referenced `ly::Game_App` directly, the engine would need to `#include "GameApplication.h"` from the **game project** — meaning the engine now depends on the game. The dependency arrow flips the wrong way:

```
❌ Wrong:   Engine ──depends on──► Game
✅ Correct: Game   ──depends on──► Engine
```

By using `ly::Application*`, the engine only knows about its own class, and `Game_App` is completely invisible to it:

```cpp
// Engine only knows this:
ly::Application* app = GetApplication();  // returns "something that IS-A Application"
app->run();                               // engine doesn't care what subclass it is
```

> **Key insight:** The engine works against the `Application` interface only. The game can be *any* subclass, and `Entery_Point.cpp` never needs to change. This means multiple games (`Space_invader_game`, `PlatformerGame`, etc.) can all reuse the same engine without modifying a single line of engine code.

#### Clarification on Polymorphism and Object Slicing

`run()` is **not virtual** — it always executes the engine's loop. The polymorphism matters for the **virtual methods called from inside `run()`**, such as `render()`:

```cpp
// Application.h
void run(void);            // NOT virtual — always the engine's loop
virtual void render(void); // virtual — game overrides this
```

Inside `run()`, the call to `render()` dispatches to the game's version via virtual dispatch:

```
app->run()
  └─► while (window.isOpen())
        └─► render()   ← virtual call → dispatches to Game_App::render() ✅
```

**Object slicing** would only be a problem if you used a plain value instead of a pointer:

```cpp
// ❌ Object slicing — Game_App's overrides are lost
Application app = *GetApplication();
app.run();  // render() calls Application::render(), NOT Game_App::render()
```

When `app` is a value (not a pointer or reference), only the `Application` part is copied — the `Game_App` overrides are **sliced off** and permanently lost.

---

### Summary Table

| File | Project | Role |
|---|---|---|
| `Entery_Point.cpp` | Engine | Contains `main()` — owns the entry point |
| `Entery_Point.h` | Engine | Declares `extern GetApplication()` — the contract |
| `GameApplication.h` | Game | Defines `Game_App` subclass |
| `GameApplication.cpp` | Game | Implements `GetApplication()` — fulfills the contract |

This pattern is known as the **Hollywood Principle**: *"Don't call us, we'll call you."* The engine calls into the game, not the other way around.

