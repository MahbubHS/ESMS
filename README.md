# Event Schedule Management System (ESMS)

A console-based Event Schedule Management System implemented in **C++17** for a Data Structures and Algorithms Lab project.

## Features

- Student and Event Setter sign in (account creation) and login.
- A single account can have both Student and Event Setter roles.
- Event creation and capacity management by the event's creator.
- All Events and My Events views.
- Event IDs are integers internally and displayed as `E001`, `E002`, ...; the width is a minimum, not a maximum. There is no fixed event-count limit.
- Binary Search by Event ID on the master event vector.
- Case-insensitive exact-title Linear Search.
- Insertion Sort by available seats or date/time, plus reverse display order.
- Registration, cancellation, and FIFO waiting-list promotion.
- Persistent registration sequence numbers preserve FIFO order across restarts.
- CSV-based persistence.
- A manually implemented singly linked list as a secondary Event ID index.

## Requirements

- A C++17 compiler (GCC, Clang, or a compatible compiler).
- Standard C++ library with `<filesystem>` support.

## Build and run

From the project root:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -O2 -Iinclude src/*.cpp -o esms
./esms
```

On Windows (MinGW):

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic -O2 -Iinclude src/*.cpp -o esms.exe
.\esms.exe
```

The application creates the `data/` directory and CSV files automatically on first run.

## Data files

| File | Purpose |
|---|---|
| `data/users.csv` | User accounts and role flags |
| `data/events.csv` | Event details and capacity |
| `data/registrations.csv` | ACTIVE, WAITING, and CANCELLED registrations |
| `data/system.csv` | Next event ID, registration ID, and FIFO sequence |

The CSV reader supports quoted fields, commas, and escaped double quotes. Do not manually edit CSV files while the application is running.

## Important behavior

- A full event accepts a waiting-list registration rather than rejecting the student.
- When an ACTIVE registration is cancelled, the WAITING registration with the smallest sequence number is promoted.
- Cancelling a WAITING registration removes it from the active waiting order; displayed positions are recalculated dynamically.
- Increasing event capacity promotes waiting students in FIFO order.
- Capacity cannot be reduced below the number of ACTIVE registrations.
- Event records remain sorted by integer Event ID; sorting the user-facing display does not reorder the master vector.
- Search by ID uses Binary Search. The manually implemented linked list is maintained as a secondary ID index for the lab demonstration.

## Academic scope and limitations

This is a local, single-process console application. It does not provide concurrent multi-user synchronization, a database server, network registration, email/SMS notifications, or a web interface. Passwords are stored as plain text in this academic implementation; this is **not suitable for production deployment**. A production system should use a vetted password-hashing algorithm, access controls, transactional persistence, and stronger input/security controls.

## Project structure

```text
ESMS_CPP17/
├── include/            # one header per module; structures.h holds the models
├── src/
│   ├── main.cpp             # load, run menus, save
│   ├── menu.cpp             # all menus and panels
│   ├── auth.cpp             # accounts and login
│   ├── event.cpp            # browse, search, sort, create, manage
│   ├── registration.cpp     # register, cancel, view
│   ├── data_structures.cpp  # in-memory data, linked list, Binary Search, FIFO
│   ├── csv_handler.cpp      # load and save
│   └── utils.cpp            # input, validation, headings
├── data/
├── tests/TEST_PLAN.md
├── CMakeLists.txt
├── Makefile
├── FEATURE_MAP.md
└── README.md
```
