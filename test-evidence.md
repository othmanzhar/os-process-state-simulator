# Test Evidence

## Build environment

- Ubuntu 22.04 in WSL2
- GCC 11.4
- C11 build with `-Wall -Wextra -pedantic`

Build command used:

```sh
gcc -std=c11 -Wall -Wextra -pedantic "/mnt/c/OS Operating/process_state_simulator.c" -o "/mnt/c/OS Operating/process_state_simulator"
```

The following results are console output captured from runs of the compiled program in Ubuntu.

## T1 — Normal path

Input: Create PID 101, admit it as ACTIVE READY, dispatch it, terminate it, and list processes.

```text
Process created: PID 101, state NEW.
Transition succeeded: PID 101: NEW -> ACTIVE READY.
Transition succeeded: PID 101: ACTIVE READY -> RUNNING.
Transition succeeded: PID 101: RUNNING -> TERMINATED.
CPU released; it is now idle.
PID 101: TERMINATED
CPU: IDLE
```

Result: PASS.

## T2 — I/O path

Input: Create PID 201, admit and dispatch it, request I/O, complete I/O, and list processes.

```text
Process created: PID 201, state NEW.
Transition succeeded: PID 201: NEW -> ACTIVE READY.
Transition succeeded: PID 201: ACTIVE READY -> RUNNING.
Transition succeeded: PID 201: RUNNING -> ACTIVE BLOCKED.
CPU released; it is now idle.
Transition succeeded: PID 201: ACTIVE BLOCKED -> ACTIVE READY.
PID 201: ACTIVE READY
CPU: IDLE
```

Result: PASS.

## T3 — Suspend and activate

Input: Create PID 301, admit it, suspend it, activate it, dispatch it, and terminate it.

```text
Process created: PID 301, state NEW.
Transition succeeded: PID 301: NEW -> ACTIVE READY.
Transition succeeded: PID 301: ACTIVE READY -> SUSPENDED READY.
Transition succeeded: PID 301: SUSPENDED READY -> ACTIVE READY.
Transition succeeded: PID 301: ACTIVE READY -> RUNNING.
Transition succeeded: PID 301: RUNNING -> TERMINATED.
CPU released; it is now idle.
```

Result: PASS.

## T4 — Suspended blocked path

Input: Create PID 401, admit it as ACTIVE READY, dispatch it, request I/O, suspend it, complete I/O while suspended, activate it, dispatch it, and terminate it.

```text
Process created: PID 401, state NEW.
Transition succeeded: PID 401: NEW -> ACTIVE READY.
Transition succeeded: PID 401: ACTIVE READY -> RUNNING.
Transition succeeded: PID 401: RUNNING -> ACTIVE BLOCKED.
CPU released; it is now idle.
Transition succeeded: PID 401: ACTIVE BLOCKED -> SUSPENDED BLOCKED.
Transition succeeded: PID 401: SUSPENDED BLOCKED -> SUSPENDED READY.
Transition succeeded: PID 401: SUSPENDED READY -> ACTIVE READY.
Transition succeeded: PID 401: ACTIVE READY -> RUNNING.
Transition succeeded: PID 401: RUNNING -> TERMINATED.
CPU released; it is now idle.
PID 401: TERMINATED
CPU: IDLE
```

Result: PASS.

## T5 — CPU busy rejection

Input: Create and admit PIDs 501 and 502, dispatch 501, try to dispatch 502, terminate 501, then dispatch and terminate 502.

```text
Process created: PID 501, state NEW.
Process created: PID 502, state NEW.
Transition succeeded: PID 501: NEW -> ACTIVE READY.
Transition succeeded: PID 502: NEW -> ACTIVE READY.
Transition succeeded: PID 501: ACTIVE READY -> RUNNING.
Rejected: CPU is busy with PID 501. State remains ACTIVE READY.
Transition succeeded: PID 501: RUNNING -> TERMINATED.
CPU released; it is now idle.
Transition succeeded: PID 502: ACTIVE READY -> RUNNING.
Transition succeeded: PID 502: RUNNING -> TERMINATED.
CPU released; it is now idle.
```

Result: PASS.

## T6 — Invalid operation

Input: Create PID 601 and try to dispatch it while it is still NEW.

```text
Process created: PID 601, state NEW.
Rejected: Dispatch is not allowed from state NEW. State unchanged.
PID 601: NEW
CPU: IDLE
```

Result: PASS.

## T7 — Invalid PID

Input: Try to create PID 0 and PID -5, then create PID 701 and list processes.

```text
Rejected: PID 0 is not a positive integer. No process was created.
Rejected: PID -5 is not a positive integer. No process was created.
Process created: PID 701, state NEW.
PID 701: NEW
CPU: IDLE
```

