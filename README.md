# zb-qemu-tests

[![qemu-tests](https://github.com/BE-PH-5/zb-qemu-tests/actions/workflows/qemu-tests.yml/badge.svg)](https://github.com/BE-PH-5/zb-qemu-tests/actions/workflows/qemu-tests.yml)

Unit tests for sensor-handling logic from the ZotBins smart-bin project (UCI). The tests run on an **emulated ESP32 in QEMU**, with no hardware. GitHub Actions runs them automatically on every push and pull request.

## What it tests

`components/zb_logic` holds the hardware-independent parts of the sensor code: the math and byte-building, pulled out into plain C functions so they can be tested without a board.

| Function | What it does | Tests |
|---|---|---|
| `zb_hx711_sign_extend` | Turns the HX711 load-cell ADC's 24-bit two's-complement reading into a signed 32-bit value | Largest positive, -1, most negative (-2^23), junk in the top byte ignored |
| `zb_hx711_units` | (reading - tare) / counts-per-unit | 10000 counts at 420 counts/g = 23.8095 g |
| `zb_sonar_cm` | HC-SR04 echo time to distance (58 µs per cm) | 580 µs = 10 cm, 23200 µs = 400 cm |
| `zb_mcp_reg` | MCP23017 register address in BANK=1 mode | OLATA = 0x0A, GPIOB = 0x19 |
| `zb_mcp_pulse_bytes` | Builds the bytes written to the MCP23017 output latch for a timed pulse | 3-tick pulse gives `05 05 05 04`; empty and too-long pulses refused |

9 Unity tests in total.

## How it works

1. `main/test_main.c` is the firmware. It runs the 9 tests with Unity (ESP-IDF's C unit-test framework) and prints the results.
2. `pytest_zb_tests.py` uses [pytest-embedded](https://github.com/espressif/pytest-embedded) to build a flash image, boot it in Espressif's QEMU, and read the serial output. It passes only if the firmware reports exactly **9 tests and 0 failures**, so a deleted or skipped test also fails the run.
3. `.github/workflows/qemu-tests.yml` runs the same build and test inside Espressif's `espressif/idf:v6.1.1` Docker image on GitHub's Linux runners.

The CI was checked in both directions: a deliberately planted bug (sonar divisor 58 changed to 29) turned the run red with `test_sonar_cm: Expected 10 Was 20`, and reverting it turned it green again.

## Run it locally

Requirements: ESP-IDF v6.1.1 and Espressif's QEMU (`python $IDF_PATH/tools/idf_tools.py install qemu-xtensa`).

In an ESP-IDF terminal (on Windows: the ESP-IDF PowerShell), in this folder:

```
idf.py set-target esp32
idf.py build
pip install "pytest-embedded-idf~=2.0" "pytest-embedded-qemu~=2.0"
pytest pytest_zb_tests.py --embedded-services idf,qemu --target esp32 --app-path .
```

Expected: `1 passed`.

### Windows note: `conftest.py`

pytest-embedded-qemu (checked with 2.9.3 and 2.10.2) starts `esptool.py` by name. On Windows, pip installs it as `esptool.py.exe`, and Windows doesn't add `.exe` to a name that already has an extension, so the run fails with `FileNotFoundError: [WinError 2]`. `conftest.py` makes the plugin run `python -m esptool` instead, which works on every OS. It also registers the `qemu` marker and hides a harmless plugin warning.

## Limits

- **No real timing or electrical behavior.** QEMU checks logic, not timing. HX711 clocking, sonar echo timing and I2C/SPI signals still need real hardware and a logic analyzer.
- **The two MCP23017 tests follow the team's earlier I2C expander library.** The current ZotBins main board uses a different expander (MCP23S08 on SPI) with a different register map, so those tests will be rewritten once that design is final. The HX711 and sonar tests come from the chips' datasheets and don't depend on the board.
- Not yet run against a physical ESP32.

## License

MIT, see [LICENSE](LICENSE).
