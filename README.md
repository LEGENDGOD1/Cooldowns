# UE5 C++ Ability Cooldown System (`Cooldowns`)

A standalone Unreal Engine 5 C++ cooldown engine and 3-slot HUD prototype built to handle independent, non-ticking ability timers with live radial UI sweeps, countdown text, and C++-enforced spam protection.

## Architecture

* **`UCooldownComponent` (C++ Actor Component):**
  * Uses a `TMap<FName, float>` (`CooldownEndTimes`) compared against `GetWorld()->GetTimeSeconds()` for $O(1)$ lookups with **`PrimaryComponentTick.bCanEverTick = false`** (zero per-frame component tick overhead).
  * Exposes `IsAbilityOnCooldown`, `GetAbilityCooldownRemaining`, `StartAbilityCooldown`, `TryStartAbilityCooldown`, `ReduceAbilityCooldown`, and `ClearAbilityCooldown` to both C++ and Blueprints.
  * Keeps cooldown reset protection in C++ via `TryStartAbilityCooldown`, preventing accidental timer resets when inputs are spammed.
* **`UAbilitySlotWidget` (C++ `UUserWidget`):**
  * Binds directly to UMG Designer elements (`AbilityIconImage`, `CooldownSweepImage`, `CooldownText`) via `UPROPERTY(meta = (BindWidget))`.
  * Dynamically swaps slot icons (`SetBrushFromTexture`), drives a radial wipe material (`M_CooldownSweep`) through a `UMaterialInstanceDynamic` (`Progress` scalar parameter), and collapses the overlay/text automatically when the ability is ready.
* **`WBP_AbilityBar` & `BP_TopDownCharacter`:**
  * Displays three independent ability slots (`A` = 6s, `W` = 13s, `D` = 30s) initialized in sequence on `BeginPlay` and triggered via `TryStartAbilityCooldown`.

## Problems Faced & How They Were Solved

* **Cooldown Resetting on Input Spam:** Wiring key events straight into `StartAbilityCooldown` overwrote the active timestamp on every press. Rather than relying on repetitive Blueprint `Branch` checks, I moved the guard into C++ with `TryStartAbilityCooldown`, keeping `StartAbilityCooldown` available only for intentional forced resets.
* **All Three Slots Sharing One Timer:** Early wiring connected all three slot references (`Ability A`, `W`, `D`) into a single `Initialize Slot` node and left two execution pins unchained. Splitting them into three sequential `Initialize Slot` calls with unique `FName` IDs (`A`, `W`, `D`) gave each slot independent tracking.
* **Stale Blueprint Pins After C++ Header Edits:** Adding `TryStartAbilityCooldown` to `CooldownComponent.h` caused existing Blueprint nodes to reject the `Cooldown` component wire. Performing a clean Visual Studio rebuild (with the Editor closed) and refreshing nodes resolved the `REINST_` class mismatch.
* **Missing Radial Sweep Animation:** The cooldown overlay toggled visibility and counted down, but did not spin because `CooldownSweepImage` had a flat tint instead of a Material, causing `GetDynamicMaterial()` to return `nullptr`. Building a UI-domain radial material (`M_CooldownSweep`) driven by a `Progress` parameter fixed the sweep.
* **Distorted Icon Colors & Texture Artifacts:** Imported ability icons initially rendered with missing reds (shifting warm tones to teal/blue) due to a leftover cyan test tint on `AbilityIconImage`. Resetting both `Brush -> Tint` and `Color and Opacity` to pure white, setting compression to `Uncompressed (RGBA8)` (`Texture Group: UI`), and verifying `sRGB` restored true artwork colors.
* **UMG Layout & Positioning:** Widgets initially clipped in the top-left corner until Canvas Panel anchors and container hierarchy (`Canvas Panel` vs. `Horizontal Box`) were aligned properly.
* **Git Ignoring Demo Video:** `.gitignore` excluded `*.mp4` files by default, hiding the demo recording from `git status` until explicitly force-staged (`git add -f`).

## Key Takeaways & What I Learned

* **Own the Rules in C++, Keep Blueprints Thin:** Putting state guards (like preventing cooldown resets) in C++ eliminates an entire class of human-error bugs in Blueprints as a project scales.
* **Separate `.h` Contracts from `.cpp` Implementation:** Designing clean function signatures first—distinguishing read-only `const` queries (`BlueprintPure`) from state-mutating actions (`BlueprintCallable`)—makes C++/Blueprint integration predictable.
* **Timestamp Math Beats Per-Frame Ticking:** Storing end-timestamps in a `TMap` instead of decrementing floats in `TickComponent` keeps the cooldown system lightweight and easy to extend with cooldown-reduction (`ReduceAbilityCooldown`) or instant-refresh mechanics.
* **Debugging Across the Full Stack:** Tracking a bug from a visual symptom on screen back through UMG hierarchy, Material nodes, Blueprint execution flow, and C++ header/source alignment builds real intuition for how Unreal Engine's systems talk to each other.

## Demo

https://github.com/LEGENDGOD1/Cooldowns/raw/main/Cooldowns.mp4
