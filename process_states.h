#ifndef PROCESS_STATES_H
#define PROCESS_STATES_H

#include <stdbool.h>

typedef enum {
    STATE_NEW,
    STATE_ACTIVE_READY,
    STATE_SUSPENDED_READY,
    STATE_RUNNING,
    STATE_ACTIVE_BLOCKED,
    STATE_SUSPENDED_BLOCKED,
    STATE_TERMINATED,
    STATE_COUNT
} ProcessState;

/* Display name of a state (e.g. "ACTIVE READY"). */
const char *state_name(ProcessState s);

/* true if the arrow from -> to is one of the 12 legal transitions. */
bool is_transition_legal(ProcessState from, ProcessState to);

/* Applies the transition if it is legal and returns true. Otherwise the
   state is unchanged and it returns false. The caller prints the result. */
bool apply_transition(ProcessState *current, ProcessState to);

#endif
