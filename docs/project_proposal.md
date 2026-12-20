# Project Proposal - Energy Consumption & Usage Analyzer

## 1. Project title
Energy Consumption & Usage Analyzer

## 2. Student information
- Student name: <Your Name>
- Roll number: <Your Roll No>
- Division / batch: <Your Division>
- Project title: Energy Consumption & Usage Analyzer
- GitHub repository: <https://github.com/your-username/energy-usage-analyzer>

## 3. Engineering scenario
- **Domain:** Energy / Utility Management
- **Situation:** A campus or factory has many electricity meters (labs, blocks, hostels, workshops). Readings are taken regularly.
- **Where it occurs:** In the electrical / facilities department.
- **Who faces it:** Facility engineers, electricians and administrators.
- **Why software helps:** It removes manual calculation, applies the same tariff rules every time and highlights high consumers immediately.

## 4. Problem statement
- **Existing problem:** Units consumed, bills and high-usage alerts are worked out by hand.
- **Limitations of the current approach:** Slow, calculation mistakes, wrong readings go unnoticed (current less than previous), no quick ranking of meters.
- **Information to be managed:** Meter id, unit name, previous reading, current reading, units consumed, estimated cost, usage status.
- **Expected result:** A reliable program that validates readings, calculates cost and status automatically, and prints a summary report.

## 5. Proposed solution
A menu-driven C application that:
- adds, searches, updates and deletes meter records;
- validates all input;
- calculates units, tiered cost and status (LOW / NORMAL / HIGH / CRITICAL);
- sorts by consumption and filters by status;
- prints a summary report (total, average, highest consumer, alert count);
- saves and loads data from a text file.

## 6. Target users
| User | How they use the system |
|------|--------------------------|
| Facility engineer | Enters readings and reviews the summary report |
| Electrician | Searches a meter and updates its reading |
| Administrator | Checks CRITICAL meters and estimated cost |

## 7. Project scope
**In scope**
- Meter record management (add / search / update / delete)
- Input validation and error handling
- Units, cost and status calculation
- Sorting, filtering, summary report
- Text-file storage
- Unit tests, Makefile, documentation

**Out of scope**
- Graphical interface or web interface
- Live connection to real meters
- Multi-month history and graphs
- User login / multiple users
- Database storage

## 8. Functional requirements
- FR-01: The system shall add a new meter record.
- FR-02: The system shall validate meter id, unit name and readings.
- FR-03: The system shall reject a duplicate meter id.
- FR-04: The system shall search a meter using its id.
- FR-05: The system shall update the readings of an existing meter.
- FR-06: The system shall delete a meter record.
- FR-07: The system shall calculate units consumed and estimated cost.
- FR-08: The system shall determine the usage status of every meter.
- FR-09: The system shall sort meters from highest to lowest consumption.
- FR-10: The system shall filter meters by usage status.
- FR-11: The system shall generate a summary report.
- FR-12: The system shall load records from, and save records to, a file.

## 9. Non-functional requirements
- **Code readability:** meaningful names, consistent 4-space formatting, useful comments.
- **Modular design:** separate modules with one responsibility each; `main.c` only controls flow.
- **Input validation:** no invalid data is accepted.
- **Error handling:** consistent `ErrorCode` values; no crash on bad input or bad file.
- **Warning-free compilation:** `-Wall -Wextra -Wpedantic`.
- **Automated unit testing:** Google Test, run with `make test`.
- **Build automation:** Makefile with `all`, `run`, `test`, `clean`.
- **Documentation:** README, proposal, design, architecture diagram.
- **Version control:** Git with meaningful commits, published on GitHub.

## 10. Initial modules
| Module | Responsibility |
|--------|----------------|
| main | Initialise, load data, menu loop, save on exit |
| ui | Safe input reading, menu handlers, error messages |
| record | Record structure and add / find / update / delete / sort |
| validation | Check ids, names and readings |
| report | Calculations, status, summary and printed tables |
| file_handler | Load and save the data file |

## 11. Initial architecture diagram
See `docs/architecture.png`.

```
User -> main.c -> ui.c -> { validation.c, record.c, report.c }
                          record.c -> report.c (calculations)
                          file_handler.c <-> data/energy_records.txt
                          report.c -> console output
```

## 12. High-level workflow
1. Start the program and load `data/energy_records.txt` (empty list if missing).
2. Show the menu and read a choice.
3. Run the chosen operation (add, search, update, delete, list, sort, filter, report, save).
4. Show a success or error message.
5. Repeat until the user chooses Exit.
6. Save data and exit.

## 13. Planned C concepts
| Concept | Why it is needed |
|---------|------------------|
| Functions | One clear job per function, easy to test |
| Structures | `EnergyRecord` groups the data of one meter |
| Enumerations | `UsageStatus` and `ErrorCode` give readable names |
| Arrays | Fixed-size list of up to 100 records |
| Strings | Meter id and unit name |
| Pointers | Pass the list and records to functions without copying |
| Constants | Limits, tariff and status thresholds without magic numbers |
| File handling | Keep data between runs |
| Error codes | Consistent error reporting |
