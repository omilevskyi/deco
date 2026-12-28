#include <criterion/criterion.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

#include "deco.h"
#include "dir.h"
#include "test_support.h"

long modtime(char *name);

static void init_dir(struct dir *d)
{
    memset(d, 0, sizeof(*d));
    d->sort = SORTNAME;
    d->view = VIEW_BRIEF;
}

static void free_dir_data(struct dir *d)
{
    int i;

    if (!d->cat)
        return;
    for (i = 0; i < d->num; ++i) {
        free(d->cat[i].info);
        free(d->cat[i].rinfo);
    }
    free(d->cat);
    d->cat = 0;
}

static int make_dir(char *path, size_t path_len)
{
    snprintf(path, path_len, "/tmp/deco-dir-XXXXXX");
    return mkdtemp(path) != 0;
}

static void remove_tree(const char *dir)
{
    char path[512];

    snprintf(path, sizeof(path), "%s/.info/sample.txt", dir);
    unlink(path);
    snprintf(path, sizeof(path), "%s/.info", dir);
    rmdir(path);
    snprintf(path, sizeof(path), "%s/subdir", dir);
    rmdir(path);
    snprintf(path, sizeof(path), "%s/a.txt", dir);
    unlink(path);
    snprintf(path, sizeof(path), "%s/b.bin", dir);
    unlink(path);
    snprintf(path, sizeof(path), "%s/.hidden", dir);
    unlink(path);
    snprintf(path, sizeof(path), "%s/sample.txt", dir);
    unlink(path);
    rmdir(dir);
}

static int write_file_mode(const char *path, const char *content, mode_t mode)
{
    int fd = open(path, O_CREAT | O_TRUNC | O_WRONLY, mode);
    size_t len;

    if (fd < 0)
        return 0;
    len = strlen(content);
    if (write(fd, content, len) != (ssize_t)len) {
        close(fd);
        return 0;
    }
    close(fd);
    return chmod(path, mode) == 0;
}

static int has_name(const struct dir *d, const char *name)
{
    int i;

    for (i = 0; i < d->num; ++i)
        if (strcmp(d->cat[i].name, name) == 0)
            return 1;
    return 0;
}

static int index_of(const struct dir *d, const char *name)
{
    int i;

    for (i = 0; i < d->num; ++i)
        if (strcmp(d->cat[i].name, name) == 0)
            return i;
    return -1;
}

Test(dir, setdir_filters_hidden_and_applies_pattern_and_retag)
{
    char cwd[512];
    char root[64];
    char path[256];
    struct dir d;
    int idx_b;

    cr_assert_not_null(getcwd(cwd, sizeof(cwd)));
    cr_assert(make_dir(root, sizeof(root)));
    snprintf(path, sizeof(path), "%s/a.txt", root);
    cr_assert(write_file_mode(path, "A", 0644));
    snprintf(path, sizeof(path), "%s/b.bin", root);
    cr_assert(write_file_mode(path, "BB", 0644));
    snprintf(path, sizeof(path), "%s/.hidden", root);
    cr_assert(write_file_mode(path, "H", 0644));
    snprintf(path, sizeof(path), "%s/subdir", root);
    cr_assert_eq(mkdir(path, 0755), 0);

    test_reset_stubs();
    init_dir(&d);
    uid        = getuid();
    showhidden = 0;

    cr_assert_eq(setdir(&d, root), 1);
    cr_assert_eq(d.nfiles, 2);
    cr_assert_eq(d.mfiles, 2);
    cr_assert_not(has_name(&d, ".hidden"));
    cr_assert(index_of(&d, "a.txt") < index_of(&d, "b.bin"));

    idx_b = index_of(&d, "b.bin");
    cr_assert_neq(idx_b, -1);
    d.cat[idx_b].tag = 1;
    d.curfile        = idx_b;
    d.topfile        = 0;

    cr_assert_eq(setdir(&d, 0), 1);
    idx_b = index_of(&d, "b.bin");
    cr_assert_neq(idx_b, -1);
    cr_assert(d.cat[idx_b].tag);
    cr_assert_eq(d.tfiles, 1);

    strcpy(d.pattern, "*.txt");
    cr_assert_eq(setdir(&d, root), 1);
    cr_assert_eq(d.nfiles, 2);
    cr_assert_eq(d.mfiles, 1);
    cr_assert(has_name(&d, "a.txt"));
    cr_assert_not(has_name(&d, "b.bin"));

    showhidden   = 1;
    d.pattern[0] = 0;
    cr_assert_eq(setdir(&d, root), 1);
    cr_assert_eq(d.nfiles, 3);
    cr_assert(has_name(&d, ".hidden"));

    free_dir_data(&d);
    chdir(cwd);
    remove_tree(root);
}

