# Detailed Software Design - Energy Consumption & Usage Analyzer

## 1. Software architecture
Layers (see `docs/architecture.png`):

| Layer | Module |
|-------|--------|
| User interface | `main.c`, `ui.c` |
| Business logic / data management | `record.c` |
| Validation | `validation.c` |
| Calculation and report generation | `report.c` |
| File storage | `file_handler.c` |

Dependencies: `main -> ui, file_handler, report, record`; `ui -> record, report, validation`;
`record -> validation, report`; `file_handler -> record`; `report -> record` (types only).

## 2. Module design
| Module | Source / header | Purpose | Public functions | Errors returned |
|--------|-----------------|---------|------------------|-----------------|
| main | `src/main.c` | Control flow | `main` | - |
| ui | `src/ui.c` / `include/ui.h` | Input and menu handlers | `displayMenu`, `readMenuChoice`, `handleAddRecord`, `handleSearchRecord`, `handleUpdateRecord`, `handleDeleteRecord`, `handleSortAndList`, `handleFilterByStatus`, `printError` | - |
| record | `src/record.c` / `include/record.h` | Manage records | `initRecordList`, `addRecord`, `findRecordById`, `updateRecordReadings`, `deleteRecord`, `sortByConsumptionDescending` | `ERR_*` |
| validation | `src/validation.c` / `include/validation.h` | Check inputs | `isValidMeterId`, `isValidUnitName`, `validateMeterReadings` | `ERR_INVALID_INPUT` |
| report | `src/report.c` / `include/report.h` | Calculate and report | `calculateUnitsConsumed`, `calculateCost`, `determineUsageStatus`, `statusToString`, `calculateTotalUnits`, `calculateAverageUnits`, `findHighestConsumerIndex`, `countRecordsByStatus`, `printRecordTable`, `printRecordsByStatus`, `printSummaryReport` | - |
| file_handler | `src/file_handler.c` / `include/file_handler.h` | Load and save | `saveRecordsToFile`, `loadRecordsFromFile` | `ERR_FILE_IO`, `ERR_INVALID_INPUT`, `ERR_NULL_POINTER` |

`common.h` holds the shared constants and the `ErrorCode` enum.

## 3. Data design

### Constants
| Name | Value | Meaning |
|------|-------|---------|
| `MAX_RECORDS` | 100 | Maximum meters |
| `METER_ID_MAX_LEN` | 15 | Meter id length |
| `UNIT_NAME_MAX_LEN` | 31 | Unit name length |
| `MAX_READING` | 1000000 | Largest accepted reading |
| `LOW_LIMIT / NORMAL_LIMIT / HIGH_LIMIT` | 100 / 300 / 500 | Status limits |
| `TIER1..3_LIMIT` | 100 / 300 / 500 | Tariff slab limits |
| `TIER1..4_RATE` | 5 / 7 / 10 / 12 | Rs per unit in each slab |

### Enumerations
- `UsageStatus`: `STATUS_LOW`, `STATUS_NORMAL`, `STATUS_HIGH`, `STATUS_CRITICAL`
- `ErrorCode`: `OK`, `ERR_INVALID_INPUT`, `ERR_DUPLICATE_ID`, `ERR_NOT_FOUND`, `ERR_STORAGE_FULL`, `ERR_FILE_IO`, `ERR_NULL_POINTER`

### Data dictionary (`EnergyRecord`)
| Data item | C type | Valid range / size | Description | Validation rule |
|-----------|--------|--------------------|-------------|-----------------|
| meterId | `char[16]` | 1-15 chars | Unique meter id | Letters, digits, `-`, `_`; not duplicate |
| unitName | `char[32]` | 1-31 chars | Lab / block / hostel name | Letters, digits, space, `-`, `_`; no leading space |
| previousReading | `int` | 0 - 1,000,000 | Earlier meter reading (kWh) | Not negative |
| currentReading | `int` | 0 - 1,000,000 | Latest meter reading (kWh) | Not negative; not less than previous |
| unitsConsumed | `int` | 0 - 1,000,000 | current - previous | Calculated |
| estimatedCost | `double` | >= 0 | Tiered cost in Rs | Calculated |
| status | `UsageStatus` | 4 values | Usage level | Calculated |

