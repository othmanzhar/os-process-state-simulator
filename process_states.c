#include <stdio.h>
#include "process_states.h"

static const char *const STATE_NAMES[STATE_COUNT] = {
    "NEW", "ACTIVE READY", "SUSPENDED READY", "RUNNING",
    "ACTIVE BLOCKED", "SUSPENDED BLOCKED", "TERMINATED"
};

/* LEGAL[from][to] -- the twelve required arrows */
static const bool LEGAL[STATE_COUNT][STATE_COUNT] = {
    [STATE_NEW]               = { [STATE_ACTIVE_READY] = true,        /* 1  */
                                  [STATE_SUSPENDED_READY] = true },   /* 2  */
    [STATE_ACTIVE_READY]      = { [STATE_RUNNING] = true,             /* 3  */
                                  [STATE_SUSPENDED_READY] = true },   /* 6  */
    [STATE_RUNNING]           = { [STATE_ACTIVE_BLOCKED] = true,      /* 4  */
                                  [STATE_SUSPENDED_READY] = true,     /* 7  */
                                  [STATE_TERMINATED] = true },        /* 12 */
    [STATE_ACTIVE_BLOCKED]    = { [STATE_ACTIVE_READY] = true,        /* 5  */
                                  [STATE_SUSPENDED_BLOCKED] = true }, /* 8  */
    [STATE_SUSPENDED_READY]   = { [STATE_ACTIVE_READY] = true },      /* 9  */
    [STATE_SUSPENDED_BLOCKED] = { [STATE_ACTIVE_BLOCKED] = true,      /* 10 */
                                  [STATE_SUSPENDED_READY] = true },   /* 11 */
    [STATE_TERMINATED]        = { false }
};

const char *state_name(ProcessState s)
{
    return (s >= 0 && s < STATE_COUNT) ? STATE_NAMES[s] : "UNKNOWN";
}

bool is_transition_legal(ProcessState from, ProcessState to)
{
    if (from < 0 || from >= STATE_COUNT || to < 0 || to >= STATE_COUNT)
        return false;
    return LEGAL[from][to];
}

bool apply_transition(ProcessState *current, ProcessState to)
{
    if (!is_transition_legal(*current, to)) {
        printf("Rejected: %s -> %s is not a legal transition.\n",
               state_name(*current), state_name(to));
        return false;
    }
    printf("OK: %s -> %s\n", state_name(*current), state_name(to));
    *current = to;
    return true;
}
