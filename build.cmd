@echo off
setlocal
cd /d "%~dp0"
where cl >nul 2>nul || (echo Run in an x64 Native Tools Command Prompt for VS 2022. & exit /b 1)
if not exist build mkdir build
if not exist out\mods mkdir out\mods
set "F=/nologo /std:c++20 /utf-8 /EHsc /O2 /MT /W4 /D_CRT_SECURE_NO_WARNINGS /DNOMINMAX /DPUBLIE /LD"
cl %F% src\carry.cpp /Fo:build\carry.obj /link /OUT:out\mods\UnderCoverCarry.asi /IMPLIB:build\carry.lib user32.lib || exit /b 1
dumpbin /nologo /exports "out\mods\UnderCoverCarry.asi" | findstr /R /C:" ViceHookOnLoad$" >nul || (echo Missing ViceHookOnLoad export & exit /b 1)
if not exist out\6mods mkdir out\6mods
cl %F% /DMOD_MODULE=L\"UnderCoverCarry.asi\" src\kerosene_link.cpp /Fo:build\link.obj /link /OUT:out\6mods\UnderCoverCarryKerosene.asi /IMPLIB:build\link.lib || exit /b 1
xcopy "mods" "out\mods" /I /E /Y /Q >nul || exit /b 1
echo Ready in out
exit /b 0
