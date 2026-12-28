@echo off
rem build.cmd [dll|test]   Nothing given builds both. Needs Visual Studio 2022 Build Tools (C++).
setlocal
set VS=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools
if not exist "%VS%" for /f "delims=" %%i in ('"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -property installationPath') do set VS=%%i
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
cd /d %~dp0
if "%1"=="" (call :part dll && call :part test) else call :part %1
exit /b %errorlevel%
:part
if not exist out\%1 mkdir out\%1
set F=/nologo /std:c++20 /O2 /MT /EHsc /W3 /utf-8 /permissive- /D_CRT_SECURE_NO_WARNINGS /DNOMINMAX /DWIN32_LEAN_AND_MEAN /Isrc\motorsport /Fo:out\%1\
set M=src\motorsport\audio\engine_voice.cpp src\motorsport\audio\game_voice.cpp src\motorsport\stock_engine.cpp src\motorsport\audio\wasapi_output.cpp
if "%1"=="dll" cl %F% /LD /Fe:out\brz_sound.dll src\sound.cpp %M% user32.lib ole32.lib uuid.lib
if "%1"=="test" cl %F% /DSOUND_TEST /Fe:out\test.exe tests\test.cpp %M% user32.lib ole32.lib uuid.lib
exit /b %errorlevel%
