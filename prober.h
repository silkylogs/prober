/*

# Prober - Testing harness

Allows the programmer to add tests, as well as execute them.

## Usage code:
The test function in question must have the signature `bool function_name(void);`
```
bool failing_test(void) { return 2 + 2 == 5; }
bool succeeding_test(void) { return 1 + 1 == 2; }
PROBER_ADD_TEST(failing_test);
PROBER_ADD_TEST(succeeding_test);
PROBER_RUN_TESTS();
```

Sample output (stdout):
```
main.c:76:1: Test: 0000000000/0000000001: "failing_test"... Error
main.c:76:1: Test: 0000000001/0000000001: "succeeding_test"... Ok
main.c:83:1: Summary: One or more tests failed
```
*/

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#ifndef PROBER_2025_11_08_H
#define PROBER_2025_11_08_H

#define PROBER_LEVEL_LOG(LEVEL, PRINTF_FMT_STR, ...) \
	printf("%s:%d:1: " LEVEL ": " PRINTF_FMT_STR, __FILE__, __LINE__, __VA_ARGS__)
//#define PROBER_LOG(FMT_MSG, ...) PROBER_LEVEL_LOG("Log", FMT_MSG, __VA_ARGS__)
#define PROBER_WARN(FMT_MSG, ...) PROBER_LEVEL_LOG("Warning", FMT_MSG, __VA_ARGS__)

#define MAX_TESTS (0x80)
typedef struct Tests {
	bool (*(fns[MAX_TESTS]))(void);
	char *names[MAX_TESTS];
	int32_t ptr_to_top;
	int8_t padding[4];
} Tests;
static Tests g_tests = {
	.fns = {0},
	.names = {0},
	.ptr_to_top = -1,
};

#define PROBER_ADD_TEST(TEST_FN) prober_add_test(&g_tests, TEST_FN, #TEST_FN)
void prober_add_test(Tests *ts, bool (*test_fn)(void), char *name);


#define PROBER_RUN_TESTS() prober_run_tests(g_tests)
void prober_run_tests(Tests ts);

#endif