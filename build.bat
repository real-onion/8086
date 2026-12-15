@echo off
setlocal
cd /D "%~dp0"

if not exist .\build mkdir .\build
pushd .\build

clang -Wl,/STACK:8388608 -g ../src/8086_main.cpp -D _CRT_SECURE_NO_WARNINGS=1

REM call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
REM call cl -Zi -EHsc -GR- -F268435456 -Fea.exe -Gm- -Od -Oi -MT -W2 -nologo ../src/8086_main.cpp  gdi32.lib user32.lib winmm.lib opengl32.lib

popd
