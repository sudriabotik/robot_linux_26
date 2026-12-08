#include "actions_examples.h"
#include "csb_statemachine.h"
#include "lr_tasks.h"

#include <stdio.h>


// action definition example

void action_example_dummy_state_wake(struct csb_sm_core *core)
{
	printf("dummy action started");
};

void action_example_dummy_state_run(struct csb_sm_core *core)
{
	csb_sm_stop(core);
};

void action_example_dummy_state_stop(struct csb_sm_core *core)
{
	printf("dummy action stopped");
};

struct csb_sm_state _action_example_dummy_state =
{
	.wake = action_example_dummy_state_wake,
	.run = action_example_dummy_state_run,
	.stop = action_example_dummy_state_stop
};

struct csb_sm_core action_example_dummy_start()
{
	struct csb_sm_core sm = (struct csb_sm_core){};
	csb_sm_switch(&sm, &_action_example_dummy_state);
	return sm;
}

