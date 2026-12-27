#include <criterion/criterion.h>
#include <string.h>

#include "env.h"

static void reset_env(void)
{
    EnvInit(0);
}

Test(env, init_copies_source_strings)
{
    char first[]  = "ONE=1";
    char second[] = "TWO=2";
    char *src[]   = { first, second, 0 };

    reset_env();
    EnvInit(src);
    first[4] = '9';

    cr_assert_str_eq(EnvGet("ONE"), "1");
    cr_assert_str_eq(EnvGet("TWO"), "2");
}

Test(env, put_adds_and_replaces_variable)
{
    char *src[] = { "A=1", 0 };

    reset_env();
    EnvInit(src);
    EnvPut("B", "xyz");
    cr_assert_str_eq(EnvGet("B"), "xyz");

    EnvPut("A", "42");
    cr_assert_str_eq(EnvGet("A"), "42");
}

Test(env, put_null_value_becomes_empty_string)
{
    char *empty[] = { 0 };

    reset_env();
    EnvInit(empty);
    EnvPut("EMPTY", 0);

    cr_assert_str_eq(EnvGet("EMPTY"), "");
}

Test(env, delete_existing_variable_compacts_vector)
{
    char *src[] = { "A=1", "B=2", "C=3", 0 };

    reset_env();
    EnvInit(src);
    EnvDelete("B");

    cr_assert_str_eq(EnvGet("A"), "1");
    cr_assert_null(EnvGet("B"));
    cr_assert_str_eq(EnvGet("C"), "3");
}

Test(env, delete_nonexistent_or_null_name_is_noop)
{
    char *src[] = { "A=1", 0 };

    reset_env();
    EnvInit(src);
    EnvDelete("MISSING");
    EnvDelete(0);

    cr_assert_str_eq(EnvGet("A"), "1");
}

Test(env, put_null_name_is_noop)
{
    char *src[] = { "A=1", 0 };

    reset_env();
    EnvInit(src);
    EnvPut(0, "x");

    cr_assert_str_eq(EnvGet("A"), "1");
}
