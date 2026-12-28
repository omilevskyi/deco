#include <criterion/criterion.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "deco.h"

static void format_expected_time(time_t ts, char *out, size_t outsz)
{
    static const char *month_names = "JanFebMarAprMayJunJulAugSepOctNovDec";
    struct tm *t                   = localtime(&ts);
    int year = (t->tm_year < 100) ? (1900 + t->tm_year) : (2000 + t->tm_year - 100);

    snprintf(out, outsz, "%2d-%.3s-%04d %02d:%02d:%02d", t->tm_mday, &month_names[t->tm_mon * 3],
             year, t->tm_hour, t->tm_min, t->tm_sec);
}

Test(ut, timestr_formats_local_time)
{
    struct tm tmv = {
        .tm_year  = 124,
        .tm_mon   = 0,
        .tm_mday  = 2,
        .tm_hour  = 3,
        .tm_min   = 4,
        .tm_sec   = 5,
        .tm_isdst = -1,
    };
    time_t ts = mktime(&tmv);
    char expected[32];

    format_expected_time(ts, expected, sizeof(expected));
    cr_assert_str_eq(timestr(ts), expected);
}

Test(ut, getmachine_returns_non_empty_name)
{
    char *m = getmachine();

    cr_assert_not_null(m);
    cr_assert_neq(m[0], '\0');
}

Test(ut, extension_handles_special_and_common_cases)
{
    cr_assert_str_eq(extension(".."), "");
    cr_assert_str_eq(extension(".bashrc"), "");
    cr_assert_str_eq(extension("archive.tar.gz"), ".gz");
    cr_assert_str_eq(extension("plain"), "");
}

Test(ut, ltoac_adds_thousand_delimiters)
{
    cr_assert_str_eq(ltoac(0), "0");
    cr_assert_str_eq(ltoac(12), "12");
    cr_assert_str_eq(ltoac(1234), "1,234");
    cr_assert_str_eq(ltoac(123456789), "123,456,789");
}

Test(ut, basename_extracts_name_without_extension)
{
    char path1[] = "/tmp/name.ext";
    char path2[] = "simple";
    char path3[] = "/tmp/";

    cr_assert_str_eq(basename(path1), "name");
    cr_assert_str_eq(basename(path2), "simple");
    cr_assert_str_eq(basename(path3), "");
}

Test(ut, strtail_returns_tail_by_delimiter_and_width)
{
    char path[]  = "/home/user/projects/deco";
    char small[] = "abc";

    cr_assert_str_eq(strtail(path, '/', 8), "deco");
    cr_assert_str_eq(strtail(small, '/', 8), "abc");
}

Test(ut, strbcmp_accepts_exact_or_with_space_suffix_only)
{
    char name[] = "abc";
    char pat[]  = "abc";

    cr_assert(match(name, pat), "sanity check for match helper");
    cr_assert(strbcmp("cmd arg", "cmd"));
    cr_assert(strbcmp("cmd", "cmd"));
    cr_assert_not(strbcmp("cmdarg", "cmd"));
    cr_assert_not(strbcmp("cm", "cmd"));
}

Test(ut, match_supports_wildcards_ranges_and_negation)
{
    char name1[] = "notes.txt";
    char pat1[]  = "*.txt";
    char name2[] = "a9";
    char pat2[]  = "a[0-9]";
    char name3[] = "ab";
    char pat3[]  = "a?";
    char name4[] = "ab";
    char pat4[]  = "a[!b]";
    char name5[] = "main.c";
    char pat5[]  = "^*.c";
    char name6[] = "readme.md";
    char pat6[]  = "^*.c";

    cr_assert(match(name1, pat1));
    cr_assert(match(name2, pat2));
    cr_assert(match(name3, pat3));
    cr_assert_not(match(name4, pat4));
    cr_assert_not(match(name5, pat5));
    cr_assert(match(name6, pat6));
}

Test(ut, mdup_returns_independent_copy)
{
    char src[] = "copy-me";
    char *dup  = mdup(src);

    cr_assert_not_null(dup);
    cr_assert_str_eq(dup, src);
    src[0] = 'X';
    cr_assert_str_eq(dup, "copy-me");
    free(dup);
}

Test(ut, outerr_replaces_escape_character)
{
    int out_pipe[2];
    int saved_stderr;
    char buffer[128];
    ssize_t nread;

    cr_assert_eq(pipe(out_pipe), 0);
    saved_stderr = dup(2);
    cr_assert_neq(saved_stderr, -1);
    cr_assert_eq(dup2(out_pipe[1], 2), 2);

    outerr("pre\033post %d\n", 7);
    close(out_pipe[1]);
    cr_assert_eq(dup2(saved_stderr, 2), 2);
    close(saved_stderr);

    nread = read(out_pipe[0], buffer, sizeof(buffer) - 1);
    close(out_pipe[0]);
    cr_assert_gt(nread, 0);
    buffer[nread] = 0;
    cr_assert(strstr(buffer, "pre[post 7\n") != 0, "stderr output was: %s", buffer);
}