Test(dir, formatting_helpers_cover_modes_sizes_types_and_dates)
{
    struct file f;

    memset(&f, 0, sizeof(f));
    f.mode     = S_IFDIR;
    f.execable = 1;
    cr_assert_str_eq(filesize(&f), "   <DIR>");
    cr_assert_eq(filetype(&f), '/');

    f.mode     = S_IFREG;
    f.size     = 1234;
    f.execable = 0;
    cr_assert_str_eq(filesize(&f), "    1234");
    cr_assert_eq(filetype(&f), ' ');
    f.execable = 1;
    cr_assert_eq(filetype(&f), '*');

    cr_assert_str_eq(filemode(0755), "rwxr-xr-x");
    cr_assert_str_eq(filemode(0644), "rw-r--r--");
    cr_assert_str_eq(filedate(240101), "24.01.01");
}

Test(dir, exist_and_modtime_reflect_filesystem_state)
{
    char root[64];
    char path[256];
    char missing_path[] = "/tmp/deco-dir-does-not-exist";
    long mt;

    cr_assert(make_dir(root, sizeof(root)));
    snprintf(path, sizeof(path), "%s/sample.txt", root);
    cr_assert(write_file_mode(path, "sample", 0644));

    cr_assert_eq(exist(path), 'f');
    cr_assert_eq(exist(root), 'd');
    cr_assert_eq(exist(missing_path), 0);

    mt = modtime(path);
    cr_assert_gt(mt, 0);

    unlink(path);
    rmdir(root);
}

Test(dir, counttag_counts_tagged_regular_files_only)
{
    struct dir d;
    struct file files[4];

    memset(&d, 0, sizeof(d));
    memset(files, 0, sizeof(files));
    d.cat = files;
    d.num = 4;

    files[0].mode = S_IFREG;
    files[0].tag  = 1;
    files[0].size = 10;

    files[1].mode = S_IFREG;
    files[1].tag  = 0;
    files[1].size = 20;

    files[2].mode = S_IFDIR;
    files[2].tag  = 1;
    files[2].size = 30;

    files[3].mode = S_IFREG;
    files[3].tag  = 1;
    files[3].size = 40;

    counttag(&d);
    cr_assert_eq(d.tfiles, 2);
    cr_assert_eq(d.tbytes, 50);
}

Test(dir, findfile_updates_current_index)
{
    struct dir d;
    struct file files[3];
    char target[] = "beta";

    memset(&d, 0, sizeof(d));
    memset(files, 0, sizeof(files));
    strcpy(files[0].name, "alpha");
    strcpy(files[1].name, "beta");
    strcpy(files[2].name, "gamma");
    d.cat     = files;
    d.num     = 3;
    d.curfile = 0;
    d.topfile = 0;
    d.view    = VIEW_BRIEF;
    cur       = &d;

    findfile(&d, target);
    cr_assert_eq(d.curfile, 1);
}

Test(dir, setinfo_reads_info_and_falls_back_to_mtime)
{
    char cwd[512];
    char root[64];
    char path[256];
    struct dir d;
    struct file f;
    struct stat st;
    struct tm *tmv;
    unsigned long expected_date;

    cr_assert_not_null(getcwd(cwd, sizeof(cwd)));
    cr_assert(make_dir(root, sizeof(root)));
    snprintf(path, sizeof(path), "%s/sample.txt", root);
    cr_assert(write_file_mode(path, "sample", 0644));

    snprintf(path, sizeof(path), "%s/.info", root);
    cr_assert_eq(mkdir(path, 0755), 0);
    snprintf(path, sizeof(path), "%s/.info/sample.txt", root);
    cr_assert(write_file_mode(path,
                              "240101 Summary line\n"
                              "  continued\n"
                              "Russian:\n"
                              "  translated\n",
                              0644));

    memset(&d, 0, sizeof(d));
    memset(&f, 0, sizeof(f));
    strncpy(d.cwd, root, sizeof(d.cwd) - 1);
    strcpy(f.name, "sample.txt");
    stat(root, &st);
    (void)st;
    setinfo(&f, &d);
    cr_assert_eq(f.infoflag, 1);
    cr_assert_eq(f.dateflag, 1);
    cr_assert_eq(f.infodate, 240101);
    cr_assert_not_null(f.info);
    cr_assert_not_null(f.rinfo);
    cr_assert(strstr(f.info, "Summary line continued") != 0);
    cr_assert(strstr(f.rinfo, "translated") != 0);
    free(f.info);
    free(f.rinfo);

    memset(&f, 0, sizeof(f));
    strcpy(f.name, "a.txt");
    snprintf(path, sizeof(path), "%s/a.txt", root);
    cr_assert(write_file_mode(path, "A", 0644));
    stat(path, &st);
    f.mtime = st.st_mtime;
    setinfo(&f, &d);
    tmv = localtime(&f.mtime);
    expected_date =
        (unsigned long)(tmv->tm_year % 100 * 10000 + (tmv->tm_mon + 1) * 100 + tmv->tm_mday);
    cr_assert_eq(f.dateflag, 0);
    cr_assert_eq(f.infodate, expected_date);
    cr_assert_null(f.info);
    cr_assert_null(f.rinfo);

    chdir(cwd);
    remove_tree(root);
}
