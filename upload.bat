@echo off
set CLI=arduino-cli_1.4.1_Windows_64bit\arduino-cli.exe
set FQBN=arduino:esp32:nano_nora
set PORT=COM3
set SKETCH=src\wifi_tcp_server

echo [1/2] 컴파일 중...
%CLI% compile --fqbn %FQBN% %SKETCH%
if %errorlevel% neq 0 (
    echo [오류] 컴파일 실패
    pause
    exit /b 1
)

echo.
echo [2/2] 업로드 중...
%CLI% upload --fqbn %FQBN% --port %PORT% %SKETCH%
if %errorlevel% neq 0 (
    echo [오류] 업로드 실패
    pause
    exit /b 1
)

echo.
echo [완료] 업로드 성공
pause
