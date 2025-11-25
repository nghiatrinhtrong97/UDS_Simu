@echo off
echo Building DoIP Client Simulator...

REM Ensure output directory exists
if not exist bin mkdir bin

g++ -std=c++17 -o bin/doip_client.exe main.cpp src/DoIPClient.cpp src/UdsCommands.cpp -Iinclude -lws2_32

if %errorlevel% equ 0 (
    echo Build successful! Executable is in bin/doip_client.exe
) else (
    echo Build failed.
)
