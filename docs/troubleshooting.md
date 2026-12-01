# Troubleshooting

| Symptom | Cause | Fix |
|---|---|---|
| Motors don't move, Serial prints fine | `VMS` not powered | Connect a 7-12 V supply to `VMS`/`GND` on the L298N and share GND with the Arduino |
| Motors don't move, supply connected | Enable jumpers still on `ENA`/`ENB` | Remove jumpers; wire ENA/ENB to Arduino PWM pins |
| `MPU6050 not found` | Wiring or address | Run `firmware/tests/i2c_scanner`; expect `0x68`. Check SDA->A4, SCL->A5, AD0->GND |
| Every transmit prints `[FAIL]` | NRF24L01 brown-out | Add 10-100 uF capacitor across NRF24L01 VCC/GND; confirm VCC is on **3.3 V** |
| `[FAIL]` persists with capacitor | Receiver off / mismatched settings | Run both radio tests in `firmware/tests/`; channel, data rate, address must match |
| Roll/pitch drifts over time | Gyro drift | Re-power with the sensor flat to recalibrate |
| Arduino freezes, motors keep spinning | I2C hang | Transmitter sketch has I2C timeout + watchdog; receiver stops motors after 300 ms without a signal |
| Right motor ignores speed value | Pin 8 (ENB) is not PWM on Uno | Move ENB to a PWM pin (3, 5, 6) and update `receiver.ino` |
