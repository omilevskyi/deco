#include "test_support.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "deco.h"
#include "dir.h"

struct dir left;
struct dir right;
struct dir *cur = &left;

int widewin     = 0;
int H           = 5;
int showhidden  = 0;
int uid         = 0;
int cmdreg      = 0;
char command[1] = { 0 };
int cpos        = 0;
char *user      = 0;
char *group     = 0;
char *tty       = 0;
char *machine   = 0;
int visualwin   = 0;
int main_pid    = 0;
int ppid        = 0;
int lang        = 0;
char editname[40];
char viewname[40];
int useredit  = 0;
int userview  = 0;
int usecshell = 0;
int viewraw   = 0;
int viewhex   = 0;
int viewtabs  = 0;
struct palette palette;
struct palette dflt_palette;

int test_quit_called    = 0;
int test_error_count    = 0;
int test_mygroup_result = 0;
char test_last_error[512];

void test_reset_stubs(void)
{
    test_quit_called    = 0;
    test_error_count    = 0;
    test_mygroup_result = 0;
    test_last_error[0]  = 0;
}

void error(const char *s, ...)
{
    va_list ap;

    ++test_error_count;
    va_start(ap, s);
    vsnprintf(test_last_error, sizeof(test_last_error), s, ap);
    va_end(ap);
}

void quitdeco(void)
{
    ++test_quit_called;
}

int mygroup(int gid)
{
    (void)gid;
    return test_mygroup_result;
}

int pagelen(int view)
{
    (void)view;
    return 10;
}
