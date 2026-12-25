# ESMS Feature Map

## 1. Account and role management

- Main Menu: Sign in, Login, Exit. Sign in offers Student, Event Setter and Back.
- Student registration creates a Student-only account.
- Event Setter registration supports Event Setter-only accounts, new dual-role accounts, and upgrading an existing Student account after credential verification.
- Login uses User ID / Student ID and password.
- Dual-role accounts choose Student Panel or Event Setter Panel after login.

## 2. Student Panel

1. All Events
2. My Registrations
3. Register for Event
4. Cancel Registration
5. Back

## 3. Event Setter Panel

1. All Events
2. My Events
3. Create Event
4. Manage My Events
5. Back

An Event Setter can browse all events but can modify capacity only for events created by that account.

Manage My Events lists the setter's events and offers Update capacity and Back.

## 4. Event fields

`eventId`, `title`, `description`, `date`, `time`, `venue`, `creatorId`, `capacity`.

IDs are integer values internally and are formatted with a minimum three-digit display width (`E001`). IDs are monotonically increasing and are not reused. There is no fixed maximum event count.

## 5. Registration states

- `ACTIVE`: a seat is assigned.
- `WAITING`: the event is full and the student is in the FIFO waiting list.
- `CANCELLED`: the registration is inactive and retained in the CSV history.

Duplicate ACTIVE or WAITING registration for the same student and event is prevented. Re-registration after cancellation is allowed.

## 6. Data structures and algorithms

| Component | Use |
|---|---|
| `vector<Event>` | Authoritative event storage, sorted by integer Event ID |
| Singly linked list | Secondary Event ID index, rebuilt from the event vector |
| Binary Search | Event ID lookup in the sorted event vector |
| Linear Search | Case-insensitive exact-title search |
| Insertion Sort | Temporary display sorting by seats or date/time |
| Sequence number | Persistent FIFO waiting-list order |

## 7. Persistence

- `users.csv`: account information and role flags.
- `events.csv`: event information.
- `registrations.csv`: registration state and sequence number.
- `system.csv`: next ID and sequence counters.

Data is loaded at startup and saved after changes and on normal exit.
