#include <criterion/criterion.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "rec.h"
#include "test_support.h"

static int make_temp_file(char *path, size_t path_len, const char *content)
{
    int fd;
    ssize_t content_len = (ssize_t)strlen(content);

    snprintf(path, path_len, "/tmp/deco-rec-XXXXXX");
    fd = mkstemp(path);
    if (fd < 0)
        return -1;
    if (write(fd, content, (size_t)content_len) != content_len) {
        close(fd);
        unlink(path);
        return -1;
    }
    lseek(fd, 0, SEEK_SET);
    return fd;
}

static ssize_t slurp_file(const char *path, char *out, size_t out_len)
{
    int fd = open(path, O_RDONLY);
    ssize_t nread;

    if (fd < 0)
        return -1;
    nread = read(fd, out, out_len - 1);
    close(fd);
    if (nread >= 0)
        out[nread] = 0;
    return nread;
}

static void close_and_free_record(REC *r)
{
    if (!r)
        return;
    RecClose(r);
    free(r);
}

Test(rec, open_reads_lines_and_cache_get)
{
    char path[64];
    int fd = make_temp_file(path, sizeof(path), "alpha\nbeta\n");
    REC *r;
    LINE *line0;
    LINE *line1;

    cr_assert_neq(fd, -1);
    r = RecOpen(fd, 0);
    cr_assert_not_null(r);
    cr_assert_eq(r->len, 2);
    cr_assert_eq(r->broken, 0);

    line0 = RecGet(r, 0);
    line1 = RecGet(r, 1);
    cr_assert_not_null(line0);
    cr_assert_not_null(line1);
    cr_assert_eq(line0->len, 5);
    cr_assert_eq(line1->len, 4);
    cr_assert(strncmp(line0->ptr, "alpha", 5) == 0);
    cr_assert(strncmp(line1->ptr, "beta", 4) == 0);
    cr_assert_null(RecGet(r, -1));
    cr_assert_null(RecGet(r, 2));

    close_and_free_record(r);
    close(fd);
    unlink(path);
}

Test(rec, open_tracks_broken_last_line_and_break_clears_flag)
{
    char path[64];
    int fd = make_temp_file(path, sizeof(path), "one\nlast");
    REC *r;
    LINE *line1;

    cr_assert_neq(fd, -1);
    r = RecOpen(fd, 0);
    cr_assert_not_null(r);
    cr_assert_eq(r->broken, 1);

    RecBreak(r);
    line1 = RecGet(r, 1);
    cr_assert_not_null(line1);
    cr_assert_not(line1->noeoln);

    close_and_free_record(r);
    close(fd);
    unlink(path);
}

Test(rec, ins_and_del_char_modify_line_content)
{
    char path[64];
    int fd = make_temp_file(path, sizeof(path), "abc\n");
    REC *r;
    LINE *line;

    cr_assert_neq(fd, -1);
    r = RecOpen(fd, 1);
    cr_assert_not_null(r);

    RecInsChar(r, 0, 1, 'X');
    line = RecGet(r, 0);
    cr_assert_eq(line->len, 4);
    cr_assert(strncmp(line->ptr, "aXbc", 4) == 0);

    RecDelChar(r, 0, 2);
    line = RecGet(r, 0);
    cr_assert_eq(line->len, 3);
    cr_assert(strncmp(line->ptr, "aXc", 3) == 0);

    RecDelChar(r, 0, 42);
    line = RecGet(r, 0);
    cr_assert_eq(line->len, 3);
    cr_assert(strncmp(line->ptr, "aXc", 3) == 0);

    close_and_free_record(r);
    close(fd);
    unlink(path);
}

Test(rec, ins_and_del_line_update_length_and_indexes)
{
    char path[64];
    int fd = make_temp_file(path, sizeof(path), "l1\nl2\n");
    REC *r;
    LINE *inserted;

    cr_assert_neq(fd, -1);
    r = RecOpen(fd, 1);
    cr_assert_not_null(r);

    RecInsLine(r, 1);
    cr_assert_eq(r->len, 3);
    inserted = RecGet(r, 1);
    cr_assert_not_null(inserted);
    cr_assert_eq(inserted->len, 0);

    RecDelLine(r, 1);
    cr_assert_eq(r->len, 2);

    RecInsLine(r, -1);
    cr_assert_eq(r->len, 2);
    RecDelLine(r, 2);
    cr_assert_eq(r->len, 2);

    close_and_free_record(r);
    close(fd);
    unlink(path);
}

Test(rec, save_writes_modified_file_and_preserves_backup)
{
    char path[64];
    char bak_path[80];
    char out[128];
    int fd = make_temp_file(path, sizeof(path), "a\nb\n");
    REC *r;

    cr_assert_neq(fd, -1);
    r = RecOpen(fd, 1);
    cr_assert_not_null(r);

    RecInsChar(r, 0, 1, 'x');
    cr_assert_eq(RecSave(r, path), 0);

    snprintf(bak_path, sizeof(bak_path), "%s.b", path);
    cr_assert_gt(slurp_file(path, out, sizeof(out)), 0);
    cr_assert_str_eq(out, "ax\nb\n");
    cr_assert_gt(slurp_file(bak_path, out, sizeof(out)), 0);
    cr_assert_str_eq(out, "a\nb\n");

    close_and_free_record(r);
    unlink(bak_path);
    unlink(path);
}

Test(rec, put_marks_line_modified)
{
    char path[64];
    int fd = make_temp_file(path, sizeof(path), "xy\n");
    REC *r;
    LINE *line;

    cr_assert_neq(fd, -1);
    r = RecOpen(fd, 1);
    cr_assert_not_null(r);

    line = RecGet(r, 0);
    cr_assert_not_null(line);
    cr_assert_eq(line->mod, 0);
    RecPut(line, line->len);
    cr_assert_eq(line->mod, 1);
    cr_assert_eq(line->oldlen, 2);

    close_and_free_record(r);
    close(fd);
    unlink(path);
}
