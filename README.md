# Lights Out

A handheld 3x3 Lights Out puzzle game built around an ATtiny1616. Nine LEDs show the grid and nine buttons toggle cells. Pressing a button flips that cell and its up, down, left and right neighbours. Turn every light off to win.

![Assembled board](hardware/lights_out.jpg)

## How it plays

1. On power up the board waits for a first button press. The timing of that press seeds the random generator, so every game starts differently.
2. The puzzle is scrambled by applying a few random moves to a solved grid, which guarantees it can be solved. If the scramble happens to land on a solved grid, one extra move is applied.
3. Press buttons to toggle cells. Each press toggles the pressed cell and its orthogonal neighbours.
4. When all LEDs are off, the grid blinks four times and a new game starts.

Between presses the MCU sits in idle sleep and wakes on a pin change from the button matrix.

## Hardware

- MCU: ATtiny1616 at 1 MHz
- 9 illuminated pushbuttons, each with its own LED. The LEDs are on separate GPIOs (PB0 to PB5, PC0 to PC2) and the switches form a 3x3 matrix: columns driven on PA1 to PA3, rows read on PA4 to PA6 with internal pull-ups
- Powered by a CR2032 cell through a slide power switch
- Debug UART transmit pin on PA7 (software UART, 9600 baud)
- Programmed over UPDI using another MCU as a jtag2updi programmer

### Bill of materials

| Ref | Part | Qty |
| --- | --- | --- |
| U1 | ATtiny1616, SOIC-20 | 1 |
| SW2 to SW10 | 6 mm illuminated pushbutton (LED and switch in one) | 9 |
| SW1 | Slide switch, power | 1 |
| BT1 | CR2032 coin cell holder (Keystone 1060) | 1 |
| R1 to R9 | 3.3 kOhm resistor, 2010 SMD | 9 |
| R10 | 1 kOhm resistor, 2010 SMD | 1 |
| C1 | 10 uF radial capacitor | 1 |
| J1 | 1x3 pin header, programming (UPDI) | 1 |
| J2 | 1x2 pin header, debug UART | 1 |

The KiCad schematic and PCB are in [`hardware/`](hardware/) (`lights_out.kicad_sch`, `lights_out.kicad_pcb`). They were made with KiCad 9.

## Firmware

The firmware is C using the Arduino core for megaAVR through PlatformIO.

| File | Purpose |
| --- | --- |
| `src/main.c` | Entry point, runs `game_init()` then loops on `game_update()` |
| `src/game.c` | Grid state, scramble, win animation |
| `include/game_logic.h` | Hardware free move logic, shared by the firmware and the PC tests |
| `src/io.c` | LED output, debounced button matrix scan, sleep and wake, debug UART |
| `include/config.h` | Pin assignments and tunable constants |

The grid is stored as a 9 bit mask in a `uint16_t`, with bit `row * 3 + col` representing each cell. A solved board is `0x0000`.

### Build and flash

Install [PlatformIO](https://platformio.org/), then from the `firmware/` folder:

```
pio run
pio run -t upload
```

The default environment is `ATtiny1616` and uploads with `jtag2updi`. Change `upload_protocol` and the upload port in `platformio.ini` if you use a different UPDI programmer.

### Tests

The move logic is separate from the hardware code, so it runs on a PC. From the `firmware/` folder:

```
make -C tests_host
```

This builds and runs checks for corner, edge and center moves, move order, out of range input and solvability of a scrambled grid. It needs only `gcc` and `make`.

### Configuration

Gameplay and timing values live in `include/config.h`:

- `GAME_INIT_RANDOM_MOVES`: number of scramble moves at the start of a game
- `WINNING_NUM_BLINKS` and `WIN_BLINK_DELAY_MS`: win animation
- `BUTTON_DEBOUNCE_SAMPLES` and `BUTTON_SAMPLE_DELAY_MS`: button debouncing
- `DEBUG_MODE`: when set to 1, runs an LED test at startup and makes buttons toggle LEDs directly, which is useful for checking the board

## Repository layout

```
firmware/   PlatformIO project and host side tests (tests_host/)
hardware/   KiCad schematic, PCB and a photo of the board
```
