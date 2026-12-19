# Spore Exclusive Click Fix

[Download the latest release](https://github.com/Ruslik31/SporeExclusiveClickFix/releases/latest) · [Читать по-русски](README.ru.md)

Fixes offset mouse clicks and hover highlights after Alt+Tab in Spore: Galactic Adventures. It recalculates the game's mouse coordinates after fullscreen is restored. It keeps native fullscreen and does not change your resolution or refresh rate.

## Install

1. Close Spore. You need **Spore: Galactic Adventures** and the [Spore ModAPI Launcher Kit](https://launcherkit.sporecommunity.com/).
2. Download `SporeExclusiveClickFix-v2.0.zip` from Releases and extract `SporeExclusiveClickFix.dll` into the launcher's `mLibs` folder. Replace the old DLL if present.
3. Start the game with the ModAPI Launcher. The fix runs automatically when you return to the game. If clicks are still offset, open the console with **Ctrl+Shift+C** and enter `fixmouse`.

To uninstall, close the game and remove only this mod's DLL from `mLibs`.

## Compatibility

Tested on Windows with the Steam build of Galactic Adventures (3.1.0.22). Other builds have not been tested in-game. ReShade is not required. The fix only runs in native fullscreen.

## Build and test

Use an x86 Native Tools command prompt for Visual Studio 2022. From `src`, run `build.cmd test` to run the Windows tests without the game. To compile the DLL, set `SPORE_SDK` to a built checkout of the [Spore ModAPI SDK v2.5.588](https://github.com/Spore-Community/Spore-ModAPI/tree/v2.5.588), set `SPORE_KIT` to the Launcher Kit directory, then run `build.cmd`. The script does not install the DLL.