`RecordList` = array of up to 100 `EnergyRecord` + `count`. Relationship: one record per meter id.

## 4. Function design (important functions)
| Function (module) | Purpose | Parameters | Returns | Preconditions | Postconditions / errors |
|-------------------|---------|-----------|---------|---------------|-------------------------|
| `ErrorCode addRecord(RecordList*, const char*, const char*, int, int)` (record) | Add a validated record | list, id, name, prev, curr | `OK`, `ERR_NULL_POINTER`, `ERR_INVALID_INPUT`, `ERR_DUPLICATE_ID`, `ERR_STORAGE_FULL` | list initialised | count +1 on `OK`; units, cost, status filled |
| `int findRecordById(const RecordList*, const char*)` (record) | Search by id | list, id | index or -1 | - | List unchanged |
| `ErrorCode updateRecordReadings(...)` (record) | Change readings | list, id, prev, curr | `OK`, `ERR_NOT_FOUND`, `ERR_INVALID_INPUT` | - | Calculated fields refreshed |
| `ErrorCode deleteRecord(RecordList*, const char*)` (record) | Remove a record | list, id | `OK`, `ERR_NOT_FOUND` | - | count -1 on `OK` |
| `void sortByConsumptionDescending(RecordList*)` (record) | Sort | list | - | - | Highest units first |
| `ErrorCode validateMeterReadings(int, int)` (validation) | Check readings | prev, curr | `OK` / `ERR_INVALID_INPUT` | - | - |
| `int isValidMeterId(const char*)` (validation) | Check id | id | 1 / 0 | - | NULL gives 0 |
| `int isValidUnitName(const char*)` (validation) | Check name | name | 1 / 0 | - | NULL gives 0 |
| `double calculateCost(int)` (report) | Tiered cost | units | cost or -1.0 | - | Negative units give -1.0 |
| `UsageStatus determineUsageStatus(int)` (report) | Classify usage | units | status | - | - |
| `double calculateAverageUnits(const RecordList*)` (report) | Average | list | average (0.0 if empty) | - | - |
| `ErrorCode saveRecordsToFile(const RecordList*, const char*)` (file_handler) | Save | list, path | `OK`, `ERR_FILE_IO`, `ERR_NULL_POINTER` | - | File written |
| `ErrorCode loadRecordsFromFile(RecordList*, const char*)` (file_handler) | Load | list, path | `OK`, `ERR_FILE_IO`, `ERR_INVALID_INPUT`, ... | - | List empty if any error |

## 5. Input-validation plan
| Input | Rule |
|-------|------|
| Menu choice | Whole number 0-9, otherwise "Invalid choice" |
| Integer values (readings) | Whole number only (`strtol`, whole text must be consumed); re-asked until valid |
| Floating-point values | Not used (readings are whole kWh) |
| Meter id | 1-15 chars, letters/digits/`-`/`_`, not empty, not duplicate |
| Unit name | 1-31 chars, allowed characters only, not empty |
| Enumerated choice (status filter) | 1-4 only |
| Minimum / maximum | 0 <= reading <= 1,000,000 |
| Current vs previous | current >= previous |
| Too-long input | Extra characters are discarded (`readLine`) |
| Invalid file data | Bad line (wrong format, invalid or duplicate record) -> `ERR_INVALID_INPUT` / error code, list cleared |

## 6. File-handling plan
- **File:** `data/energy_records.txt` (text). A copy of the sample is in `data/sample_data.txt`.
- **Format:** `meterId,unitName,previousReading,currentReading` per line. Lines starting with `#` and blank lines are skipped. Units, cost and status are recalculated on load.
- **Read:** once at start-up (`fopen "r"`, `fgets`, `sscanf`, `fclose`).
- **Written:** when the user chooses "Save data" and automatically on exit (`fopen "w"`, `fprintf`, `fclose`).
- **Errors:** every `fopen`, `fprintf` and `fclose` is checked. Missing file -> start empty; invalid file -> start empty with a message.

