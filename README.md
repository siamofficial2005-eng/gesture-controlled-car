# Gesture-Controlled Car

Wireless hand-gesture RC car built with two Arduino Uno boards. An **MPU6050** on the glove measures hand tilt, an **NRF24L01** radio sends a one-byte command, and the car's **L298N** driver turns it into motion.

![Gesture-controlled car](docs/images/car-side.jpg)

## Gallery
| | |
|---|---|
| ![Car, front view](docs/images/car-front.jpg) | ![Car, rear view](docs/images/car-rear.jpg) |
| *4WD chassis with Arduino Uno and L298N driver* | *Dual battery packs for motor and logic power* |

![Bench setup](docs/images/setup-overview.jpg)
*Bench setup during development: glove-side Arduino connected to the laptop, car in the background.*

## Features
- Tilt-based control: forward, backward, left, right, stop
- 2.4 GHz wireless link (NRF24L01, 250 kbps, channel 100)
- Failsafe: car stops if no signal for 300 ms
- Transmitter hardened against I2C hangs (timeout + watchdog)
- Auto-calibration on startup
- Diagnostic sketches for the I2C bus and the radio link

## How it works
```mermaid
flowchart LR
    A[MPU6050<br/>pitch / roll] --> B[Glove Arduino<br/>threshold logic]
    B -->|NRF24L01<br/>1-byte command| C[Car Arduino]
    C --> D[L298N driver]
    D --> E[Motor A]
    D --> F[Motor B]
```

| Gesture | Angle | Command |
|---|---|---|
| Tilt forward | pitch < -15 deg | `1` Forward |
| Tilt backward | pitch > +15 deg | `2` Backward |
| Tilt left | roll < -15 deg | `3` Left (spin) |
| Tilt right | roll > +15 deg | `4` Right (spin) |
| Level | within thresholds | `0` Stop |

## Hardware
| Qty | Part |
|---|---|
| 2 | Arduino Uno |
| 1 | MPU6050 (GY-521) |
| 2 | NRF24L01 module |
| 2 | 10-100 uF capacitor (one per NRF24L01) |
| 1 | L298N motor driver |
| 2 | DC gear motors + chassis |
| 1 | 7-12 V battery pack for motors |
| 1 | Power source for the glove Arduino (USB / 9 V) |

## Wiring

> **NRF24L01 VCC must go to 3.3 V, never 5 V.** Place a capacitor across VCC and GND at the module.

### Glove (transmitter)
| NRF24L01 | Uno | | MPU6050 | Uno |
|---|---|---|---|---|
| VCC | 3.3V | | VCC | 5V |
| GND | GND | | GND | GND |
| CE | D9 | | SDA | A4 |
| CSN | D10 | | SCL | A5 |
| SCK | D13 | | AD0 | GND |
| MISO | D12 | | | |
| MOSI | D11 | | | |

### Car (receiver)
| NRF24L01 | Uno | | L298N | Uno |
|---|---|---|---|---|
| VCC | 3.3V | | ENA | D3 (PWM) |
| GND | GND | | IN1 | D4 |
| CE | D9 | | IN2 | D5 |
| CSN | D10 | | IN3 | D6 |
| SCK | D13 | | IN4 | D7 |
| MISO | D12 | | ENB | D8 |
| MOSI | D11 | | GND | GND |

Motor power: battery (+) to L298N `VMS`, battery (-) to L298N `GND` **and** Arduino GND. Remove the ENA/ENB jumpers on the L298N.

## Software setup
1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Install libraries via **Tools > Manage Libraries**:
   - `RF24` by TMRh20
   - `MPU6050_light` by rfetick
3. Flash `firmware/transmitter/transmitter.ino` to the glove Arduino.
4. Flash `firmware/receiver/receiver.ino` to the car Arduino.
5. Power the glove with the sensor **flat and still** until the serial monitor prints `Done! Tilt to drive.`

## Repository layout
```
firmware/
  transmitter/   glove firmware (MPU6050 + NRF24L01)
  receiver/      car firmware (NRF24L01 + L298N)
  tests/         i2c_scanner, nrf24_tx_test, nrf24_rx_test
docs/
  troubleshooting.md
  images/        project photos
```

## Tuning
Edit in `transmitter.ino`: `T_FWD`, `T_BWD`, `T_LEFT`, `T_RGT` (sensitivity).
Edit in `receiver.ino`: `MOTOR_SPEED`, `TURN_SPEED` (0-255).

## Troubleshooting
See [docs/troubleshooting.md](docs/troubleshooting.md). Quick checks:
- Radio `[FAIL]`: check 3.3 V + capacitor, then run the tests in `firmware/tests/`.
- Motors dead: `VMS` needs its own supply and a shared ground.

## Known limitations
- `ENB` is on D8, which has no hardware PWM on the Uno, so Motor B speed is effectively on/off. Move ENB to D5 (and IN2 to D8) for true speed control.
- One-way link: no feedback from the car to the glove.
- The ultrasonic sensor and servo mounted on the chassis are not used by this firmware yet.

## Roadmap
- [ ] Proportional speed from tilt angle
- [ ] Two-way telemetry (battery, signal)
- [ ] Gesture smoothing / dead-zone filtering
- [ ] Custom PCB for the glove

## License
MIT, see [LICENSE](LICENSE).

## Author
Sarker Md Siam, AI & Computer Engineering, Tongmyong University.
