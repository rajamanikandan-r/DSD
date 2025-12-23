# include <graphics.h>
# include <dos.h>
# include <stdio.h>
# include <conio.h>
# include <process.h>
# include <alloc.h>
# include <string.h>
# include <stdarg.h>
# include <mouse.h>
# include <stdlib.h>
# include <ctype.h>
# include <iostream.h>

// Function Defn.

// GUI.h
void graphics  ();
void workspace ( int, int, int, int, char [] );
void winline   ( int, int, int, int );
void screen    ( char [], int, int, int, int, int );
void show      ( char [] );
int  stay      ( int, int, int, int );
int  menu      ();
int  in_main   ();
int  in_sub    ();
int  submenu   ();

// DC2_1.h
void decode ( int );
void create ( int );