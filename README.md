# Smart Power Monitoring System (C)

A software-based power monitoring simulator that runs entirely on your computer. No microcontroller or electrical hardware is required. The project connects mechatronics concepts with C programming through simulated sensors, power calculations, fault detection, and data logging.

The initial model uses DC power to keep the calculations simple and avoid AC power-factor complexity.

## Current progress

The current program generates 10 simulated sensor readings at approximately one-second intervals, then exits. Each reading includes:

- Voltage between 12 and 13 V.
- Current between 1 and 3 A.
- A Unix timestamp stored as `time_t`.

Random values are seeded when the program starts. Power calculations, alarms, CSV logging, statistics, and continuous monitoring are planned. Their source files are currently placeholders, as are the unit tests and Makefile.

## Build and run

Requirements: GCC and a POSIX environment such as Linux, macOS with GCC installed, or WSL. The current sampling loop uses `sleep()` from `<unistd.h>`.

From the project directory:

```bash
mkdir -p build
gcc -Wall -Wextra -Iinclude src/*.c -o build/smart_power_monitor
./build/smart_power_monitor
```

The program finishes after 10 readings. Press `Ctrl+C` to stop it early. The Makefile does not yet define build or test targets.

## Planned features

- Simulate voltage and current readings in normal and fault modes.
- Calculate instantaneous power and accumulated energy consumption.
- Detect overvoltage, undervoltage, and overcurrent using configurable thresholds.
- Generate warnings and track alarm states.
- Save timestamped readings to `data/readings.csv`.
- Display minimum, maximum, and average values.
- Run continuously at a fixed sampling interval.

## DC calculations

For each reading:

```text
Power (W) = Voltage (V) × Current (A)
Energy increment (Wh) = Power (W) × Elapsed time (seconds) / 3600
Total energy (kWh) = Sum of energy increments (Wh) / 1000
```

Each energy increment assumes the sampled power applies over that interval. Use measured elapsed time when implementing energy accumulation so timing delays are reflected in the result.

For example, 12.5 V at 2.0 A produces 25 W. Maintaining that power for one hour consumes 25 Wh, or 0.025 kWh.

## Project structure

```text
smart_power_monitor/
├── build/
├── data/
│   └── readings.csv
├── include/
│   ├── sensor.h
│   ├── power.h
│   ├── alarm.h
│   ├── monitor.h
│   └── file.h
├── src/
│   ├── main.c
│   ├── sensor.c
│   ├── power.c
│   ├── alarm.c
│   ├── monitor.c
│   └── file.c
├── tests/
│   ├── test_power.c
│   └── test_alarm.c
├── Makefile
└── README.md
```

Intended module responsibilities:

| Module | Responsibility |
| --- | --- |
| `sensor` | Generate simulated voltage, current, and timestamps. |
| `power` | Calculate power and accumulated energy. |
| `alarm` | Evaluate thresholds and manage warning and alarm states. |
| `monitor` | Coordinate sampling and maintain statistics. |
| `file` | Write readings to CSV and handle file errors. |
| `main` | Initialize the program and run the monitoring loop. |

## Two-week learning plan

| Day | Task | C skills |
| --- | --- | --- |
| 1 | Design sensor and reading structures | Structs, data types |
| 2 | Generate simulated voltage and current | Functions, random numbers |
| 3 | Calculate power and energy | Mathematics, floating point |
| 4 | Implement threshold detection | Conditions, enums |
| 5 | Implement alarm states | State machines |
| 6 | Run periodic sampling | Time functions |
| 7 | Integrate the monitoring engine | Modular programming |
| 8 | Save readings to CSV | File handling |
| 9 | Calculate statistics | Arrays, algorithms |
| 10 | Add normal and fault simulation modes | Simulation logic |
| 11 | Write unit tests | Testing |
| 12 | Handle invalid inputs and errors | Defensive programming |
| 13 | Improve Makefile and documentation | Build systems |
| 14 | Final testing and GitHub release | Portfolio preparation |

## Target terminal output

These examples illustrate the planned display for the DC simulator; they are not the current program's output. Fault thresholds will be chosen for the simulated voltage and current ranges.

Normal operation:

```text
=== Smart Power Monitor ===

Voltage:        12.5 V
Current:         2.0 A
Power:          25.0 W
Energy:       0.025 kWh

Status: NORMAL
Alarm: NONE
```

During a simulated fault:

```text
Voltage:        15.0 V
Current:         5.0 A

Status: FAULT
Alarm: OVERVOLTAGE
Alarm: OVERCURRENT
```

## Testing plan

The test files are currently empty. Planned checks include known power and energy calculations, threshold boundaries, simultaneous faults, and alarm recovery. Build and test commands will be added to the Makefile as those modules are implemented.

## License

This project is licensed under the [MIT License](LICENSE).
