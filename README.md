# Cockpit.PedalUnit

STM32F103C8T6 (Bluepill) 기반 가변저항 페달 유닛 펌웨어. 액셀, 브레이크, 클러치 3개의 페달을 ADC로 읽어 CAN 버스로 전송.

## 하드웨어

### MCU
- **MCU:** STM32F103C8T6 (Bluepill)
- **Clock:** HSI 8MHz → PLL x6 = 24MHz
- **Flash:** 64KB (사용량 ~17%)
- **RAM:** 20KB (사용량 ~9%)

### 핀아웃

| Pin | Function | Description |
|-----|----------|-------------|
| PA0 | ADC1_IN0 | Throttle (액셀 페달 가변저항) |
| PA1 | ADC1_IN1 | Brake (브레이크 페달 가변저항) |
| PA2 | ADC1_IN2 | Clutch (클러치 페달 가변저항) |
| PA9 | USART1_TX | UART TX (115200 baud, 디버그용) |
| PA10 | USART1_RX | UART RX |
| PA11 | CAN_RX | CAN 버스 수신 |
| PA12 | CAN_TX | CAN 버스 송신 |
| PC13 | LED | onboard LED (active-low, 상태 표시) |
| PC14 | OSC32_IN | LSE (32.768kHz, 외부 클럭) |
| PC15 | OSC32_OUT | LSE |
| PD0 | OSC_IN | HSE (8MHz, 외부 클럭) |
| PD1 | OSC_OUT | HSE |

### 가변저항 연결

각 페달의 가변저항은 다음과 같이 연결:
- **VCC:** 3.3V (STM32 VDD)
- **GND:** STM32 GND
- **Output:** 해당 ADC 핀 (PA0/PA1/PA2)

ADC는 12-bit resolution (0~4095), sampling time 41.5 cycles.

## CAN 프로토콜

CAN 버스: **500 kbps** (24MHz / (3 × 16) = 500k)

### 송신 메시지

| CAN ID | Name | DLC | Data Format | Period |
|--------|------|-----|-------------|--------|
| 0x200 | PEDAL_STATUS | 6 | `[Throttle u16 LE][Brake u16 LE][Clutch u16 LE]` | 10ms |
| 0x201 | PEDAL_RAW | 6 | `[Throttle u16 LE][Brake u16 LE][Clutch u16 LE]` | 10ms |

- **PEDAL_STATUS (0x200):** 8샘플 Moving average 필터링된 값
- **PEDAL_RAW (0x201):** Raw ADC 값 (디버그용)

### 데이터 포맷

Little-Endian 16-bit unsigned:
```
Byte 0-1: Throttle (0~4095, raw ADC)
Byte 2-3: Brake (0~4095, raw ADC)
Byte 4-5: Clutch (0~4095, raw ADC)
```

CarSimulatorUnit에서 `0~65535` 범위로 정규화하지만, raw ADC 값은 `0~4095` (12-bit).

## 펌웨어 기능

1. **ADC 순차 읽기:** 3개 채널 (PA0, PA1, PA2)을 순차적으로 읽음
2. **Moving Average 필터:** 8샘플 버퍼로 노이즈 감소
3. **CAN 송신:** 10ms 주기로 PEDAL_STATUS와 PEDAL_RAW 전송
4. **LED heartbeat:** 1초 주기 토글 (PC13)
5. **Error reporting:** LED blink 코드로 에러 단계 표시

## 빌드

### 요구사항
- ARM toolchain: `arm-none-eabi-gcc`
- CMake + Ninja

### 빌드 명령
```bash
cmake --preset Debug
cmake --build build/Debug
```

출력 파일: `build/Debug/Cockpit.PedalUnit.elf`

### Memory Usage
```
RAM:   1808 B / 20 KB (8.83%)
Flash: 11268 B / 64 KB (17.19%)
```

## 연동

[CarSimulatorUnit](https://github.com/BitByte08/CarSimulatorUnit)의 `PedalECUHandler`와 연동:

```csharp
// CAN 0x200 수신 → 정규화 (0.0~1.0)
Throttle = Normalize(rawThrottle, throttleMin, throttleMax);
Brake    = Normalize(rawBrake, brakeMin, brakeMax);
Clutch   = Normalize(rawClutch, clutchMin, clutchMax);
```

## 관련 프로젝트

- [CarSimulatorUnit](https://github.com/BitByte08/CarSimulatorUnit) - Unity 시뮬레이터
- [Cockpit.TransmissionShifterUnit](https://github.com/BitByte08/Cockpit.TransmissionShifterUnit) - 기어 변속 유닛
- [Cockpit.SteeringWheelUnit](https://github.com/BitByte08/Cockpit.SteeringWheelUnit) - 스티어링 휠 유닛

## License

MIT