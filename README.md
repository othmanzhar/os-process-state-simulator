# Process State Transition Simulator

## Build and run

Open Ubuntu 22.04 in WSL2, then move into the cloned project folder and run:

```sh
cd os-process-state-simulator
gcc -std=c11 -Wall -Wextra -pedantic process_state_simulator.c -o process_state_simulator
./process_state_simulator
```

## Operations

The menu creates and lists simulated processes and supports the specified admit, dispatch, I/O, suspend, activate, and terminate transitions. Each process has a unique PID. The process table holds up to 20 simulated processes, and at most one process can be RUNNING at a time.

## Working as a group

Each team member should clone the repository once, then create a separate branch for their changes:

```sh
git clone https://github.com/othmanzhar/os-process-state-simulator.git
cd os-process-state-simulator
git switch -c feature/your-name
```

After editing, build and run the program with the commands above. Then save and publish the branch:

```sh
git add process_state_simulator.c README.md .gitignore
git commit -m "Describe the change"
git push -u origin feature/your-name
```

On GitHub, open a pull request from that branch into `main`. A teammate can review it before it is merged.

## Project submission

- Report: [OS Project report](<OS Project-othmanzhar badrjelil96 skirtz-29 AYMANEAOULASS Student5.docx>)
- PDF preview: [View report PDF](<OS Project-othmanzhar badrjelil96 skirtz-29 AYMANEAOULASS Student5.pdf>)
- Test transcripts: [test-evidence.md](test-evidence.md)

The test file contains captured Ubuntu terminal text. The assignment also requests terminal screenshots; add those before final submission.