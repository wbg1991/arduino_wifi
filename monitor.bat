@echo off
set CLI=arduino-cli_1.4.1_Windows_64bit\arduino-cli.exe
set PORT=COM3

echo [시리얼 모니터] %PORT% / 115200 baud  (종료: Ctrl+C)
%CLI% monitor --port %PORT% --config baudrate=115200