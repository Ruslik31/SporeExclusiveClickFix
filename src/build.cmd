@echo off
setlocal
cd /d "%~dp0"
if not defined VSINSTALLDIR call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if not defined SPORE_SDK set "SPORE_SDK=%CD%\..\spore-sdk"
if not defined SPORE_KIT set "SPORE_KIT=D:\SPORE ModAPI Launcher Kit"
set "EA=%SPORE_SDK%\EASTL-3.02.01"
set "CFLAGS=/nologo /std:c++17 /EHsc /O2 /MD /utf-8 /DWIN32 /D_WINDOWS /DNOMINMAX /DWIN32_LEAN_AND_MEAN"
cl %CFLAGS% /W4 /WX Tests.cpp /link /MACHINE:X86 /OUT:Tests.exe user32.lib
if not "%errorlevel%"=="0" exit /b 1
Tests.exe
if not "%errorlevel%"=="0" exit /b 1
cl %CFLAGS% /W4 /WX Integration.cpp /link /MACHINE:X86 /OUT:Integration.exe user32.lib comctl32.lib
if not "%errorlevel%"=="0" exit /b 1
Integration.exe
if not "%errorlevel%"=="0" exit /b 1
if "%1"=="test" exit /b 0
cl %CFLAGS% /W3 /DNDEBUG /D_USRDLL /DEXECUTABLE_TYPE=SPORE_STEAM /DPATCHED_SPORE=1 /I"%SPORE_SDK%\Spore ModAPI" /I"%SPORE_SDK%\Detours\include" /I"%EA%\include" /I"%EA%\test\packages\EABase\include\Common" /I"%EA%\test\packages\EAAssert\include" /I"%EA%\test\packages\EAStdC\include" /LD SporeExclusiveClickFix.cpp /link /OUT:SporeExclusiveClickFix.dll "%SPORE_SDK%\lib\Release\SporeModAPIBase.lib" "%SPORE_KIT%\mLibs\SporeModAPI.lib" user32.lib comctl32.lib /MACHINE:X86 /OPT:REF /OPT:ICF
exit /b %errorlevel%
