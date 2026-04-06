@echo off
set /p IP=Arduino IP ют╥б (©╧: 192.168.0.100): 
tools\tcp_client\tcp_client.exe %IP%:8080
pause