Result: PASS.

## T8 — Suspend while running, activate while blocked

Input: Create PID 801, admit it as ACTIVE READY, dispatch it, suspend it while RUNNING, list processes, activate it, dispatch it, request I/O, suspend it, activate it while still blocked, complete I/O, and list processes.

```text
Process created: PID 801, state NEW.
Transition succeeded: PID 801: NEW -> ACTIVE READY.
Transition succeeded: PID 801: ACTIVE READY -> RUNNING.
Transition succeeded: PID 801: RUNNING -> SUSPENDED READY.
CPU released; it is now idle.
PID 801: SUSPENDED READY
CPU: IDLE
Transition succeeded: PID 801: SUSPENDED READY -> ACTIVE READY.
Transition succeeded: PID 801: ACTIVE READY -> RUNNING.
Transition succeeded: PID 801: RUNNING -> ACTIVE BLOCKED.
CPU released; it is now idle.
Transition succeeded: PID 801: ACTIVE BLOCKED -> SUSPENDED BLOCKED.
Transition succeeded: PID 801: SUSPENDED BLOCKED -> ACTIVE BLOCKED.
Transition succeeded: PID 801: ACTIVE BLOCKED -> ACTIVE READY.
PID 801: ACTIVE READY
CPU: IDLE
```

Result: PASS. This covers transitions 7 (RUNNING -> SUSPENDED READY) and 10 (SUSPENDED BLOCKED -> ACTIVE BLOCKED), which the other tests do not use. Together with T1 to T7 and the Student 3 checks, all twelve transitions have a recorded test.

## Ubuntu terminal screenshots

T1 to T7 were run again, and T8 was run, on 12 December 2026 in Ubuntu 22.04.5 (WSL2) with GCC 11.4.0, after the positive-PID check was added. The build gave no warnings, and every run exited with code 0.

The screenshots show the terminal window during the T1, T4, T5, T6, T7 and T8 runs. A small helper script (`drive.py`, visible in the first screenshot of each test) typed the menu input into the program. Each test is split over several screenshots because the menu is printed after every operation.

- T1 normal path: [1](screenshots/T1-1.png), [2](screenshots/T1-2.png), [3](screenshots/T1-3.png)
- T4 suspended path: [1](screenshots/T4-1.png), [2](screenshots/T4-2.png), [3](screenshots/T4-3.png), [4](screenshots/T4-4.png), [5](screenshots/T4-5.png)
- T5 CPU-busy rejection: [1](screenshots/T5-1.png), [2](screenshots/T5-2.png), [3](screenshots/T5-3.png), [4](screenshots/T5-4.png), [5](screenshots/T5-5.png)
- T6 invalid operation: [1](screenshots/T6-1.png), [2](screenshots/T6-2.png)
- T7 invalid PID: [1](screenshots/T7-1.png), [2](screenshots/T7-2.png), [3](screenshots/T7-3.png)
- T8 suspend while running, activate while blocked: [1](screenshots/T8-1.png), [2](screenshots/T8-2.png), [3](screenshots/T8-3.png), [4](screenshots/T8-4.png), [5](screenshots/T8-5.png), [6](screenshots/T8-6.png), [7](screenshots/T8-7.png)

## Student 3 — process table, PID, creation, and admission checks

These checks were run against the existing `process_state_simulator.c` without source changes.

Build command:

```sh
gcc -std=c11 -Wall -Wextra -pedantic process_state_simulator.c -o process_state_simulator
```

Result: command completed successfully with no compiler diagnostics.

The program was run twice using Python's `subprocess.run` with newline-delimited menu input. The first run used this input sequence:

```text
1, 101, 1, 101, 2, 101, 1, 2, 999, 2, 101, 1, 102, 2, 102, 2, 9, 0
```

Observed results:

```text
Process created: PID 101, state NEW.
Rejected: PID 101 already exists. No process was created.
Transition succeeded: PID 101: NEW -> ACTIVE READY.
Rejected: PID 999 was not found. No process state changed.
Rejected: Admit is not allowed from state ACTIVE READY. State unchanged.
Process created: PID 102, state NEW.
Transition succeeded: PID 102: NEW -> SUSPENDED READY.
```

The successful admission operations also confirmed that PID lookup found each requested process. Result: PASS for successful creation, duplicate PID rejection, successful lookup, unknown PID rejection, both admission destinations, and rejection of admission when the process is not NEW.

The second run generated 20 create operations for PIDs 200 through 219, then attempted PID 220, listed the table, and exited. Observed results: 20 successful creation messages; the 21st attempt printed `Rejected: the process table is full (maximum 20 processes).`; PID 219 appeared in the table and PID 220 was not created. Result: PASS.

