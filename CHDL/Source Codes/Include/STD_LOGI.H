# include <all.>
# include <std_gates.h>
# include <std_latches.h>

// Global Variables Used
int
	button     =  0,
	x          =  0,
	y          =  0,
	b_colour   =  4,
	f_colour   =  5,
	d_colour   =  2,
	bck_colour =  9;


union REGS i,o;

void showmouseptr (void);
void initmouse(void);
void getmousepos(int *,int *,int *);
void hidemouseptr(void);
void restrictmouseptr(int ,int ,int ,int );

class picture
{
public:
    char name[12];
    int prev[20];
    int rows, columns;
    int x,y;
    int xlength, ydiff;
    picture ( char a[12], int r, int c )
    {
    if ( r < 1 || r > 20 ) { printf("\nInvalid number of arguements in PICTURE. ( 0 < rows < 20 )");
    printf("\nStopping Simulation. Press any key to exit...");
    getch();
    exit(0);
    }
    rows    = r;
    columns = c;
    xlength = 10;
    ydiff   = 10;
    strcpy(name,a);
    }
    void init ( int, int, int, int );
    void draw ( int, ... );
};

void initsim()
{
int gmode=2,gdriver=VGA,errorcode;
initgraph(&gdriver,&gmode,"");
errorcode=graphresult();
if (errorcode != grOk)
{
   printf("Graphics error: %s\n", grapherrormsg(errorcode));
   printf("Press any key to halt:");
   getch();
   exit(1);
}
setbkcolor(bck_colour);
settextstyle(installuserfont("hh-b.chr"),0,0);
initmouse();
showmouseptr();
}

// Initialising the Picture
void picture::init ( int a, int b, int c, int d )
{
x       = a;
y       = b;
xlength = c;
ydiff   = d;
hidemouseptr();
setcolor(b_colour);
rectangle(x-xlength,y-(ydiff/2)-30,x+((columns+1)*xlength),y+((rows-1)*ydiff)+10);
setfillstyle(SOLID_FILL,f_colour);
floodfill(x,y,b_colour);
outtextxy(x-xlength+3,y-(ydiff/2)-22,name);
rectangle(x-xlength,y-(ydiff/2)-10,x+((columns+1)*xlength),y+((rows-1)*ydiff)+10);
showmouseptr();
}

// Drawing Waveform
void picture::draw ( int tot, ... )
{
port a;
va_list ptr;
va_start (ptr, tot);
if ( tot > rows )
{
printf("\nNumber of ports to draw exceeds the number of rows of the picture.");
printf("\nStopping Simulation !!!\nPress any key to exit");
getch();
exit(0);
}
hidemouseptr();
setcolor(d_colour);
for ( int i = 0; i < tot; i++ )
{
a = va_arg(ptr,port);
line(x,y+(i*ydiff)-(prev[i]*ydiff/2),x,y+(i*ydiff)-(a.x*ydiff/2));
line(x,y+(i*ydiff)-(a.x*ydiff/2),x+xlength,y+(i*ydiff)-(a.x*ydiff/2));
prev[i] = a.x;
}
x = x + xlength;
showmouseptr();
}

// Creating Table
int tabulate ( int tot, ... )
{
port a;
va_list ptr;
va_start (ptr, tot);
if ( tot < 1 || tot > 6 ) {
printf("\nInvalid number of arguements in creating table. ( 0 < no. of elements < 6 ). \nSkipping the statement.\n");
printf("\nPress any key to continue...\n");
getch();
clrscr();
return(0);
}
for ( int i = 0; i < tot; i++ )
{
a = va_arg(ptr,port);
printf("%-12d",a.x);
}
printf("\n");
return(1);
}

int title ( int tot, ... )
{
//port a;
va_list ptr;
va_start (ptr,tot);
if ( tot < 1 || tot > 6 ) {
printf("\nInvalid number of arguements in creating table. ( 0 < no. of elements < 6 ). \nSkipping the statement.\n");
printf("\nPress any key to continue...\n");
getch();
clrscr();
return(0);
}
printf("\n-----------------------------------------------------------------------------\n");
for ( int i = 0; i < tot; i++ )
{
port a = va_arg(ptr,port);
printf("%-12s",a.name);
}
printf("\n-----------------------------------------------------------------------------\n");
return(1);
}

void initmouse( void )
{
i.x.ax = 0;
int86(0x33,&i,&o);
}
void showmouseptr( void )
{
i.x.ax = 1;
int86(0x33,&i,&o);
}
void getmousepos(int *button,int *x, int *y)
{
i.x.ax = 3;
int86(0x33,&i,&o);
*button = o.x.bx;
*x = o.x.cx;
*y = o.x.dx;
}
void restrictmouseptr(int x1, int y1 , int x2, int y2)
{
i.x.ax = 7;
i.x.cx = x1;
i.x.dx = x2;
int86(0x33,&i,&o);
i.x.ax = 8;
i.x.cx = y1;
i.x.dx = y2;
int86(0x33,&i,&o);
}
void hidemouseptr( void )
{
i.x.ax = 2 ;
int86 ( 0x33, &i, &o ) ;
}