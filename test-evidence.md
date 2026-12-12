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

Note: the two `Process created` lines were missing from the original Ubuntu record. They were added from a later Windows build (`zig cc`) of the same program and have not been re-captured in Ubuntu yet.

## T6 — Invalid operation

Input: Create PID 601 and try to dispatch it while it is still NEW.

```text
Process created: PID 601, state NEW.
Rejected: Dispatch is not allowed from state NEW. State unchanged.
PID 601: NEW
CPU: IDLE
```

Result: PASS.

This file records the captured terminal output. The assignment also asks the team to submit screenshots from its Ubuntu terminal.

## Screenshot capture checklist

The following four views cover the screenshot evidence requested by the assignment. Start a fresh program run in Ubuntu for each scenario and capture the visible terminal after the listed operations. The numbers below are menu choices; enter a PID when prompted, and enter `1` for ACTIVE READY when admission asks for a destination.

- `T1-normal.png`: Menu `1` → PID `101`; menu `2` → PID `101` → destination `1`; menu `3` → PID `101`; menu `8` → PID `101`; menu `9`.
- `T4-suspended-path.png`: Menu `1` → PID `401`; menu `2` → PID `401` → destination `1`; menu `3` → PID `401`; menu `4` → PID `401`; menu `6` → PID `401`; menu `5` → PID `401`; menu `7` → PID `401`; menu `3` → PID `401`; menu `8` → PID `401`.
- `T5-cpu-busy.png`: Menu `1` → PID `501`; menu `1` → PID `502`; menu `2` → PID `501` → destination `1`; menu `2` → PID `502` → destination `1`; menu `3` → PID `501`; menu `3` → PID `502` and capture the rejection. The remaining operations may terminate 501 and run 502.
- `T6-invalid-operation.png`: Menu `1` → PID `601`; menu `3` → PID `601` while it is still NEW; menu `9` and capture the rejection.

Save the genuine Ubuntu terminal screenshots under a `screenshots/` folder in the repository. They are not included yet; this file contains text transcripts only.

## Supplemental visual transcript renders

These PNGs are rendered from the captured Ubuntu console text above to make the results easier to review. They are not desktop screenshots and do not replace the screenshots requested by the assignment.

- [T1 normal path](console-images/T1-normal-output.png)
- [T4 suspended blocked path](console-images/T4-suspended-path-output.png)
- [T5 CPU-busy rejection](console-images/T5-cpu-busy-output.png)
- [T6 invalid operation](console-images/T6-invalid-operation-output.png)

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