## Student 4 — CPU operation checks

These checks cover dispatch, I/O request, termination, and the rule that only one process can be RUNNING. They were run against `process_state_simulator.c` without source changes.

This run used a Windows build (`zig cc -std=c11 -Wall -Wextra -pedantic`, no warnings). The same operations were also run in Ubuntu with GCC in T1, T2 and T5.

Menu input:

```text
1, 901, 1, 902, 2, 901, 1, 2, 902, 2, 4, 901, 8, 901, 3, 902, 3, 999, 7, 902, 3, 901, 3, 902, 3, 901, 9, 4, 901, 3, 902, 8, 902, 3, 902, 5, 901, 3, 901, 8, 901, 9, 0
```

Observed results:

```text
Process created: PID 901, state NEW.
Process created: PID 902, state NEW.
Transition succeeded: PID 901: NEW -> ACTIVE READY.
Transition succeeded: PID 902: NEW -> SUSPENDED READY.
Rejected: Request I/O is not allowed from state ACTIVE READY. State unchanged.
Rejected: Terminate is not allowed from state ACTIVE READY. State unchanged.
Rejected: Dispatch is not allowed from state SUSPENDED READY. State unchanged.
Rejected: PID 999 was not found. No process state changed.
Transition succeeded: PID 902: SUSPENDED READY -> ACTIVE READY.
Transition succeeded: PID 901: ACTIVE READY -> RUNNING.
Rejected: CPU is busy with PID 901. State remains ACTIVE READY.
Rejected: Dispatch is not allowed from state RUNNING. State unchanged.
PID 901: RUNNING
PID 902: ACTIVE READY
CPU: BUSY (PID 901)
Transition succeeded: PID 901: RUNNING -> ACTIVE BLOCKED.
CPU released; it is now idle.
Transition succeeded: PID 902: ACTIVE READY -> RUNNING.
Transition succeeded: PID 902: RUNNING -> TERMINATED.
CPU released; it is now idle.
Rejected: Dispatch is not allowed from state TERMINATED. State unchanged.
Transition succeeded: PID 901: ACTIVE BLOCKED -> ACTIVE READY.
Transition succeeded: PID 901: ACTIVE READY -> RUNNING.
Transition succeeded: PID 901: RUNNING -> TERMINATED.
CPU released; it is now idle.
PID 901: TERMINATED
PID 902: TERMINATED
CPU: IDLE
```

Result: PASS.

- Dispatch works only from ACTIVE READY. It was rejected from SUSPENDED READY, RUNNING and TERMINATED, and for an unknown PID.
- I/O request and termination were rejected for a process that was not RUNNING.
- A second dispatch was rejected while PID 901 owned the CPU, and PID 902 stayed ACTIVE READY.
- I/O request and termination both released the CPU, and another process could then be dispatched.

## State module integration check

The states and the transition table were moved from `process_state_simulator.c` into `process_states.c` and `process_states.h`. The build now needs both `.c` files:

```sh
gcc -std=c11 -Wall -Wextra -pedantic process_state_simulator.c process_states.c -o process_state_simulator
```

The results and screenshots above come from the single-file version. To check that nothing changed, the old and new versions were both built on Windows (`zig cc -std=c11 -Wall -Wextra -pedantic`, no warnings) and given the same input: T1 to T8, the Student 3 and Student 4 checks, a run that uses all twelve transitions, and 300 random input sequences. The output and exit codes were identical in every run. The two-file version has not been run in Ubuntu yet.

## Student 5 — suspend, activate, and I/O completion checks

These checks cover the Student 5 work area. They were run by Aymane (Student 4) with the two-file build on Windows (`zig cc -std=c11 -Wall -Wextra -pedantic`, no warnings). T2, T3, T4 and T8 cover the same operations in Ubuntu with the earlier single-file version.

Menu input:

```text
1, 951, 6, 951, 7, 951, 5, 951, 2, 951, 1, 7, 951, 6, 951, 6, 951, 7, 951, 3, 951, 5, 951, 6, 951, 9, 7, 951, 3, 951, 4, 951, 5, 951, 3, 951, 4, 951, 6, 951, 6, 951, 7, 951, 6, 951, 5, 951, 7, 951, 3, 951, 8, 951, 6, 951, 7, 951, 5, 951, 6, 999, 9, 0
```

Observed results:

