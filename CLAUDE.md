# Arduino Nano ESP32 - WiFi TCP Server Project

## 프로젝트 개요
Arduino Nano ESP32를 이용한 WiFi TCP 서버 구현.
- TCP 클라이언트 명령으로 LED 제어
- 5초 주기로 연결된 모든 클라이언트에게 랜덤 숫자 브로드캐스트

## 환경
- 보드: Arduino Nano ESP32 (`arduino:esp32:nano_nora`)
- 포트: COM3
- Arduino CLI: `./arduino-cli_1.4.1_Windows_64bit/arduino-cli.exe`
- FQBN: `arduino:esp32:nano_nora`

## 디렉토리 구조
```
arduino_wifi/
├── arduino-cli_1.4.1_Windows_64bit/   # CLI 바이너리 (git 제외)
├── src/
│   └── wifi_tcp_server/
│       ├── wifi_tcp_server.ino        # 메인 스케치
│       └── secrets.h                  # WiFi 인증정보 (git 제외)
├── secrets.h.example                  # 인증정보 템플릿 (git 포함)
├── .gitignore
└── CLAUDE.md
```

## 빌드 & 업로드 명령어

```bash
# 컴파일
./arduino-cli_1.4.1_Windows_64bit/arduino-cli.exe compile \
  --fqbn arduino:esp32:nano_nora \
  src/wifi_tcp_server

# 업로드
./arduino-cli_1.4.1_Windows_64bit/arduino-cli.exe upload \
  --fqbn arduino:esp32:nano_nora \
  --port COM3 \
  src/wifi_tcp_server

# 시리얼 모니터 (115200 baud)
./arduino-cli_1.4.1_Windows_64bit/arduino-cli.exe monitor \
  --port COM3 \
  --config baudrate=115200
```

## TCP 프로토콜

### 클라이언트 → 서버 명령
| 명령 | 동작 |
|------|------|
| `LED_ON`  | 내장 LED 켜기 |
| `LED_OFF` | 내장 LED 끄기 |

### 서버 → 클라이언트 (5초 주기 브로드캐스트)
```
SENSOR:1234\n
```
1~9999 사이의 랜덤 숫자

## secrets.h 설정
`src/wifi_tcp_server/secrets.h` 파일을 직접 생성해야 합니다 (git 제외됨):
```cpp
#define WIFI_SSID "your_wifi_ssid"
#define WIFI_PASSWORD "your_wifi_password"
```

## 작업 지침
- 코드 수정 후 반드시 컴파일로 검증 후 업로드
- WiFi 인증정보는 절대 git에 커밋하지 않음 (`secrets.h`는 `.gitignore`에 포함)
- 시리얼 출력(115200 baud)으로 디버깅
- 최대 동시 접속 클라이언트: 4개
- TCP 포트: 8080
