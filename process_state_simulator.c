#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 20
#define INPUT_SIZE 128

typedef enum {
    STATE_NEW,
    STATE_READY_ACTIVE,
    STATE_READY_SUSPENDED,
    STATE_RUNNING,
    STATE_BLOCKED_ACTIVE,
    STATE_BLOCKED_SUSPENDED,
    STATE_TERMINATED
} ProcessState;

typedef struct {
    int pid;
    ProcessState state;
} Process;

static const char *state_name(ProcessState state)
{
    switch (state) {
    case STATE_NEW:
        return "NEW";
    case STATE_READY_ACTIVE:
        return "ACTIVE READY";
    case STATE_READY_SUSPENDED:
        return "SUSPENDED READY";
    case STATE_RUNNING:
        return "RUNNING";
    case STATE_BLOCKED_ACTIVE:
        return "ACTIVE BLOCKED";
    case STATE_BLOCKED_SUSPENDED:
        return "SUSPENDED BLOCKED";
    case STATE_TERMINATED:
        return "TERMINATED";
    }
    return "UNKNOWN";
}

/* Return 1 after reading an integer, or 0 when input reaches EOF. */
static int read_integer(const char *prompt, int *value)
{
    char line[INPUT_SIZE];

    for (;;) {
        char *end;
        long parsed;

        fputs(prompt, stdout);
        if (fgets(line, sizeof line, stdin) == NULL) {
            return 0;
        }

        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                /* Discard the rest of an overlong input line. */
            }
            puts("Rejected: input is too long. Enter a shorter integer.");
            continue;
        }

        errno = 0;
        parsed = strtol(line, &end, 10);
        if (end == line || errno == ERANGE || parsed < INT_MIN || parsed > INT_MAX) {
            puts("Enter a valid integer.");
            continue;
        }

        while (*end != '\0' && isspace((unsigned char)*end)) {
            ++end;
        }
        if (*end != '\0') {
            puts("Enter a valid integer.");
            continue;
        }

        *value = (int)parsed;
        return 1;
    }
}

static int find_process_index(const Process processes[], size_t count, int pid)
{
    size_t i;

    for (i = 0; i < count; ++i) {
        if (processes[i].pid == pid) {
            return (int)i;
        }
    }
    return -1;
}

/* Return 1 if found, 0 if the PID is unknown, or -1 on EOF. */
static int select_process(Process processes[], size_t count, Process **selected)
{
    int pid;
    int index;

    if (!read_integer("Enter PID: ", &pid)) {
        return -1;
    }

    index = find_process_index(processes, count, pid);
    if (index < 0) {
        printf("Rejected: PID %d was not found. No process state changed.\n", pid);
        return 0;
    }

    *selected = &processes[index];
    return 1;
}

static void reject_state(const Process *process, const char *operation)
{
    printf("Rejected: %s is not allowed from state %s. State unchanged.\n",
           operation, state_name(process->state));
}

static void change_state(Process *process, ProcessState destination)
{
    ProcessState previous = process->state;

    printf("Transition succeeded: PID %d: %s -> %s.\n",
           process->pid, state_name(previous), state_name(destination));
    process->state = destination;
}

/* Action functions return 1 when input reaches EOF, otherwise 0. */
static int create_process(Process processes[], size_t *count)
{
    int pid;

    if (*count >= MAX_PROCESSES) {
        printf("Rejected: the process table is full (maximum %d processes).\n",
               MAX_PROCESSES);
        return 0;
    }
    if (!read_integer("Enter new PID: ", &pid)) {
        return 1;
    }
    if (pid <= 0) {
        printf("Rejected: PID %d is not a positive integer. No process was created.\n", pid);
        return 0;
    }
    if (find_process_index(processes, *count, pid) >= 0) {
        printf("Rejected: PID %d already exists. No process was created.\n", pid);
        return 0;
    }

    processes[*count].pid = pid;
    processes[*count].state = STATE_NEW;
    ++(*count);
    printf("Process created: PID %d, state %s.\n", pid, state_name(STATE_NEW));
    return 0;
}

static int admit_process(Process processes[], size_t count)
{
    Process *process;
    int status = select_process(processes, count, &process);
    int destination;

    if (status < 0) {
        return 1;
    }
    if (status == 0) {
        return 0;
    }
    if (process->state != STATE_NEW) {
        reject_state(process, "Admit");
        return 0;
    }

    puts("Admit to: 1. ACTIVE READY  2. SUSPENDED READY");
    if (!read_integer("Select destination: ", &destination)) {
        return 1;
    }
    if (destination == 1) {
        change_state(process, STATE_READY_ACTIVE);
    } else if (destination == 2) {
        change_state(process, STATE_READY_SUSPENDED);
    } else {
        puts("Rejected: select 1 or 2. State unchanged.");
    }
    return 0;
}

static int dispatch_process(Process processes[], size_t count, int *running_index)
{
    Process *process;
    int status = select_process(processes, count, &process);

    if (status < 0) {
        return 1;
    }
    if (status == 0) {
        return 0;
    }
    if (process->state != STATE_READY_ACTIVE) {
        reject_state(process, "Dispatch");
        return 0;
    }
    if (*running_index >= 0) {
        printf("Rejected: CPU is busy with PID %d. State remains %s.\n",
               processes[*running_index].pid, state_name(process->state));
        return 0;
    }

    *running_index = (int)(process - processes);
    change_state(process, STATE_RUNNING);
    return 0;
}

