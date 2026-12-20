# FPS Booster

**FPS Booster** is a Geode mod for Geometry Dash 2.2091 by **danik**. Its floating Material-inspired dashboard shows live FPS, average frame time, and optionally the session peak. Tap the circular button to open the settings popup and customize the HUD and optimization options.

## Features

- Larger floating circular dashboard with a layered shadow, raised blue surface, and green/amber/red FPS status indicator.
- Live FPS estimate, optional milliseconds-per-frame, and optional session-peak FPS.
- Customizable dashboard size and FPS averaging interval.
- Tap the button to open FPS Booster's settings in-game; the regular Geode settings menu works too.
- Optional **Low Detail Mode**: uses GD's own low-detail object variants when levels provide them. The mod temporarily turns on the game's performance-mode flag and restores the previous value on exit.
- Optional **Ultra Low Graphics**: combines built-in LDM with hiding objects the level marks as decoration, background/midground visual effects, and glitter to reduce rendering work. Gameplay objects and collision logic are left in place.
- The HUD is hidden when disabled and keeps its chosen size inset from the screen edges.

Ultra Low Graphics is a best-effort optimization, not an FPS guarantee. It can make levels look much simpler, and the gain depends on the level, device, and the source of the slowdown. Both optimization toggles take effect when entering a level. Neither changes hitboxes, object positions, level data, or gameplay logic.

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
