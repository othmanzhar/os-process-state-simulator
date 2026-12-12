"""Try every operation from every state and compare with the twelve rules.

Usage: python3 tests/check_operations.py ./process_state_simulator
"""
import os
import re
import subprocess
import sys

# Menu input that brings PID 1 to each state.
SETUP = {
    "NEW": "1 1",
    "ACTIVE READY": "1 1 2 1 1",
    "SUSPENDED READY": "1 1 2 1 2",
    "RUNNING": "1 1 2 1 1 3 1",
    "ACTIVE BLOCKED": "1 1 2 1 1 3 1 4 1",
    "SUSPENDED BLOCKED": "1 1 2 1 1 3 1 4 1 6 1",
    "TERMINATED": "1 1 2 1 1 3 1 8 1",
}

# Operation: menu choice, admit destination, {from state: to state}.
OPERATIONS = {
    "Admit (active)": ("2", "1", {"NEW": "ACTIVE READY"}),
    "Admit (suspended)": ("2", "2", {"NEW": "SUSPENDED READY"}),
    "Dispatch": ("3", "", {"ACTIVE READY": "RUNNING"}),
    "Request I/O": ("4", "", {"RUNNING": "ACTIVE BLOCKED"}),
    "Complete I/O": ("5", "", {"ACTIVE BLOCKED": "ACTIVE READY",
                               "SUSPENDED BLOCKED": "SUSPENDED READY"}),
    "Suspend": ("6", "", {"ACTIVE READY": "SUSPENDED READY",
                          "RUNNING": "SUSPENDED READY",
                          "ACTIVE BLOCKED": "SUSPENDED BLOCKED"}),
    "Activate": ("7", "", {"SUSPENDED READY": "ACTIVE READY",
                           "SUSPENDED BLOCKED": "ACTIVE BLOCKED"}),
    "Terminate": ("8", "", {"RUNNING": "TERMINATED"}),
}


def check(program, state, operation):
    choice, destination, rules = OPERATIONS[operation]
    keys = SETUP[state].split() + ["9", choice, "1"]
    # The program asks for a destination only when the process is NEW.
    if destination and state == "NEW":
        keys.append(destination)
    keys += ["9", "0"]
    run = subprocess.run([program], input="\n".join(keys) + "\n",
                         capture_output=True, text=True, timeout=10)
    states = re.findall(r"^  PID 1: (.+)$", run.stdout, re.M)
    cpu = re.findall(r"^CPU: (\w+)", run.stdout, re.M)
    expected = rules.get(state, state)
    ok = (run.returncode == 0
          and states == [state, expected]
          and cpu == ["BUSY" if s == "RUNNING" else "IDLE" for s in states]
          and run.stdout.count("Rejected:") == (0 if state in rules else 1))
    return ok, expected if state in rules else "rejected"


def main():
    program = os.path.abspath(sys.argv[1])
    accepted = rejected = failed = 0
    print("| Operation | " + " | ".join(SETUP) + " |")
    print("|---" * (len(SETUP) + 1) + "|")
    for operation in OPERATIONS:
        cells = []
        for state in SETUP:
            ok, result = check(program, state, operation)
            failed += not ok
            accepted += result != "rejected"
            rejected += result == "rejected"
            cells.append(result if ok else "FAIL")
        print(f"| {operation} | " + " | ".join(cells) + " |")
    print(f"\naccepted={accepted} rejected={rejected} failed={failed}")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
