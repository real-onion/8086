@echo off
setlocal
cd /D "%~dp0"

set TEST_FILE=listing_0057_challenge_cycles

build\a.exe test\%TEST_FILE% > build\result.txt

more build\result.txt

REM fc test\%TEST_FILE%.txt build\result.txt
