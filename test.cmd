@echo off
setlocal
cd /d "%~dp0"
if not exist build mkdir build
cl /nologo /utf-8 /std:c++20 /EHsc /O2 /MT /W4 /D_CRT_SECURE_NO_WARNINGS /DNOMINMAX /DPUBLIE /Isrc tests\test.cpp /Fo:build\tests.obj /Fe:build\tests.exe /link user32.lib || exit /b 1
cl /nologo /utf-8 /std:c++20 /EHsc /O2 /MT /W4 /WX /D_CRT_SECURE_NO_WARNINGS /DNOMINMAX /Isrc tests\controller_test.cpp /Fo:build\controller_test.obj /Fe:build\controller_test.exe /link user32.lib || exit /b 1
build\controller_test.exe || exit /b 1
cl /nologo /utf-8 /std:c++20 /EHsc /O2 /MT /W4 /WX /DNOMINMAX /Isrc tests\modfiles_test.cpp /Fo:build\modfiles_test.obj /Fe:build\modfiles_test.exe /link user32.lib || exit /b 1
build\modfiles_test.exe || exit /b 1
cl /nologo /utf-8 /std:c++20 /EHsc /O2 /MT /W4 /WX /D_CRT_SECURE_NO_WARNINGS /DNOMINMAX /DPUBLIE /Isrc tests\taille_test.cpp /Fo:build\taille_test.obj /Fe:build\taille_test.exe || exit /b 1
build\taille_test.exe || exit /b 1
cl /nologo /utf-8 /std:c++20 /EHsc /O2 /MT /W4 /WX /D_CRT_SECURE_NO_WARNINGS /DNOMINMAX /DPUBLIE /Isrc tests\verdict_test.cpp /Fo:build\verdict_test.obj /Fe:build\verdict_test.exe /link user32.lib || exit /b 1
build\verdict_test.exe || exit /b 1
cl /nologo /utf-8 /std:c++20 /EHsc /O2 /MT /W4 /WX /D_CRT_SECURE_NO_WARNINGS /DNOMINMAX /DPUBLIE /Isrc tests\inventaire_test.cpp /Fo:build\inventaire_test.obj /Fe:build\inventaire_test.exe /link user32.lib || exit /b 1
build\inventaire_test.exe || exit /b 1
cl /nologo /utf-8 /std:c++20 /EHa /O2 /MT /W4 /D_CRT_SECURE_NO_WARNINGS /DNOMINMAX /DPUBLIE /Isrc tests\largeur_test.cpp /Fo:build\largeur_test.obj /Fe:build\largeur_test.exe /link user32.lib gdi32.lib || exit /b 1
build\largeur_test.exe || exit /b 1
cl /nologo /utf-8 /std:c++20 /EHsc /O2 /MT /W4 /WX /D_CRT_SECURE_NO_WARNINGS /DNOMINMAX /Isrc tests\settings_test.cpp /Fo:build\settings_test.obj /Fe:build\settings_test.exe /link user32.lib || exit /b 1
build\settings_test.exe || exit /b 1
cd build
tests.exe "%~dp0tests\wardrobe.ini" || exit /b 1
tests.exe "%~dp0mods\UnderCoverCarry\UnderCoverCarry.default.ini" 223 || exit /b 1
tests.exe "%~dp0tests\reglages-1.0.2.ini" 223 || exit /b 1
exit /b 0
