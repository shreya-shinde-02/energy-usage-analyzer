# Energy Consumption & Usage Analyzer

**Engineering domain:** Energy / Utility Management
**Language:** C (C99), unit tests in C++ with Google Test

## Problem statement
Institutions such as colleges and factories have many electricity meters (labs, blocks, hostels, workshops).
Readings are often noted on paper or in scattered spreadsheets, so calculating units, bills and spotting
high-consumption areas is slow and error-prone.

## Proposed solution
A console application that stores meter readings, validates them, calculates units consumed and a tiered
electricity cost, classifies each meter as LOW / NORMAL / HIGH / CRITICAL, and produces a summary report.
Data is saved in a text file so it is available the next time the program runs.

## Features
- Add, search, update and delete meter records
- Input validation (ids, names, readings) with clear error messages
- Automatic calculation of units consumed, estimated cost (tiered tariff) and usage status
- Sort meters from highest to lowest consumption
- Filter meters by status (e.g. only CRITICAL)
- Summary report: total, average, highest consumer, count per status
- Load/save to `data/energy_records.txt`

## Functional requirements (summary)
| ID | Requirement |
|----|-------------|
| FR-01 | The system shall add a new meter record. |
| FR-02 | The system shall validate meter id, unit name and readings. |
| FR-03 | The system shall reject duplicate meter ids. |
| FR-04 | The system shall search a meter by id. |
| FR-05 | The system shall update the readings of a meter. |
| FR-06 | The system shall delete a meter record. |
| FR-07 | The system shall calculate units consumed and estimated cost. |
| FR-08 | The system shall determine the usage status of each meter. |
| FR-09 | The system shall sort meters by consumption (high to low). |
| FR-10 | The system shall filter meters by usage status. |
| FR-11 | The system shall generate a summary report. |
| FR-12 | The system shall load records from and save records to a file. |

Full list: `docs/project_proposal.md`.

## Software architecture
![Architecture](docs/architecture.png)

`main.c` only controls the flow. `ui.c` reads input safely. The other modules do the real work.

## Module descriptions
| Module | Files | Responsibility |
|--------|-------|----------------|
| main | `src/main.c` | Start, load data, menu loop, save on exit |
| ui | `src/ui.c`, `include/ui.h` | Read input safely, menu handlers, error messages |
| record | `src/record.c`, `include/record.h` | `EnergyRecord`, add / find / update / delete / sort |
| validation | `src/validation.c`, `include/validation.h` | Validate ids, names and readings |
| report | `src/report.c`, `include/report.h` | Units, cost, status, totals, printed reports |
| file_handler | `src/file_handler.c`, `include/file_handler.h` | Load and save the text file |

## Folder structure
```
energy-usage-analyzer/
|-- src/        main.c ui.c record.c validation.c report.c file_handler.c
|-- include/    common.h ui.h record.h validation.h report.h file_handler.h
|-- tests/      test_validation.cpp test_report.cpp test_record.cpp test_file_handler.cpp
|-- data/       energy_records.txt  sample_data.txt
|-- docs/       project_proposal.md  detailed_design.md  architecture.png  github_steps.md
|-- Makefile
|-- README.md
|-- .gitignore
`-- LICENSE
```

## C concepts used
Functions, structures (`EnergyRecord`, `RecordList`), enumerations (`UsageStatus`, `ErrorCode`), arrays,
strings, pointers, `const`, `#define` constants, file handling (`fopen`, `fgets`, `fprintf`, `sscanf`,
`fclose`), status/error codes, header guards.

## Coding standards followed
4-space indentation, no tabs in C files, meaningful verb-based function names (`findRecordById`),
UPPERCASE constants, one responsibility per function, pointer checks, header guards, no magic numbers,
no unsafe input functions (`fgets` + `strtol` only), compiled with `-Wall -Wextra -Wpedantic` with zero warnings.

## Prerequisites
- Linux / macOS / WSL with `gcc`, `g++`, `make`
- Google Test: `sudo apt install libgtest-dev` (Ubuntu/Debian)

## Build, run and test
```
make all      # build the application
make run      # build (if needed) and start the application
make test     # build and run the 20 unit tests
make clean    # remove the build folder
```
Run `make run` from the project root so the program finds `data/energy_records.txt`.

## Sample input
```
Enter choice: 1
Meter id (letters/digits/-/_): MTR006
Unit name (e.g. Lab-1): Gym
Previous reading (kWh): 100
Current reading (kWh): 700
Done.
```

## Sample output
```
Meter ID         Unit Name                Prev     Curr    Units   Cost(Rs) Status
--------------------------------------------------------------------------------
MTR001           Lab-1                    1000     1080       80     400.00 LOW
MTR002           Block-A                  2000     2250      250    1550.00 NORMAL
MTR003           Hostel                   5000     5420      420    3100.00 HIGH
MTR004           Workshop                 3000     3650      650    5700.00 CRITICAL
MTR005           Library                   800      950      150     850.00 NORMAL

===== ENERGY USAGE SUMMARY =====
Total meters          : 5
Total units (kWh)     : 1550
Average units (kWh)   : 310.00
Highest consumer      : MTR004 (Workshop) - 650 kWh
LOW / NORMAL / HIGH   : 1 / 2 / 1
CRITICAL alerts       : 1
================================
```

## Tariff and status rules
| Units (kWh) | Rate (Rs/unit) | Status |
|-------------|----------------|--------|
| 0 - 100 | 5 | below 100 = LOW |
| 101 - 300 | 7 | 100 - 300 = NORMAL |
| 301 - 500 | 10 | 301 - 500 = HIGH |
| above 500 | 12 | above 500 = CRITICAL |

## Unit-testing summary
20 tests (Google Test) covering `validateMeterReadings`, `isValidMeterId`, `calculateCost`,
`determineUsageStatus`, `addRecord`, `findRecordById`, `saveRecordsToFile` and `loadRecordsFromFile`.
Positive, negative and boundary cases (e.g. 99/100, 300/301, 500/501 units, equal readings, empty list).
Tests are independent and the temporary test file is removed after use.

## Error-handling summary
Every function that can fail returns an `ErrorCode` (`OK`, `ERR_INVALID_INPUT`, `ERR_DUPLICATE_ID`,
`ERR_NOT_FOUND`, `ERR_STORAGE_FULL`, `ERR_FILE_IO`, `ERR_NULL_POINTER`). The UI shows a readable message
for each. Bad numbers are re-asked, bad menu choices are rejected, and an invalid data file is ignored
with a message instead of crashing. All file operations are checked.

## Student information
- Name: <Your Name>
- Roll number: <Your Roll No>
- Division / Batch: <Your Division>
- GitHub repository: <https://github.com/your-username/energy-usage-analyzer>

## Known limitations
- Maximum 100 meters (`MAX_RECORDS`).
- Whole-number kWh readings only.
- One reading period per meter (no history of past months).
- Unit names may use only letters, digits, space, `-` and `_`.
- If the data file is invalid, the program starts empty and does not overwrite the file on exit (option 9 saves over it on purpose).

## Future enhancements
- Store monthly history per meter
- Export the report to CSV
- Configurable tariff slabs from a file
- Dynamic memory for unlimited records
