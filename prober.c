#include "prober.h"

void prober_add_test(Tests *ts, bool (*test_fn)(void), char *name) {
	ts->ptr_to_top++;

	if (ts->ptr_to_top >= MAX_TESTS) {
		PROBER_WARN(
			"The number of tests has overflowed the limit (%d) of the container.",
			ts->ptr_to_top
		);

		ts->ptr_to_top %= MAX_TESTS;
	}

	ts->fns[ts->ptr_to_top] = test_fn;
	ts->names[ts->ptr_to_top] = name;
}

void prober_run_tests(Tests ts) {
	bool all_ok = true, ok;
	for (int32_t i = 0; i <= ts.ptr_to_top; ++i) {
		PROBER_LEVEL_LOG(
			"Test",
			"%5.5d/%5.5d: \"%s\"... %s\n",
			i+1, ts.ptr_to_top+1,
			ts.names[i],
			(ok = (ts.fns[i])())? "Ok" : "Error"
		);
		all_ok &= ok;
	}

	PROBER_LEVEL_LOG(
		"Summary", "%s\n",
		all_ok? "All tests passed" : "One or more tests failed"
	);
}
