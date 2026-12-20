# FPS Booster

**FPS Booster** is a Geode mod for Geometry Dash 2.2091 by **danik**. It adds a small floating FPS readout during levels and an optional switch to skip drawing particle-system effects. The circle opens the mod's Geode settings so the controls stay native to the loader's selected theme (Material-inspired blue HUD styling).

## Features

- Floating blue FPS circle with a live, half-second average FPS estimate.
- Tap the circle to open FPS Booster settings in-game.
- Optional **Reduce particle effects** mode: skips particle-system drawing only. It does not change object hitboxes, gameplay logic, or level data.
- Toggle the HUD and particle option in the regular Geode mod settings as well.
- Minimal per-frame work; the HUD is created in a level and hidden when disabled.

The particle option may help on levels that are heavy on particle effects. It cannot guarantee higher FPS on levels whose main bottleneck is object count, CPU-side game logic, or other rendering work. The mod deliberately does not remove or alter gameplay objects.

## Build and download

The GitHub Actions workflow builds Windows, macOS (Apple Silicon and Intel), iOS, Android 32-bit, and Android 64-bit targets, then combines them into one universal `.geode` package.

1. Open the repository's **Actions** tab.
2. Select **Build Geode Mod** and run it with **Run workflow**, or open a push-triggered run.
3. Download the **Build Output** artifact from the successful **Merge platform builds** job.
4. Extract the artifact if GitHub downloads it as a ZIP, then open the `.geode` file with Geode/Geometry Dash to install it.

For a local build, install Geode SDK **6.1.0** and build with Geode CLI, or configure CMake with `GEODE_SDK` pointing to the SDK directory.

## Compatibility

- Geometry Dash: **2.2091**
- Geode SDK: **6.1.0**
- C++: **23**
