#include "deco.h"
#include "dir.h"
#include "menu.h"
#include "scr.h"

/* menu handler */

menufunc setfull, reread, directory, setpattern, makelink, viewinfo, editinfo;
menufunc redraw, shell, cmpdir, fullscreen, setshellname, setviewname;
menufunc seteditname, switchalign, setsort, setrevsort;
menufunc settypesort, switchhidden;

#ifdef S_IFLNK
menufunc makeslink;
#endif

#define SM(name, key, exec)      { name, exec, key, 0, 0, 0 }
#define MENU(name, key, submenu) { name, submenu, 0, key, 0, 0, 0, 0, 0 }

static struct submenu lmenu[] = {
    // clang-format off
    SM("Brief",               'b', setfull),
    SM("Long",                'l', setfull),
    SM("Wide",                'w', setfull),
    SM("Full",                'f', setfull),
    SM("Info",                'i', setfull),
    SM("Status           ^L", 's', (menufunc*)setstatus),
    SM("Align extensions",    'a', switchalign),
    SM("",                    0,   0),
    SM("sort by Name",        'n', setsort),
    SM("eXtension",           'x', setsort),
    SM("Time",                't', setsort),
    SM("siZe",                'z', setsort),
    SM("Unsorted",            'u', setsort),
    SM("Reverse",             'r', setrevsort),
    SM("sort by tYpe",        'y', settypesort),
    SM("",                    0,   0),
    SM("Re-read          ^R", 'r', reread),
    SM("Pattern",             'p', setpattern),
    SM(0,                     0,   0),
    // clang-format on
};

static struct submenu rmenu[] = {
    // clang-format off
    SM("Brief",               'b', setfull),
    SM("Long",                'l', setfull),
    SM("Wide",                'w', setfull),
    SM("Full",                'f', setfull),
    SM("Info",                'i', setfull),
    SM("Status           ^L", 's', (menufunc*)setstatus),
    SM("Align extensions",    'a', switchalign),
    SM("",                    0,   0),
    SM("sort by Name",        'n', setsort),
    SM("eXtension",           'x', setsort),
    SM("Time",                't', setsort),
    SM("siZe",                'z', setsort),
    SM("Unsorted",            'u', setsort),
    SM("Reverse",             'r', setrevsort),
    SM("sort by tYpe",        'y', settypesort),
    SM("",                    0,   0),
    SM("Re-read          ^R", 'r', reread),
    SM("Pattern",             'p', setpattern),
    SM(0,                     0,   0),
    // clang-format on
};

static struct submenu fmenu[] = {
    // clang-format off
    SM("Help             F1", 'h', (menufunc*)genhelp),
    SM("User menu        F2", 'u', (menufunc*)usermenu),
    SM("View             F3", 'v', (menufunc*)view),
    SM("View Info",           'i', viewinfo),
    SM("Edit             F4", 'e', (menufunc*)edit),
    SM("Edit Info",           'n', editinfo),
    SM("Copy             F5", 'c', (menufunc*)copy),
    SM("Link",                'l', makelink),
#ifdef S_IFLNK
    SM("Symlink",             's', makeslink),
#endif
    SM("Rename/move      F6", 'r', (menufunc*)renmove),
    SM("Make directory   F7", 'm', (menufunc*)makedir),
    SM("Delete           F8", 'd', (menufunc*)delete),
    SM("",                    0,   0),
    SM("select Group     +",  'g', (menufunc*)tagall),
    SM("Unselect group   -",  'u', (menufunc*)untagall),
    SM("",                    0,   0),
    SM("Quit             F10",'q', (menufunc*)quit),
    SM(0,                     0,   0),
    // clang-format on
};

static struct submenu cmenu[] = {
    // clang-format off
    SM("run subShell",            's', shell),
    SM("Compare directories",     'c', cmpdir),
    SM("Find file            ^K", 'f', (menufunc*)findname),
    SM("hIstory              ^B", 'i', (menufunc*)histmenu),
    SM("",                        0,   0),
    SM("hOme directory       ^\\",'o', directory),
    SM("Root directory       ^^", 'r', directory),
    SM("reDraw screen        ^]", 'd', redraw),
    SM("",                        0,   0),
    SM("Menu file edit",          'm', (menufunc*)menuedit),
    SM("eXtensions file edit",    'x', (menufunc*)extedit),
    SM(0,                         0,   0),
    // clang-format on
};

