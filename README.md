# Event Schedule Management System (ESMS)

ESMS is a C++17 console application for creating, discovering, and managing events. It supports student and event-setter accounts, seat allocation, FIFO waiting lists, and persistent CSV storage.

## Features

- Student and Event Setter account registration
- Login with optional dual-role accounts
- Event creation and capacity management
- Event search, sorting, and event ID lookup
- Active, waiting, and cancelled registrations
- Automatic FIFO promotion from waiting lists
- CSV persistence for accounts, events, registrations, and system counters
- Safe startup validation and atomic file replacement for saved data

## System Overview

```mermaid
flowchart TD
    User([User]) --> Menu[Console Menu]
    Menu --> Auth[Authentication]
    Menu --> Student[Student Panel]
    Menu --> Setter[Event Setter Panel]

    Auth --> Users[(users.csv)]
    Student --> Registration[Registration Management]
    Setter --> Events[Event Management]

    Registration --> EventData[(events.csv)]
    Registration --> RegistrationData[(registrations.csv)]
    Setter --> EventData
    Events --> Waiting[FIFO Waiting List]
    Waiting --> RegistrationData

    EventData --> System[(system.csv)]
    RegistrationData --> System
```

## Requirements

- A C++17-compatible compiler
- CMake 3.10 or newer, or `make`

## Build and Run

### Using Make

```bash
make
./esms
```

The build uses the sources under `src/` and headers under `include/`.

To rebuild from scratch:

```bash
make clean
make
```

or

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o esms
./esms
```

### Using CMake

```bash
cmake -S . -B build
cmake --build build
./build/esms
```

## Data Storage

ESMS creates a `data/` directory on startup and stores data in CSV files:

| File | Purpose |
| --- | --- |
| `data/users.csv` | Accounts and role flags |
| `data/events.csv` | Event details and creator IDs |
| `data/registrations.csv` | Registration states and FIFO sequence numbers |
| `data/system.csv` | Next event, registration, and sequence counters |

Data is loaded at startup and saved after changes and normal exit. CSV fields containing commas or quotation marks are escaped automatically.

## Usage

On launch, choose **Sign in** to create an account or **Login** to open an existing account.

### Student Panel

- Browse all events
- View personal registrations
- Register for an event
- Cancel an active or waiting registration

### Event Setter Panel

- Browse all events
- Browse events created by the current account
- Create events
- Increase or decrease event capacity

Accounts can be configured as Student-only, Event Setter-only, or dual-role. Dual-role users select a panel after login.

Event IDs are formatted as `E001`, `E002`, and so on. IDs continue beyond `999` without reuse.

## Registration Behavior

- An available seat creates an `ACTIVE` registration.
- A full event creates a `WAITING` registration in FIFO order.
- Cancelling an active registration promotes the earliest waiting student.
- Cancelling a waiting registration closes the gap in the waiting queue.
- Increasing event capacity promotes waiting students until the event is full.
- Capacity cannot be reduced below the number of active registrations.
- Cancelled registrations remain in the CSV history.

## Project Structure

```text
ESMS/
├── CMakeLists.txt
├── Makefile
├── FEATURE_MAP.md
├── include/
│   ├── auth.h
│   ├── csv_handler.h
│   ├── data_structures.h
│   ├── event.h
│   ├── menu.h
│   ├── registration.h
│   ├── structures.h
│   └── utils.h
├── src/
│   ├── auth.cpp
│   ├── csv_handler.cpp
│   ├── data_structures.cpp
│   ├── event.cpp
│   ├── main.cpp
│   ├── menu.cpp
│   ├── registration.cpp
│   └── utils.cpp
└── tests/
    └── TEST_PLAN.md
```

## Data Structures and Algorithms

- `std::vector<Event>` for authoritative event storage
- Binary search for event ID lookup
- Linear search for exact event-title lookup
- Insertion sort for event display sorting
- Singly linked list for the event ID index
- Persistent sequence numbers for FIFO waiting-list ordering

## Testing

The manual test plan and execution record are available in [`tests/TEST_PLAN.md`](tests/TEST_PLAN.md). The scenarios cover account roles, event operations, registration states, waiting-list promotion, persistence, CSV escaping, and edge cases.
