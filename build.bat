@echo off
mkdir build 2>nul
pushd build
cl -FC -Zi ..\src\win32_clock.cpp user32.lib gdi32.lib d2d1.lib kernel32.lib
popd