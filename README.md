# FPS Booster

**FPS Booster** is a Geode mod for Geometry Dash 2.2091 by **danik**. It adds a small floating FPS readout during levels and an optional switch to enable Geometry Dash's built-in Low Detail Mode while a level is active. The circle opens the mod's Geode settings so the controls stay native to the loader's selected theme (Material-inspired blue HUD styling).

## Features

- Floating blue FPS circle with a live, half-second average FPS estimate.
- Tap the circle to open FPS Booster settings in-game.
- Optional **Low Detail Mode**: uses GD's own low-detail object variants when levels provide them. The mod temporarily turns on the game's performance-mode flag and restores the previous value on exit.
- Toggle the HUD and Low Detail Mode option in the regular Geode mod settings as well.
- Minimal per-frame work; the HUD is created in a level and hidden when disabled.

Low Detail Mode only changes objects that have a low-detail variant; levels without LDM variants may look and perform the same. The mod never changes hitboxes, object positions, level data, or gameplay logic. FPS improvements depend on the level and device.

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
