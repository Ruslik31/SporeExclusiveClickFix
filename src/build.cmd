@echo off
setlocal
cd /d "%~dp0" || exit /b 1

if not defined VSCMD_ARG_TGT_ARCH (
    call :initVS
    if errorlevel 1 exit /b 1
)
if /i not "%VSCMD_ARG_TGT_ARCH%"=="x86" (
    echo Use the x86 Native Tools Command Prompt for Visual Studio 2022.
    exit /b 1
)

set "CFLAGS=/nologo /std:c++17 /EHsc /O2 /MD /utf-8 /DWIN32 /D_WINDOWS /DNOMINMAX /DWIN32_LEAN_AND_MEAN"
cl %CFLAGS% /W4 /WX Tests.cpp /link /MACHINE:X86 /OUT:Tests.exe user32.lib || exit /b 1
Tests.exe || exit /b 1
cl %CFLAGS% /W4 /WX Integration.cpp /link /MACHINE:X86 /OUT:Integration.exe user32.lib comctl32.lib || exit /b 1
Integration.exe || exit /b 1
if /i "%~1"=="test" exit /b 0

if not exist "%SPORE_SDK%\lib\Release\SporeModAPIBase.lib" (
    echo Set SPORE_SDK to an absolute path to the built ModAPI SDK.
    exit /b 1
)
if not exist "%SPORE_KIT%\mLibs\SporeModAPI.lib" (
    echo Set SPORE_KIT to an absolute path to the Launcher Kit directory.
    exit /b 1
)
set "EA=%SPORE_SDK%\EASTL-3.02.01"
set "INCLUDE=%SPORE_SDK%\Spore ModAPI;%SPORE_SDK%\Detours\include;%EA%\include;%EA%\test\packages\EABase\include\Common;%EA%\test\packages\EAAssert\include;%EA%\test\packages\EAStdC\include;%INCLUDE%"

rem The SDK allocator passes __FILE__ to Spore. Compile that same SDK file
rem by relative name to keep the developer's local path out of the DLL.
set "ALLOCATOR=%CD%\Allocator.obj"
pushd "%SPORE_SDK%\Spore ModAPI" || exit /b 1
cl /nologo /c /W3 /sdl /O2 /Oi /Oy- /DWIN32 /DNDEBUG /D_LIB /D_UNICODE /DUNICODE /EHsc /MD /GS /Gy /Zc:inline /Fo"%ALLOCATOR%" SourceCode\Allocator.cpp
set "RESULT=%errorlevel%"
popd
if not "%RESULT%"=="0" exit /b %RESULT%

lib /nologo /out:SdkAllocator.lib Allocator.obj || exit /b 1
cl %CFLAGS% /W3 /DNDEBUG /D_USRDLL /LD SporeExclusiveClickFix.cpp /link /OUT:SporeExclusiveClickFix.dll ^
  SdkAllocator.lib "%SPORE_SDK%\lib\Release\SporeModAPIBase.lib" "%SPORE_KIT%\mLibs\SporeModAPI.lib" ^
  user32.lib comctl32.lib /MACHINE:X86 /OPT:REF /OPT:ICF
exit /b %errorlevel%

:initVS
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "VSTOOLS="
if exist "%VSWHERE%" for /f "usebackq delims=" %%i in (
    `"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`
) do set "VSTOOLS=%%i\VC\Auxiliary\Build\vcvars32.bat"
if not defined VSTOOLS (
    echo Install Visual Studio 2022 with MSVC x86 tools or use an x86 developer prompt.
    exit /b 1
)
call "%VSTOOLS%" >nul
exit /b %errorlevel%
