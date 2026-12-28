#include <criterion/criterion.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "test_support.h"

/* Self-contained for runners that do not link ex.c explicitly. */
#include "../ex.c"

static int make_tmp_home(char *path, size_t path_len)
{
    snprintf(path, path_len, "/tmp/deco-writeinit-XXXXXX");
    return mkdtemp(path) != 0;
}

static void initfile_path(const char *home_dir, char *path, size_t path_len)
{
    snprintf(path, path_len, "%s/.decoini", home_dir);
}

static void cleanup_home(const char *home_dir)
{
    char path[512];

    initfile_path(home_dir, path, sizeof(path));
    unlink(path);
    rmdir(home_dir);
}

static void read_initfile(const char *home_dir, char *out, size_t out_len)
{
    char path[512];
    FILE *f;
    size_t nread;

    initfile_path(home_dir, path, sizeof(path));
    f = fopen(path, "rb");
    cr_assert_not_null(f, "cannot open %s", path);
    nread = fread(out, 1, out_len - 1, f);
    cr_assert(feof(f), "output exceeded buffer while reading %s", path);
    fclose(f);
    out[nread] = 0;
}

static void reset_writeinit_state(void)
{
    memset(&left, 0, sizeof(left));
    memset(&right, 0, sizeof(right));
    memset(viewname, 0, sizeof(viewname));
    memset(editname, 0, sizeof(editname));
    memset(&palette, 0, sizeof(palette));
    memset(&dflt_palette, 0, sizeof(dflt_palette));

    left.view      = VIEW_BRIEF;
    right.view     = VIEW_BRIEF;
    left.sort      = SORTEXT;
    right.sort     = SORTEXT;
    left.alignext  = 1;
    right.alignext = 1;
    left.typesort  = 1;
    right.typesort = 1;
    showhidden     = 1;
    widewin        = 0;
    usecshell      = 0;
    viewraw        = 0;
    viewhex        = 0;
    viewtabs       = 0;
    userview       = 0;
    useredit       = 0;
    H              = 0;
    LINES          = 24;
    test_reset_stubs();
}

Test(ex_writeinit, writes_full_configuration_payload)
{
    char home_dir[64];
    char out[2048];

    cr_assert(make_tmp_home(home_dir, sizeof(home_dir)));
    reset_writeinit_state();
    home = home_dir;

    left.view    = VIEW_FULL;
    right.view   = VIEW_WIDE;
    left.status  = 1;
    right.status = 1;
    left.sort    = SORTNAME;
    right.sort   = SORTSIZE;
    strcpy(left.pattern, "left*");
    strcpy(right.pattern, "right?");
    usecshell      = 1;
    H              = LINES - 7;
    widewin        = 1;
    showhidden     = 0;
    viewraw        = 1;
    viewhex        = 1;
    viewtabs       = 1;
    userview       = 1;
    useredit       = 1;
    left.alignext  = 0;
    right.alignext = 0;
    left.typesort  = 0;
    right.typesort = 0;
    left.revsort   = 1;
    right.revsort  = 1;
    strcpy(viewname, "myview");
    strcpy(editname, "myedit");

    palette.fg        = 11;
    palette.bg        = 12;
    palette.revfg     = 13;
    palette.revbg     = 14;
    palette.boldfg    = 15;
    palette.boldbg    = 16;
    palette.boldrevfg = 17;
    palette.boldrevbg = 18;
    palette.dimfg     = 19;
    palette.dimbg     = 20;
    palette.dimrevfg  = 21;
    palette.dimrevbg  = 22;

    writeinitfile();
    read_initfile(home_dir, out, sizeof(out));

    cr_assert_str_eq(out,
                     "lf\n"
                     "rw\n"
                     "ls\n"
                     "rs\n"
                     "lon\n"
                     "roz\n"
                     "lpleft*\n"
                     "rpright?\n"
                     "c\n"
                     "f\n"
                     "w\n"
                     "h\n"
                     "er\n"
                     "eh\n"
                     "et\n"
                     "vb\n"
                     "eb\n"
                     "la\n"
                     "ra\n"
                     "lt\n"
                     "rt\n"
                     "lr\n"
                     "rr\n"
                     "vnmyview\n"
                     "enmyedit\n"
                     "pnf11\n"
                     "pnb12\n"
                     "pnrf13\n"
                     "pnrb14\n"
                     "pbf15\n"
                     "pbb16\n"
                     "pbrf17\n"
                     "pbrb18\n"
                     "pdf19\n"
                     "pdb20\n"
                     "pdrf21\n"
                     "pdrb22\n");
    cr_assert_eq(test_error_count, 0);
    cr_assert_eq(test_message_count, 1);
    cr_assert_eq(test_endmesg_count, 1);

    cleanup_home(home_dir);
}

