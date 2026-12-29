#include "scr.h"

typedef void(menufunc)(int k, int sk);

struct submenu {
    const char *name; /* name of submenu */
    menufunc *exec;   /* function to execute */
    int key;          /* return key */
    int active;       /* is it active for now */
    int tag;          /* tag of submenu */
    int row;          /* row of submenu */
};

struct menu {
    const char *name;        /* name of menu */
    struct submenu *submenu; /* array of submenus */
    BOX *box;                /* box under menu */
    int key;                 /* return key */
    int col;                 /* base column of submenu window */
    int len;                 /* length of head name */
    int hgh;                 /* height of submenu window */
    int wid;                 /* width of submenu window */
    int nsm;                 /* current submenu */
};

extern struct menu menu[]; /* main menu array */

extern int nmenu; /* current menu */
