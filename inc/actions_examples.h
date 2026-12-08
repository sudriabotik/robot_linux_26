#ifndef __ACTIONS_EXAMPLES_H
#define __ACTIONS_EXAMPLES_H

#include "lr_action.h"
#include "csb_statemachine.h"


struct lr_action action_example_dummy;

union example_actions
{
	struct csb_sm_core core;
};

struct csb_sm_core action_example_dummy_start();

#define MAX_EXAMPLE_ACTION_SIZE sizeof(union example_actions)

#endif

