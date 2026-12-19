# Building Spore Exclusive Click Fix

Use a Windows machine with Visual Studio 2022, the MSVC x86 tools and a Windows SDK. The game and mod are 32-bit. Run the commands below from the repository root in an **x86 Native Tools Command Prompt for VS 2022**.

## Tests without Spore

```bat
src\build.cmd test
```

The first executable tests coordinate scaling, button boundaries and fullscreen checks. The second uses a hidden Win32 window with simulated game and Direct3D interfaces. It covers focus loss, delayed display recovery, repeated Alt+Tab, the manual command and cleanup. Neither test launches the game.

## Build the DLL

1. Get the [Spore ModAPI SDK v2.5.588](https://github.com/Spore-Community/Spore-ModAPI/tree/v2.5.588) and the [Launcher Kit](https://launcherkit.sporecommunity.com/).
2. Set `SPORE_SDK` and `SPORE_KIT` to their absolute directories. Replace the sample paths below.
3. Build the SDK static library once. The mod also needs `mLibs\SporeModAPI.lib` from the Launcher Kit.

```bat
set "SPORE_SDK=C:\dev\Spore-ModAPI"
set "SPORE_KIT=C:\Games\SPORE ModAPI Launcher Kit"
msbuild "%SPORE_SDK%\Spore ModAPI\Spore ModAPI.vcxproj" /p:Configuration=Release /p:Platform=Win32
src\build.cmd
```

The script runs the tests and writes `src\SporeExclusiveClickFix.dll`. It compiles the original SDK allocator using a relative source path so that its `__FILE__` string does not embed a local profile path. It leaves the SDK and the game installation untouched.

## Package a release

From the same prompt, run the following command to test, rebuild and package the mod.

```bat
powershell -NoProfile -File .\CreateSporeMod.ps1
```

The `dist` directory contains the Easy Installer package, a ZIP for manual installation and SHA-256 checksums. Both archives contain the same DLL. The three-part version in `ModInfo.xml` uses `2.0.0` for the `v2.0` release.

## In-game check

Launch through ModAPI in native fullscreen and move the cursor across the upper and right edges of a menu button. Switch away and back twice with **Alt+Tab**. After each switch, wait two seconds and compare the hover threshold with the original one. Test a second button near another edge of the screen.

The `ExclusiveClickFix` lines in `SporebinEP1\spore_log.txt` record loading and automatic recalculation. For a diagnostic sample, run `fixmouse` and keep the mouse still for two seconds. When the game and display coordinates are comparable, the command logs relative differences before and after the recalculation. The actual hover and click positions are the final check.
