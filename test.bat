@echo off
echo testing file: %1
build\a.exe %1 > t.asm
nasm t.asm
fc t %1