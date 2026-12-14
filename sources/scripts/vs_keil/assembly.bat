@echo off

set isMake=0
set isBuild=0

rem Locate MSBuild in the installed Visual Studio
set "_MSBUILD_=MSBuild.exe"
set "_VSWHERE_=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%_VSWHERE_%" goto MSBUILD_READY
for /f "usebackq delims=" %%i in (`"%_VSWHERE_%" -latest -products * -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe`) do set "_MSBUILD_=%%i"
:MSBUILD_READY

if "%1" equ "make"  set isMake=1 &                 goto MAKING
if "%1" equ "build" set isBuild=1 &                goto MAKING
if "%1" equ "full"  set isMake=1 & set isBuild=1 & goto MAKING
goto HINT

:MAKING
if %isMake%==0 goto BUILDING
echo Making Visual Studio version...
cd ../..
rmdir generated\Keil /s /q
cd scripts/vs_keil
@echo on
cmake ../../CMakeLists.txt -B../../generated/Keil -G "Visual Studio 18 2026" -A Win32
@echo off

:BUILDING
if %isBuild%==0 goto EXIT
@echo on
"%_MSBUILD_%" ../../generated/Keil/S8-54.slnx -p:Configuration=Debug -clp:ErrorsOnly;WarningsOnly -nologo /m
@echo off
goto EXIT

:HINT
echo.
echo Using assembly.bat:
echo                    assembly.bat [make^|build^|full]
echo.
goto EXIT

:EXIT
