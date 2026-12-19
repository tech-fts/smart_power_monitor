# Smart Power Monitoring System (C)

A modular DC power monitoring simulator that runs on your computer without a microcontroller or electrical hardware. It combines simulated sensors with power and energy calculations, threshold alarms, CSV logging, and running statistics.

## Build and run

Requires a C11 compiler, Make, and a POSIX environment such as Linux, macOS, or WSL. Python 3 is required for the integration tests.

```bash
make
make run
```

By default, monitoring runs continuously at one-second intervals and appends readings to `data/readings.csv`. Press `q` followed by Enter, `Ctrl+C`, or send `SIGTERM` to stop and close the CSV file. End-of-file on stdin disables keyboard input while monitoring continues at the configured interval.

For a finite run or a repeatable fault demonstration:

```bash
./build/smart_power_monitor --samples 10
./build/smart_power_monitor --fault --samples 8 --interval 0.5 --csv data/faults.csv
./build/smart_power_monitor --help
```

| Option | Behavior |
| --- | --- |
| `--samples N` | Stop after N readings; 0 means continuous (default). |
| `--interval SECONDS` | Sampling period, from 0.001 to 86400 seconds; default 1. |
| `--csv PATH` | Append to this CSV file; default `data/readings.csv`. Custom parent directories must already exist. |
| `--fault` | Cycle through normal, high voltage/current, low voltage, and recovered readings. |
| `--help` | Print usage and exit. |

Invalid arguments, invalid readings, and file or timing errors produce an error and a nonzero exit code.

## Features

- Random simulated voltage from 12–13 V and current from 1–3 A, seeded at startup.
- Instantaneous DC power and accumulated energy using measured monotonic elapsed time.
- Undervoltage, overvoltage, overcurrent, and high-power alarms, including simultaneous alarms.
- Alarm activation, changes, and clearing when readings return within thresholds.
- Readable local timestamps in the terminal and CSV.
- Running minimum, maximum, and average voltage, current, and power without storing the full history.
- CSV rows flushed after every reading, with one header when a file is created or empty.
- Periodic monitoring using monotonic deadlines. Missed slots are skipped rather than sampled in a burst.

Default alarm thresholds are defined in `default_monitor_config()` in `src/monitor.c`:

| Alarm | Trigger |
| --- | --- |
| Undervoltage | Voltage < 11.5 V |
| Overvoltage | Voltage > 13.5 V |
| Overcurrent | Current > 3.0 A |
| High power | Power > 30 W |

Equality with a threshold does not trigger its alarm. The default random readings can trigger the high-power alarm. `--fault` provides deterministic values to exercise the other alarms and recovery. All alarms clear immediately once their conditions clear; there is no hysteresis or latching. Thresholds are configurable through `MonitorConfig` in C, rather than command-line options.

## Power and energy

```text
Power (W) = Voltage (V) × Current (A)
Energy increment (Wh) = Previous power (W) × Elapsed time (seconds) / 3600
Energy (kWh) = Total energy (Wh) / 1000
```

The previous sample's power is held constant until the next sample. The first sample has zero accumulated energy. Energy and statistics reset each time the program starts, even when appending to an existing CSV. The interval after the final sample is not integrated. Energy measures simulated DC consumption and does not model AC power factor.

For example, holding 12.5 V at 2 A for one hour produces 25 W and consumes 25 Wh (0.025 kWh).

## Output and CSV

Each sample displays voltage, current, power, accumulated energy, alarm state, and running statistics. During the high-voltage/current phase of `--fault`, the display includes:

```text
Voltage: 15.00 V
Current: 5.00 A
Power: 75.00 W
Status: WARNING
Alarm: OVERVOLTAGE|OVERCURRENT|HIGH_POWER
```

CSV columns:

```csv
timestamp,voltage_v,current_a,power_w,energy_wh,alarms
2026-12-19 18:00:00,12.500000,2.000000,25.000000,0.000000000,NONE
```

Timestamps use the computer's local timezone. Multiple alarms use `|` within a single CSV field. Append only to files with this schema; use a fresh path for a separate session. Run one writer per CSV file.

## Project structure

```text
smart_power_monitor/
├── build/                  # Generated executables, objects, dependency files
├── data/                   # Runtime CSV logs
├── include/                # Public module interfaces
│   ├── sensor.h
│   ├── power.h
│   ├── alarm.h
│   ├── monitor.h
│   └── file.h
├── src/
│   ├── main.c              # Argument parsing and initialization
│   ├── sensor.c            # Random voltage, current, and timestamps
│   ├── power.c             # Power and energy calculations
│   ├── alarm.c             # Threshold checks and alarm formatting
│   ├── monitor.c           # Sampling, alarm transitions, and statistics
│   └── file.c              # CSV creation and append operations
├── tests/                  # C unit tests and Python integration tests
├── .gitignore
├── Makefile
└── README.md
```

Build artifacts and runtime CSV logs are ignored by Git. The Makefile rebuilds objects when their source or included headers change.

## Tests

```bash
make test
make clean
```

The suite covers power and energy calculations, invalid numeric inputs, threshold boundaries, simultaneous alarms and recovery, statistics, CSV headers and appends, finite sampling, closed stdin timing, keyboard and signal shutdown, invalid arguments, and file errors. Tests use temporary CSV files and do not overwrite project logs. `make clean` removes generated executables, objects, and dependency files; logs are retained.

## Two-week learning plan

| Day | Task | C skills |
| --- | --- | --- |
| 1 | Design sensor and reading structures | Structs, data types |
| 2 | Generate simulated voltage and current | Functions, random numbers |
| 3 | Calculate power and energy | Mathematics, floating point |
| 4 | Implement threshold detection | Conditions, enums |
| 5 | Implement alarm states | State transitions |
| 6 | Run periodic sampling | Time functions |
| 7 | Integrate the monitoring engine | Modular programming |
| 8 | Save readings to CSV | File handling |
| 9 | Calculate statistics | Running aggregates, algorithms |
| 10 | Add normal and fault simulation modes | Simulation logic |
| 11 | Write unit tests | Testing |
| 12 | Handle invalid inputs and errors | Defensive programming |
| 13 | Improve Makefile and documentation | Build systems |
| 14 | Final testing and GitHub release | Portfolio preparation |

## License

[MIT License](LICENSE).
