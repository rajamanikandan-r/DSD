union REGS i_,o_;
struct SREGS S_;

int cursor[][32] =
{
// Arrow
0x000f,0x001f,0x003f,0x007f,0x007f,0x003f,0x001f,0x000f,0x0007,0x1803,0x3c01,0x7e00,0xff00,0xff81,0xffc3,0xffe7,
0x0000,0x7fc0,0x7f80,0x7f00,0x7f00,0x7f80,0x7fc0,0x7fe0,0x67f0,0x43f8,0x01fc,0x00fe,0x007e,0x003c,0x0018,0x0000,
// Pencil
0x7fff,0x83ff,0x81ff,0x80ff,0x807f,0x803f,0xc01f,0xe00f,0xf007,0xf803,0xfc01,0xfe00,0xff00,0xff81,0xffc3,0xffe7,
0x0000,0x0000,0x3000,0x2c00,0x1600,0x1b00,0x0d80,0x06c0,0x0360,0x01b0,0x00d8,0x006c,0x0034,0x0018,0x0000,0x0000,
// Component
0xffff,0xf00f,0xc003,0xf00f,0xc003,0xf00f,0xc003,0xf00f,0xf00f,0xc003,0xf00f,0xc003,0xf00f,0xc003,0xf00f,0xffff,
0x0000,0x0000,0x07e0,0x07e0,0x07e0,0x07e0,0x07e0,0x07e0,0x07e0,0x07e0,0x07e0,0x07e0,0x07e0,0x07e0,0x0000,0x0000
};

int button = 0 , x = 0 , y = 0 ;
void showmouseptr     ( void );
void initmouse        ( void );
void restrictmouseptr ( int, int, int, int );
void setmousepos      ( int, int );
void mousepos         ( int, int );
void changecursor     ( int *, int );
int  getmousepos      ( int *, int *, int * );
int  hidemouseptr     ( void );
int  getclick         ( void );


/* showing the mouse pointer in the screen */
void showmouseptr(void)
{
i_.x.ax=1;
int86(0x33,&i_,&o_);
}

/* Initialising the mouse pointer */
void initmouse(void)
{
int a;
i_.x.ax=0;
int86(0x33,&i_,&o_);
a=o_.x.ax;
if(a==0)
	{
	printf("\nmouse driver not loaded");
	exit(1);
	}
showmouseptr();
}

/* Getting the current position and button status */
int getmousepos(int *button,int *x,int *y)
{
i_.x.ax=3;
int86(0x33,&i_,&o_);
*button=o_.x.bx;
*x=o_.x.cx;
*y=o_.x.dx;
return 1;
}

/* hiding the mouse pointer from the screen */
int hidemouseptr(void)
{
i_.x.ax=2;
int86(0x33,&i_,&o_);
return 0;
}

/* Getting a mouse click similar to getch() */
int getclick(void)
{
getmousepos(&button,&x,&y);
if ( (button&1) == 1 ) return(1);
if ( (button&2) == 2 ) return(2);
return(0);
}

/* restricting the mouse ptr to certain limits */
void restrictmouseptr(int x1,int y1,int x2,int y2)
{
i_.x.ax=7;
i_.x.cx=x1;
i_.x.dx=x2;
int86(0x33,&i_,&o_);
i_.x.ax=8;
i_.x.cx=y1;
i_.x.dx=y2;
int86(0x33,&i_,&o_);
}

void setmousepos(int xx,int yy)
{
i_.x.ax=4;
i_.x.cx=xx;
i_.x.dx=yy;
int86(0x33,&i_,&o_);
}

void mousepos(int xx,int yy)
{
i_.x.ax=4;
i_.x.cx=xx;
i_.x.dx=yy;
int86(0x33,&i_,&o_);
}

void changecursor ( int *shape , int i)
{
i_.x.ax = 9;
i_.x.bx = i;
i_.x.cx = i;
i_.x.dx = (unsigned)shape;
segread(&S_);
S_.es = S_.ds;
int86x(0x33,&i_,&i_,&S_);
}
