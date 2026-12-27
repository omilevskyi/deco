#ifndef TEST_SUPPORT_H
#define TEST_SUPPORT_H

extern int test_quit_called;
extern int test_error_count;
extern int test_mygroup_result;
extern char test_last_error[512];

void test_reset_stubs(void);

#endif