static struct submenu omenu[] = {
    // clang-format off
    SM("sWitch panels      ^I", 'w', (menufunc*)switchpanels),
    SM("Swap panels        ^U", 's', (menufunc*)swappanels),
    SM("Full screen        ^F", 'f', fullscreen),
    SM("Double width       ^W", 'd', (menufunc*)setdwid),
    SM("Command line mode  ^P", 'c', (menufunc*)switchcmdreg),
    SM("show hiddeN files",     'n', switchhidden),
    SM("",                      0,   0),
    SM("Language...",           'l', (menufunc*)setlang),
    SM("Viewer...",             'v', setviewname),
    SM("Editor...",             'e', seteditname),
    SM("sHell...",              'h', setshellname),
    SM("",                      0,   0),
    SM("sAve setup",            'a', (menufunc*)writeinitfile),
    SM(0,                       0,   0),
    // clang-format on
};

struct menu menu[] = {
    // clang-format off
    MENU("Left",     'l', lmenu),
    MENU("Files",    'f', fmenu),
    MENU("Commands", 'c', cmenu),
    MENU("Options",  'o', omenu),
    MENU("Right",    'r', rmenu),
    MENU(0,          0,   0),
    // clang-format on
};

int nmenu;

static int tag(int k, int sk);

void runmenu(int mkey)
{
    register struct menu *m;
    register struct submenu *sm;
    int ret;

    nmenu = 0;
    for (m = menu; m->name; ++m) {
        if (m->key == mkey)
            nmenu = m - menu;
        for (sm = m->submenu; sm->name; ++sm)
            sm->active = sm->exec != 0;
        m->nsm = -1;
        downmenu(m);
    }
oncemore:
    for (m = menu; m->name; ++m) {
        for (sm = m->submenu; sm->name; ++sm) {
            sm->active = sm->exec != 0;
            sm->tag    = tag(m->key, sm->key);
        }
    }
    ret = getmenu();
    if (!ret)
        return;
    m  = &menu[nmenu];
    sm = &m->submenu[m->nsm];
    if (sm->exec)
        (*sm->exec)(m->key, sm->key);
    if (ret > 1)
        goto oncemore;
}

static int tag(int k, int sk)
{
    switch (k) {
    case 'l':
        switch (sk) {
        case 'b':
            return (left.view == VIEW_BRIEF);
        case 'w':
            return (left.view == VIEW_WIDE);
        case 'l':
            return (left.view == VIEW_LONG || (!widewin && left.view == VIEW_FULL));
        case 'f':
            return (widewin && left.view == VIEW_FULL);
        case 'i':
            return (widewin && left.view == VIEW_INFO);
        case 's':
            return (right.status);
        case 'p':
            return (left.pattern[0]);
        case 'n':
            return (left.sort == SORTNAME);
        case 'x':
            return (left.sort == SORTEXT);
        case 't':
            return (left.sort == SORTTIME);
        case 'z':
            return (left.sort == SORTSIZE);
        case 'u':
            return (left.sort == SORTSKIP);
        case 'a':
            return (left.alignext);
        case 'y':
            return (left.typesort);
        case 'r':
            return (left.revsort);
        default:
            break;
        }
        break;
    case 'r':
        switch (sk) {
        case 'b':
            return (right.view == VIEW_BRIEF);
        case 'w':
            return (right.view == VIEW_WIDE);
        case 'l':
            return (right.view == VIEW_LONG || (!widewin && right.view == VIEW_FULL));
        case 'f':
            return (widewin && right.view == VIEW_FULL);
        case 'i':
            return (widewin && right.view == VIEW_INFO);
        case 's':
            return (left.status);
        case 'p':
            return (right.pattern[0]);
        case 'n':
            return (right.sort == SORTNAME);
        case 'x':
            return (right.sort == SORTEXT);
        case 't':
            return (right.sort == SORTTIME);
        case 'z':
            return (right.sort == SORTSIZE);
        case 'u':
            return (right.sort == SORTSKIP);
        case 'a':
            return (right.alignext);
        case 'y':
            return (right.typesort);
        case 'r':
            return (right.revsort);
        default:
            break;
        }
        break;
    case 'o':
        switch (sk) {
        case 's':
            return (left.basecol != 0);
        case 'f':
            return (H == LINES - 7);
        case 'h':
            return (usecshell);
        case 'd':
            return (widewin);
        case 'c':
            return (cmdreg);
        case 'v':
            return (userview);
        case 'e':
            return (useredit);
        case 'n':
            return (showhidden);
        default:
            break;
        }
        break;
    default:
        break;
    }
    return (0);
}
