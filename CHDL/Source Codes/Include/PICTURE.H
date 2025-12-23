class picture
{
public:
    char name[12];
    int prev[32], rows, columns;
    int xx, yy, xlength, ydiff;
    int n;
    picture *next;

    picture     ( char [] );
    picture     ( char [], int, int );
    void init   ( int, int, int, int );
    void update ( int, ... );
    int draw    ();
} *pic_base, *pic_curr;
int pic_number = 0;

picture::picture ( char a[12] )
{
FILE *fp;
strcpy(name,a);
fp = fopen(name,"r");
if ( fp == NULL ) { printf("File not found."); getch(); exit(0); }
if ( pic_number == 0 )
pic_base       = this; else
pic_curr->next = this;
pic_curr       = this;
next           = NULL;
pic_number++;
fscanf(fp,"%d%d",&rows,&columns);
n = 0;
xlength = 0;
ydiff   = 0;
fclose(fp);
}

picture::picture ( char a[12], int r, int c )
{
if ( pic_number == 0 )
pic_base       = this; else
pic_curr->next = this;
pic_curr       = this;
next           = NULL;
pic_number++;
n       = 0;
rows    = r;
columns = c;
xlength = 0;
ydiff   = 0;
strcpy(name,a);
FILE *fp;
// Error correcting Routine
strcat(a,".txt");
fp = fopen(a,"w");
if ( fp == NULL ) perror("Error");
fprintf(fp,"%d %d ",rows,columns);
fclose(fp);
}

// Initialising the Picture
void picture::init ( int a, int b, int c, int d )
{
xx      = a;
yy      = b;
xlength = c;
ydiff   = d;
}

void picture::update ( int tot, ... )
{
int i;
FILE *fp;
char a[12];
strcpy(a,name);
strcat(a,".txt");
fp = fopen(a,"a");
if ( fp == NULL ) perror("Error");
va_list ptr;
va_start (ptr, tot);
for ( i = 0; i < tot; i++ )
{
int j = va_arg(ptr,int);
if ( j == 0 ) j = -1;
fprintf(fp,"%d ",j);
}
fclose(fp);
}

int picture::draw()
{
int a,i,j;
int x1,y1,y2;
screen(name,1,xx-xlength,yy-(ydiff/2)-30,xx+((columns+1)*xlength),yy+((rows-1)*ydiff)+30);
again:
FILE *fp;
char b[12];
strcpy(b,name);
strcat(b,".txt");
fp = fopen(b,"r");
if ( fp == NULL ) perror("Error");
setcolor(0);
fscanf(fp,"%d%d",&rows,&columns);
for ( j = 0; j < n    ; j++ ) {
for ( i = 0; i < rows ; i++ ) {
fscanf(fp,"%d",&a);
} }
workspace(xx-xlength,yy-(ydiff/2)-30,xx+((columns+1)*xlength),yy+((rows-1)*ydiff)+30,name);
hidemouseptr();
setfillstyle(1,0);
bar(xx-(xlength)+2,yy-(ydiff/2)-4,xx+((columns+1)*xlength)-2,yy+((rows-1)*ydiff)+28);
Button
	C(xx+((columns+1)*xlength)-11,yy-(ydiff/2)-18,1,"CLOSE","Close"),
	L(xx+((columns+1)*xlength/2)+10,yy+((rows-1)*ydiff)+16,1,"R_SCROLL","Next"),
	R(xx+((columns+1)*xlength/2)-10,yy+((rows-1)*ydiff)+16,1,"L_SCROLL","Previous");
x1 = xx;
for ( j = 0; j < columns; j++ ) {
for ( i = 0; i < rows   ; i++ ) {
if ( fscanf(fp,"%d",&a) == EOF ) continue;
switch (prev[i])
{
case 1:
setcolor(10);
y1 = ydiff/2;
break;
case -1:
setcolor(10);
y1 = 0;
break;
case 6:
setcolor(9);
y1 = ydiff/4;
break;
default:
setcolor(12);
y1 = ydiff/4;
}
switch (a)
{
case 1:
y2 = ydiff/2;
break;
case -1:
y2 = 0;
break;
case 6:
y2 = ydiff/4;
break;
default:
y2 = ydiff/4;
}
line(x1,yy+(i*ydiff)-y1,x1,yy+(i*ydiff)-y2);
if ( a == 1 || a == -1 ) setcolor(10); else
if ( a == 6 )            setcolor(9);  else
			 setcolor(12);
line(x1,yy+(i*ydiff)-y2,x1+xlength,yy+(i*ydiff)-y2);
prev[i] = a;
}
x1 = x1 + xlength;
}
showmouseptr();
fclose(fp);
while(1)
{
getclick();
if ( C.click() )
{
screen(name,2,xx-xlength,yy-(ydiff/2)-30,xx+((columns+1)*xlength),yy+((rows-1)*ydiff)+30);
return(1);
}
if ( L.click() )
{
n = n + 5;
goto again;
}
if ( R.click() == 1 && n > 4 )
{
n = n - 5;
goto again;
}
}
}