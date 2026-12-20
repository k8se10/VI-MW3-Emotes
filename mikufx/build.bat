@echo off
rem Run from a 64-bit Visual Studio command prompt.
cd /d "%~dp0"
cl /nologo /std:c++20 /EHsc /O2 /W4 /MT /LD /Fevi-miku-fx.asi plugin.cpp /link /NOLOGO
