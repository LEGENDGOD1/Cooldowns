# Cooldowns (UE5 C++ Mini-Project)

A small Unreal Engine 5 C++ project I built to learn how to track ability cooldowns cleanly and hook them up to a radial sweep UI.

Instead of putting timers or Delay nodes in Blueprints for every skill, all cooldown tracking lives in one C++ component using world-clock timestamps. The UI widget reads that component and drives a radial sweep material and countdown number.

![Demo](docs/demo_cooldowns.gif)

## How the project is set up

The logic is split into two C++ classes, with UMG widgets and a UI material on top for how the bar looks on screen.

### C++ (`Source/Cooldowns/`)

- `CooldownComponent` (`UActorComponent`)
  Tracks cooldowns for any number of abilities using a `TMap<FName, float>` (`CooldownEndTimes`). Ticking is turned off (`bCanEverTick = false`) because it does not count down every frame. When an ability is cast, it saves `World->GetTimeSeconds() + CooldownDuration`. When checked later, it just compares the current world time to that saved end time.
  Includes `IsAbilityOnCooldown`, `StartAbilityCooldown`, `TryStartAbilityCooldown` (blocks resetting an active cooldown), `GetAbilityCooldownRemaining` (clamped at 0 so it never goes negative), `ReduceAbilityCooldown`, and `ClearAbilityCooldown`.

- `AbilitySlotWidget` (`UUserWidget`)
  C++ parent class for a single ability slot using `BindWidget` for `AbilityIconImage`, `CooldownSweepImage`, and `CooldownText`.
  - `InitializeSlot`: Saves the `CooldownComponent` pointer, `AbilityID`, `CooldownDuration` (clamped to at least `0.01f` to avoid dividing by zero), and sets the icon texture without resizing the 80x80 slot.
  - `NativeConstruct`: Grabs the dynamic material (`UMaterialInstanceDynamic`) from `CooldownSweepImage` and hides the sweep and text (`Collapsed`) on start.
  - `NativeTick`: Asks `CooldownComponent` for the remaining time. If it is above 0, it shows the sweep and text (`HitTestInvisible` so they do not block clicks), updates the material's `Progress` parameter (`Remaining / Duration`), and displays the time rounded up with `FMath::CeilToInt` (so 0.3s shows `1` instead of `0`). Once it hits 0, both hide again.

### Blueprints, UI, and Material

- `M_CooldownSweep`: UI Material with a `Progress` scalar parameter that draws the dark radial clock-sweep overlay.
- `WBP_AbilitySlot`: Widget Blueprint inheriting from `AbilitySlotWidget` with an empty EventGraph. Holds an 80x80 Size Box with the icon, sweep image, and countdown text stacked in an Overlay.
- `WBP_AbilityBar`: Container widget holding 3 `WBP_AbilitySlot` widgets in a Horizontal Box.
- `BP_TopDownCharacter`: Attaches `CooldownComponent`, spawns `WBP_AbilityBar` on `BeginPlay`, initializes all 3 slots (`A`, `W`, `D` with 6s, 13s, and 30s test cooldowns), and wires the keys to `TryStartAbilityCooldown`.

## Problems I ran into and fixed

- Spamming a key reset the cooldown: At first the keys called `StartAbilityCooldown` directly, which overwrote the saved end time in the `TMap`. Fixed it by adding `TryStartAbilityCooldown` to check `IsAbilityOnCooldown` first.
- No radial sweep showing: `CooldownSweepImage` originally had a flat color tint with no material assigned, so `GetDynamicMaterial()` returned null. Fixed by adding a null check for `CooldownMID`, wiring the `If` node into `Opacity` inside `M_CooldownSweep`, and assigning the material to the image.
- Stretched / duplicate widgets on screen: Accidentally spawned `WBP_AbilitySlot` directly into `Add to Viewport` (stretching it full screen) while also spawning `WBP_AbilityBar`. Fixed by only spawning `WBP_AbilityBar` and turning on `Size To Content` on the Horizontal Box.
- Stale pins after editing C++: Adding `TryStartAbilityCooldown` while the editor was open broke the `Cooldown` pin on `Initialize Slot` until I closed the editor and did a full rebuild.
- Header and `.cpp` mismatch: Added `InIcon` to `InitializeSlot` in `.h` but forgot to update the parameter list and `#include "Engine/Texture2D.h"` in `.cpp`.

## What I would improve next

- Give `WBP_AbilityBar` its own C++ parent class and move the input bindings and widget spawning out of `BP_TopDownCharacter` into C++ (`PlayerController` / `SetupPlayerInputComponent`).
- Connect `ReduceAbilityCooldown` and `ClearAbilityCooldown` to actual combat events or passives (they are written in C++ but not tested with gameplay mechanics in this mini-project).
- Replace `TMap` with a replicated `TArray` and use server world time if porting this to multiplayer later.

## Notes on my learning

This was one of my early Unreal C++ mini-projects, and the code here was later reused in my `Arena` prototype. I used Unreal docs, YouTube, and AI to learn Unreal-specific parts (like `TMap::Find` pointers, `BindWidget`, `UMaterialInstanceDynamic`, and widget visibility modes), while I assembled the files, built the material and widgets, and debugged the wiring and compile issues myself.

Parts I still find hard and am working on:
- Remembering exact Unreal syntax when I do not use it for a few days (macros, widget overrides, and include paths).
- Keeping `.h` and `.cpp` signatures and includes in sync when adding new parameters.
- Tracing how C++ components, Blueprints, and UMG widgets pass references to each other without drawing it out first.

https://github.com/user-attachments/assets/5b29bbe5-1a54-4f8e-8061-4f64c381337e

