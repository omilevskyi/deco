#include "test_support.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "deco.h"
#include "dir.h"
#include "scr.h"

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
char *home      = 0;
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
int LINES = 24;
int COLS  = 80;
WINDOW VScreen;

int test_quit_called    = 0;
int test_error_count    = 0;
int test_mygroup_result = 0;
int test_message_count  = 0;
int test_endmesg_count  = 0;
char test_last_error[512];
char test_last_message[512];

void test_reset_stubs(void)
{
    test_quit_called    = 0;
    test_error_count    = 0;
    test_mygroup_result = 0;
    test_message_count  = 0;
    test_endmesg_count  = 0;
    test_last_error[0]  = 0;
    test_last_message[0] = 0;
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

void message(const char *name, const char *s, ...)
{
    va_list ap;
    int n;

    ++test_message_count;
    n = snprintf(test_last_message, sizeof(test_last_message), "[%s] ", name ? name : "");
    if (n < 0)
        n = 0;
    if ((size_t)n >= sizeof(test_last_message))
        n = (int)sizeof(test_last_message) - 1;
    va_start(ap, s);
    vsnprintf(test_last_message + n, sizeof(test_last_message) - (size_t)n, s, ap);
    va_end(ap);
}

void endmesg(void)
{
    ++test_endmesg_count;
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

void hidecursor(void)
{
}

void execmd(int hit, int savhist)
{
    (void)hit;
    (void)savhist;
}

void mvcaddstr(int r, int c, const char *s)
{
    (void)r;
    (void)c;
    (void)s;
}

int KeyGet(void)
{
    return '\n';
}

void VRedraw(void)
{
}

void VSync(void)
{
}

int VStandOut(void)
{
    return 0;
}

void VStandEnd(void)
{
}

void VSetNormal(void)
{
}

int VSetDim(void)
{
    return 0;
}

void VMove(int y, int x)
{
    (void)y;
    (void)x;
}

void VPutString(const char *str)
{
    (void)str;
}

void VPutChar(int c)
{
    (void)c;
}

void VBeep(void)
{
}

BOX *VGetBox(int y, int x, int ny, int nx)
{
    (void)y;
    (void)x;
    (void)ny;
    (void)nx;
    return 0;
}

void VPrintBox(BOX *box)
{
    (void)box;
}

void VUngetBox(BOX *box)
{
    (void)box;
}

void VFreeBox(BOX *box)
{
    (void)box;
}

void VDrawBox(int r, int c, int nr, int nc)
{
    (void)r;
    (void)c;
    (void)nr;
    (void)nc;
}

void VFillBox(int r, int c, int nr, int nc, int sym)
{
    (void)r;
    (void)c;
    (void)nr;
    (void)nc;
    (void)sym;
}
