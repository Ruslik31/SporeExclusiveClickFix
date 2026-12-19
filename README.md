# Spore Exclusive Click Fix

[**Download .sporemod**](https://github.com/Ruslik31/SporeExclusiveClickFix/releases/latest/download/SporeExclusiveClickFix.sporemod) · [Releases](https://github.com/Ruslik31/SporeExclusiveClickFix/releases) · [По-русски](README.ru.md)

Fixes a bug in **Spore: Galactic Adventures** where buttons highlight or register clicks away from the cursor after **Alt+Tab**. The mod recalculates mouse coordinates when the game returns to native fullscreen. Your resolution and refresh rate stay the same.

## Install

1. Close Spore and download [SporeExclusiveClickFix.sporemod](https://github.com/Ruslik31/SporeExclusiveClickFix/releases/latest/download/SporeExclusiveClickFix.sporemod).
2. Open **Spore ModAPI Easy Installer** from the [Launcher Kit](https://launcherkit.sporecommunity.com/) and select the file as downloaded.
3. Start Galactic Adventures with **Spore ModAPI Launcher** and keep fullscreen enabled.

The fix runs automatically. To check it, move the cursor across the edge of a button, switch away with **Alt+Tab**, return and try the same edge again. Allow about two seconds for the display to settle.

If clicks still miss, press **Ctrl+Shift+C**, type `fixmouse` and press Enter. To [report a problem](https://github.com/Ruslik31/SporeExclusiveClickFix/issues), include your game version, resolution and the `ExclusiveClickFix` lines from `SporebinEP1\spore_log.txt`.

<details>
<summary>Manual installation and removal</summary>

Use one installation method. For a manual install, close Spore and extract only `SporeExclusiveClickFix.dll` from the [release ZIP](https://github.com/Ruslik31/SporeExclusiveClickFix/releases/latest) into the Launcher Kit’s `mLibs` folder. Replace the previous copy if present.

To uninstall, close Spore and use **Spore ModAPI Easy Uninstaller**. For a manual install, remove only `SporeExclusiveClickFix.dll` from `mLibs`.

</details>

## Compatibility

Requires Windows, Galactic Adventures, Spore ModAPI 2.5.588 or later and native Direct3D 9 fullscreen. Tested in-game on Steam 3.1.0.22 at 1920×1080. Other editions remain untested. ReShade is optional.

[Build and test](https://github.com/Ruslik31/SporeExclusiveClickFix/blob/main/BUILD.md) · [GPL-3.0](LICENSE) · [Third-party notices](THIRD-PARTY-NOTICES.txt)
