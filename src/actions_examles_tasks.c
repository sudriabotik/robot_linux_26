#include "actions_examples_tasks.h"

#include "actions_examples.h"

float action_example_dummy_cost()
{
	return 10;
}

struct lr_task action_example_dummy_task =
{
	.start_func = action_example_dummy_start,
	.cost_func = action_example_dummy_cost
};
