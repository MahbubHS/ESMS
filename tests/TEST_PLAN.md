# ESMS Manual Test Plan and Execution Record

## Test scenarios

| ID | Scenario | Expected result |
|---|---|---|
| T01 | Create a Student account | Account is saved to `users.csv` and can log in |
| T02 | Create an Event Setter-only account | Event Setter can log in to Event Setter Panel |
| T03 | Upgrade an existing Student account | Existing account gains Event Setter role; no duplicate account is created |
| T04 | Log in with a dual-role account | Role selector is displayed |
| T05 | Create an event | New integer ID is assigned and displayed as `E001` style |
| T06 | Search for an existing Event ID | Binary Search returns the matching event |
| T07 | Search by exact title with different letter case | Linear Search finds the title |
| T08 | Sort by available seats | Events are displayed from highest to lowest available seats |
| T09 | Register while seats are available | Registration status becomes ACTIVE |
| T10 | Register when event is full | Registration status becomes WAITING |
| T11 | Attempt duplicate ACTIVE/WAITING registration | Duplicate registration is rejected |
| T12 | Cancel an ACTIVE registration with a waiting student | Earliest WAITING student is promoted |
| T13 | Cancel a WAITING registration | Waiting positions close the gap dynamically |
| T14 | Increase capacity while students are waiting | Waiting students are promoted in FIFO order until full |
| T15 | Reduce capacity below active registrations | New capacity is rejected by input bounds |
| T16 | Restart the application | Accounts, events, registrations, IDs, and FIFO order persist |
| T17 | Create enough events to pass ID 999 | IDs continue as `E1000`, `E1001`, etc. |
| T18 | Include comma and quotation marks in CSV text fields | Values are saved and loaded correctly |

## Actual verification performed

Scripted console input, GCC 13 with AddressSanitizer and UBSan: T01-T18 passed (T17 by setting the ID counter to 1000).
Edge cases also passed: sorting and reverse, end of input, damaged CSV row, failed save, capacity 0, linked-list traversal, empty title and venue, screen width.
The CMake build has not been tested.