static int request_io(Process processes[], size_t count, int *running_index)
{
    Process *process;
    int status = select_process(processes, count, &process);

    if (status < 0) {
        return 1;
    }
    if (status == 0) {
        return 0;
    }
    if (process->state != STATE_RUNNING) {
        reject_state(process, "Request I/O");
        return 0;
    }

    change_state(process, STATE_BLOCKED_ACTIVE);
    *running_index = -1;
    puts("CPU released; it is now idle.");
    return 0;
}

static int complete_io(Process processes[], size_t count)
{
    Process *process;
    int status = select_process(processes, count, &process);

    if (status < 0) {
        return 1;
    }
    if (status == 0) {
        return 0;
    }

    if (process->state == STATE_BLOCKED_ACTIVE) {
        change_state(process, STATE_READY_ACTIVE);
    } else if (process->state == STATE_BLOCKED_SUSPENDED) {
        change_state(process, STATE_READY_SUSPENDED);
    } else {
        reject_state(process, "Complete I/O");
    }
    return 0;
}

static int suspend_process(Process processes[], size_t count, int *running_index)
{
    Process *process;
    int status = select_process(processes, count, &process);

    if (status < 0) {
        return 1;
    }
    if (status == 0) {
        return 0;
    }

    if (process->state == STATE_READY_ACTIVE) {
        change_state(process, STATE_READY_SUSPENDED);
    } else if (process->state == STATE_RUNNING) {
        change_state(process, STATE_READY_SUSPENDED);
        *running_index = -1;
        puts("CPU released; it is now idle.");
    } else if (process->state == STATE_BLOCKED_ACTIVE) {
        change_state(process, STATE_BLOCKED_SUSPENDED);
    } else {
        reject_state(process, "Suspend");
    }
    return 0;
}

static int activate_process(Process processes[], size_t count)
{
    Process *process;
    int status = select_process(processes, count, &process);

    if (status < 0) {
        return 1;
    }
    if (status == 0) {
        return 0;
    }

    if (process->state == STATE_READY_SUSPENDED) {
        change_state(process, STATE_READY_ACTIVE);
    } else if (process->state == STATE_BLOCKED_SUSPENDED) {
        change_state(process, STATE_BLOCKED_ACTIVE);
    } else {
        reject_state(process, "Activate");
    }
    return 0;
}

static int terminate_process(Process processes[], size_t count, int *running_index)
{
    Process *process;
    int status = select_process(processes, count, &process);

    if (status < 0) {
        return 1;
    }
    if (status == 0) {
        return 0;
    }
    if (process->state != STATE_RUNNING) {
        reject_state(process, "Terminate");
        return 0;
    }

    change_state(process, STATE_TERMINATED);
    *running_index = -1;
    puts("CPU released; it is now idle.");
    return 0;
}

static void list_processes(const Process processes[], size_t count, int running_index)
{
    size_t i;

    if (count == 0) {
        puts("No processes have been created.");
    } else {
        puts("Processes:");
        for (i = 0; i < count; ++i) {
            printf("  PID %d: %s\n", processes[i].pid,
                   state_name(processes[i].state));
        }
    }

    if (running_index < 0) {
        puts("CPU: IDLE");
    } else {
        printf("CPU: BUSY (PID %d)\n", processes[running_index].pid);
    }
}

static void show_menu(void)
{
    puts("\nProcess State Transition Simulator");
    puts("1. Create process");
    puts("2. Admit process");
    puts("3. Dispatch process");
    puts("4. Request I/O");
    puts("5. Complete I/O event");
    puts("6. Suspend process");
    puts("7. Activate process");
    puts("8. Terminate process");
    puts("9. List processes");
    puts("0. Exit");
}

int main(void)
{
    Process processes[MAX_PROCESSES];
    size_t count = 0;
    int running_index = -1;
    int choice;

    for (;;) {
        show_menu();
        if (!read_integer("Select an operation: ", &choice)) {
            puts("Input closed. Exiting.");
            break;
        }

        switch (choice) {
        case 1:
            if (create_process(processes, &count)) {
                return 0;
            }
            break;
        case 2:
            if (admit_process(processes, count)) {
                return 0;
            }
            break;
        case 3:
            if (dispatch_process(processes, count, &running_index)) {
                return 0;
            }
            break;
        case 4:
            if (request_io(processes, count, &running_index)) {
                return 0;
            }
            break;
        case 5:
            if (complete_io(processes, count)) {
                return 0;
            }
            break;
        case 6:
            if (suspend_process(processes, count, &running_index)) {
                return 0;
            }
            break;
        case 7:
            if (activate_process(processes, count)) {
                return 0;
            }
            break;
        case 8:
            if (terminate_process(processes, count, &running_index)) {
                return 0;
            }
            break;
        case 9:
            list_processes(processes, count, running_index);
            break;
        case 0:
            puts("Exiting.");
            return 0;
        default:
            puts("Rejected: choose a menu option from 0 to 9.");
            break;
        }
    }

    return 0;
}