```text
Process created: PID 951, state NEW.
Rejected: Suspend is not allowed from state NEW. State unchanged.
Rejected: Activate is not allowed from state NEW. State unchanged.
Rejected: Complete I/O is not allowed from state NEW. State unchanged.
Transition succeeded: PID 951: NEW -> ACTIVE READY.
Rejected: Activate is not allowed from state ACTIVE READY. State unchanged.
Transition succeeded: PID 951: ACTIVE READY -> SUSPENDED READY.
Rejected: Suspend is not allowed from state SUSPENDED READY. State unchanged.
Transition succeeded: PID 951: SUSPENDED READY -> ACTIVE READY.
Transition succeeded: PID 951: ACTIVE READY -> RUNNING.
Rejected: Complete I/O is not allowed from state RUNNING. State unchanged.
Transition succeeded: PID 951: RUNNING -> SUSPENDED READY.
CPU released; it is now idle.
PID 951: SUSPENDED READY
CPU: IDLE
Transition succeeded: PID 951: SUSPENDED READY -> ACTIVE READY.
Transition succeeded: PID 951: ACTIVE READY -> RUNNING.
Transition succeeded: PID 951: RUNNING -> ACTIVE BLOCKED.
CPU released; it is now idle.
Transition succeeded: PID 951: ACTIVE BLOCKED -> ACTIVE READY.
Transition succeeded: PID 951: ACTIVE READY -> RUNNING.
Transition succeeded: PID 951: RUNNING -> ACTIVE BLOCKED.
CPU released; it is now idle.
Transition succeeded: PID 951: ACTIVE BLOCKED -> SUSPENDED BLOCKED.
Rejected: Suspend is not allowed from state SUSPENDED BLOCKED. State unchanged.
Transition succeeded: PID 951: SUSPENDED BLOCKED -> ACTIVE BLOCKED.
Transition succeeded: PID 951: ACTIVE BLOCKED -> SUSPENDED BLOCKED.
Transition succeeded: PID 951: SUSPENDED BLOCKED -> SUSPENDED READY.
Transition succeeded: PID 951: SUSPENDED READY -> ACTIVE READY.
Transition succeeded: PID 951: ACTIVE READY -> RUNNING.
Transition succeeded: PID 951: RUNNING -> TERMINATED.
CPU released; it is now idle.
Rejected: Suspend is not allowed from state TERMINATED. State unchanged.
Rejected: Activate is not allowed from state TERMINATED. State unchanged.
Rejected: Complete I/O is not allowed from state TERMINATED. State unchanged.
Rejected: PID 999 was not found. No process state changed.
PID 951: TERMINATED
CPU: IDLE
```

Result: PASS.

- Suspend worked from ACTIVE READY, RUNNING and ACTIVE BLOCKED. Suspending the RUNNING process released the CPU.
- Activate worked from SUSPENDED READY and SUSPENDED BLOCKED.
- I/O completion worked from ACTIVE BLOCKED and SUSPENDED BLOCKED. The suspended process stayed suspended.
- Other attempts and an unknown PID were rejected without changing the state.

## Every operation from every state

`tests/check_operations.py` starts a new run for each pair of state and operation, brings PID 1 to that state, tries the operation, and lists the processes before and after. It checks the state, the CPU status and the rejection message.

This covers the work areas of Student 2 (states and transition rules) and Student 5 (suspend, activate and I/O completion). The checks were run by Aymane (Student 4).

```sh
python3 tests/check_operations.py ./process_state_simulator
```

Columns are the state before the operation. Cells show the new state, or `rejected` when the state did not change.

| Operation | NEW | ACTIVE READY | SUSPENDED READY | RUNNING | ACTIVE BLOCKED | SUSPENDED BLOCKED | TERMINATED |
|---|---|---|---|---|---|---|---|
| Admit (active) | ACTIVE READY | rejected | rejected | rejected | rejected | rejected | rejected |
| Admit (suspended) | SUSPENDED READY | rejected | rejected | rejected | rejected | rejected | rejected |
| Dispatch | rejected | RUNNING | rejected | rejected | rejected | rejected | rejected |
| Request I/O | rejected | rejected | rejected | ACTIVE BLOCKED | rejected | rejected | rejected |
| Complete I/O | rejected | rejected | rejected | rejected | ACTIVE READY | SUSPENDED READY | rejected |
| Suspend | rejected | SUSPENDED READY | rejected | SUSPENDED READY | SUSPENDED BLOCKED | rejected | rejected |
| Activate | rejected | rejected | ACTIVE READY | rejected | rejected | ACTIVE BLOCKED | rejected |
| Terminate | rejected | rejected | rejected | TERMINATED | rejected | rejected | rejected |

Result: PASS. 12 accepted, 44 rejected, 0 failed. The 12 accepted cells are the twelve required transitions.

Environment: two-file build on Windows (`zig cc -std=c11 -Wall -Wextra -pedantic`, no warnings). Not run in Ubuntu yet.
