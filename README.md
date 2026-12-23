# STM32 실습

STM32F411 보드에서 GPIO, 인터럽트, 통신, 센서·디스플레이 제어를 직접 코드로 작성하며 학습한 내용을 정리한 실습 기록입니다.

## 학습 내용

- **GPIO 제어** — 디지털 입출력, LED 및 버튼 제어
- **인터럽트** — 외부 인터럽트와 콜백 함수 처리
- **UART 통신** — PC와 보드, 보드와 보드 사이의 메시지 송수신
- **UART DMA 수신** — Receive-to-Idle과 `HAL_UARTEx_RxEventCallback()`, Enter·Backspace 입력 처리
- **I2C 통신** — 장치 주소 검색 및 레지스터 읽기·쓰기
- **ADC** — 아날로그 값 변환 및 내부 온도 측정
- **센서** — DHT11 온습도, MPU6050 가속도·자이로
- **디스플레이** — LCD1602, SSD1306 OLED 출력
- **STM32CubeMX·HAL** — 핀·클럭 설정 및 HAL 드라이버 활용

## 폴더 구성

| 폴더 | 내용 |
|---|---|
| [MyApp/ap](./MyApp/ap/) | 센서 값을 읽어 LCD·OLED에 표시하는 메인 동작 |
| [MyApp/hw](./MyApp/hw/) | GPIO, UART, I2C, ADC, 센서, 디스플레이 드라이버 |
| [Core](./Core/) | STM32CubeMX 초기화 코드와 `main.c` |
| [Drivers](./Drivers/) | CMSIS 및 STM32F4 HAL 라이브러리 |
| [cmake](./cmake/) | CMake 빌드 설정 |

## 사용 환경

C, STM32F411, STM32CubeMX, STM32CubeIDE, STM32 HAL, CMake