## 7. Error-handling strategy
| Situation | Handling |
|-----------|----------|
| Null pointer arguments | `ERR_NULL_POINTER` |
| Invalid readings / id / name | `ERR_INVALID_INPUT` |
| Duplicate id | `ERR_DUPLICATE_ID` |
| Missing record | `ERR_NOT_FOUND` (find returns -1) |
| Empty list | Report/sort functions print a message or return 0 / -1 |
| 100 records already stored | `ERR_STORAGE_FULL` |
| File open / write failure | `ERR_FILE_IO` |
| Invalid file content | `ERR_INVALID_INPUT`, list cleared, data file is not overwritten on exit |
| Memory allocation | Not applicable (fixed-size arrays only) |

All return values are checked; `printError()` turns each code into a message.

## 8. Application flowchart
```mermaid
flowchart TD
    A([Start]) --> B[Initialise empty list]
    B --> C[Load data file]
    C --> D[Display menu]
    D --> E[Read choice]
    E --> F{Valid choice?}
    F -- No --> G[Show invalid-choice message] --> D
    F -- Yes --> H{Choice = 0?}
    H -- No --> I[Call module function]
    I --> J[Show success or error message]
    J --> D
    H -- Yes --> K[Save data to file]
    K --> L([Exit])
```

### Add-record flow
```mermaid
flowchart TD
    A([Add record]) --> B[Read id, name, readings]
    B --> C{Valid id and name?}
    C -- No --> X[ERR_INVALID_INPUT]
    C -- Yes --> D{Readings valid?}
    D -- No --> X
    D -- Yes --> E{Duplicate id?}
    E -- Yes --> Y[ERR_DUPLICATE_ID]
    E -- No --> F{List full?}
    F -- Yes --> Z[ERR_STORAGE_FULL]
    F -- No --> G[Calculate units, cost, status]
    G --> H[Store record and return OK]
```

## 9. Unit-test plan (20 tests, Google Test)
| # | Function | Type | Input / condition | Expected |
|---|----------|------|-------------------|----------|
| 1 | validateMeterReadings | Positive | 100, 250 | OK |
| 2 | validateMeterReadings | Negative | 500, 499 | ERR_INVALID_INPUT |
| 3 | validateMeterReadings | Negative | -1, 100 | ERR_INVALID_INPUT |
| 4 | validateMeterReadings | Boundary | 300, 300 | OK |
| 5 | isValidMeterId | Negative | "" | 0 |
| 6 | calculateCost | Boundary | 0 units | 0.0 |
| 7 | calculateCost | Boundary | 300 units | 1900.0 |
| 8 | calculateCost | Boundary | 500 units | 3900.0 |
| 9 | calculateCost | Negative | -5 units | -1.0 |
| 10 | determineUsageStatus | Boundary | 99 / 100 | LOW / NORMAL |
| 11 | determineUsageStatus | Boundary | 300 / 301 | NORMAL / HIGH |
| 12 | determineUsageStatus | Boundary | 500 / 501 | HIGH / CRITICAL |
| 13 | addRecord | Positive | valid data | OK, units 150, NORMAL |
| 14 | addRecord | Negative | same id twice | ERR_DUPLICATE_ID |
| 15 | addRecord | Negative | current < previous | ERR_INVALID_INPUT |
| 16 | findRecordById | Positive | existing id | index 1 |
| 17 | findRecordById | Negative | missing id | -1 |
| 18 | findRecordById | Boundary | empty list | -1 |
| 19 | save + load | Positive | 2 records round trip | 2 records, same data |
| 20 | loadRecordsFromFile | Negative | missing file | ERR_FILE_IO |