Test(ex_writeinit, writes_all_view_variants_for_each_panel)
{
    struct {
        int view;
        const char *line;
    } left_cases[] = {
        { VIEW_LONG, "ll\n" },
        { VIEW_WIDE, "lw\n" },
        { VIEW_FULL, "lf\n" },
        { VIEW_INFO, "li\n" },
    };
    struct {
        int view;
        const char *line;
    } right_cases[] = {
        { VIEW_LONG, "rl\n" },
        { VIEW_WIDE, "rw\n" },
        { VIEW_FULL, "rf\n" },
        { VIEW_INFO, "ri\n" },
    };
    char home_dir[64];
    char out[128];
    size_t i;

    cr_assert(make_tmp_home(home_dir, sizeof(home_dir)));
    home = home_dir;

    for (i = 0; i < sizeof(left_cases) / sizeof(left_cases[0]); ++i) {
        reset_writeinit_state();
        home      = home_dir;
        left.view = left_cases[i].view;
        writeinitfile();
        read_initfile(home_dir, out, sizeof(out));
        cr_assert_str_eq(out, left_cases[i].line);
    }

    for (i = 0; i < sizeof(right_cases) / sizeof(right_cases[0]); ++i) {
        reset_writeinit_state();
        home       = home_dir;
        right.view = right_cases[i].view;
        writeinitfile();
        read_initfile(home_dir, out, sizeof(out));
        cr_assert_str_eq(out, right_cases[i].line);
    }

    cleanup_home(home_dir);
}

Test(ex_writeinit, writes_all_sort_variants_for_each_panel)
{
    struct {
        int sort;
        const char *line;
    } left_cases[] = {
        { SORTEXT, "" },       { SORTNAME, "lon\n" }, { SORTTIME, "lot\n" },
        { SORTSIZE, "loz\n" }, { SORTSKIP, "lou\n" },
    };
    struct {
        int sort;
        const char *line;
    } right_cases[] = {
        { SORTEXT, "" },       { SORTNAME, "ron\n" }, { SORTTIME, "rot\n" },
        { SORTSIZE, "roz\n" }, { SORTSKIP, "rou\n" },
    };
    char home_dir[64];
    char out[128];
    size_t i;

    cr_assert(make_tmp_home(home_dir, sizeof(home_dir)));
    home = home_dir;

    for (i = 0; i < sizeof(left_cases) / sizeof(left_cases[0]); ++i) {
        reset_writeinit_state();
        home      = home_dir;
        left.sort = left_cases[i].sort;
        writeinitfile();
        read_initfile(home_dir, out, sizeof(out));
        cr_assert_str_eq(out, left_cases[i].line);
    }

    for (i = 0; i < sizeof(right_cases) / sizeof(right_cases[0]); ++i) {
        reset_writeinit_state();
        home       = home_dir;
        right.sort = right_cases[i].sort;
        writeinitfile();
        read_initfile(home_dir, out, sizeof(out));
        cr_assert_str_eq(out, right_cases[i].line);
    }

    cleanup_home(home_dir);
}

Test(ex_writeinit, reports_too_long_home_path)
{
    char long_home[600];

    reset_writeinit_state();
    memset(long_home, 'a', sizeof(long_home) - 1);
    long_home[sizeof(long_home) - 1] = 0;
    home                             = long_home;

    writeinitfile();

    cr_assert_eq(test_error_count, 1);
    cr_assert_str_eq(test_last_error, "fname is too long");
    cr_assert_eq(test_message_count, 0);
    cr_assert_eq(test_endmesg_count, 0);
}

Test(ex_writeinit, reports_create_error_when_home_is_missing)
{
    char home_dir[64];
    char missing_home[128];

    cr_assert(make_tmp_home(home_dir, sizeof(home_dir)));
    reset_writeinit_state();
    snprintf(missing_home, sizeof(missing_home), "%s/missing-subdir", home_dir);
    home = missing_home;

    writeinitfile();

    cr_assert_eq(test_error_count, 1);
    cr_assert(strstr(test_last_error, "Cannot create ") == test_last_error);
    cr_assert_eq(test_message_count, 0);
    cr_assert_eq(test_endmesg_count, 0);

    rmdir(home_dir);
}
