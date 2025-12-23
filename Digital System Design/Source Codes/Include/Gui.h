/*
--------------------------------------------------------------------------------------------
File Name   :-  GUI.h
Authors     :-  Raja Manikandan, R
	        Rajiv Gogri
		Siva Prasad, T.G.
File Information :-
		Contains function and class definitions for creating and managing GUI objects
		on the screen	 
--------------------------------------------------------------------------------------------
*/

# define TEXT 0
# define SIZE 12

/*
--------------------------------------------------------------------------------------------
Class name  :- Textbox
Members     :-
	xx  - Stores the X coordinate of the textbox
	yy  - Stores the Y coordinate of the textbox
	 z  - Stores the string entered in the textbox
--------------------------------------------------------------------------------------------
*/

class Textbox
{
private:
	int xx,yy;
public:
	char z[25];
	
	/*
	--------------------------------------------------------------------------------------------
	Textbox ( int i, int j );
	Constructor of the Textbox class
	Draws a text box in the given X,Y coordinates
	Arguements :-
		i - X coordinate where the Textbox must be placed
		j - Y coordinate where the Textbox must be placed
	Returns    :- NULL
	--------------------------------------------------------------------------------------------
	*/
	
	Textbox ( int i, int j )
	{
	xx = i;
	yy = j;
	z[0] = '\0';
	setcolor(0);
	hidemouseptr();
	setfillstyle(1,15);
	bar(xx-40,yy-10,xx+40,yy+10);
	rectangle(xx-40,yy-10,xx+40,yy+10);
	showmouseptr();
	}

	/*
	--------------------------------------------------------------------------------------------
	int click ();
	Click event of the Textbox
	Used to get input from the user in the Text box
	Arguements :- NULL
	Returns    :- 
			1 if a valid text was entered
			0 if no text was entered
	--------------------------------------------------------------------------------------------
	*/
	
	int click ()
	{
	char b,a[50],c[SIZE+1];
	int i=0,j,k;
	getclick();
	R[1] = TEXT;
	a[0] = '\0';
	if ( (button&1) == 1 && x > xx-40 && x < xx+40 && y > yy-10 && y < yy+10 )
		{
		if ( strlen(z) != 0 )
			{
			i = strlen(z);
			strcpy(a,z);
			}
		while (1)
			{
			fflush(stdin);
			while ( !kbhit() )
				{
				setcolor(R[1]);
				hidemouseptr();
				if ( i < SIZE ) line(xx-35+textwidth(a),yy-8,xx-35+textwidth(a),yy+8);
				else            line(xx-35+textwidth(c),yy-8,xx-35+textwidth(c),yy+8);
				showmouseptr();
				if ( R[1] == TEXT ) R[1] = 15; else R[1] = TEXT;
				delay(400);
				}
			setcolor(0);
			b = getch();
			if ( isprint(b) ) { a[i] = b; i++; a[i] = '\0'; }
			if ( b == 27    ) { R[0] = 0; break; }
			if ( b == 8 && i > 0 ) a[--i] = '\0';
			if ( b == '\r'  ) { R[0] = 1; a[i] = '\0'; break; }
			if ( i > SIZE )
				{
				for ( j = i-SIZE, k = 0 ; j < i ; j++, k++ )
				c[k] = a[j];
				c[k] = '\0';
				}
			else strcpy(c,a);
			setfillstyle(1,15);
			hidemouseptr();
			bar(xx-40,yy-10,xx+40,yy+10);
			rectangle(xx-40,yy-10,xx+40,yy+10);
			setcolor(TEXT);
			outtextxy(xx-35,yy-7,c);
			setcolor(0);
			showmouseptr();
			}
		hidemouseptr();
		setfillstyle(1,15);
		bar(xx-40,yy-10,xx+40,yy+10);
		rectangle(xx-40,yy-10,xx+40,yy+10);
		if ( b != 27 ) strcpy(z,a);
		if ( strlen(z) > SIZE )
			{
			for ( j = strlen(z)-SIZE, k = 0 ; j < strlen(z) ; j++, k++ )
			c[k] = z[j];
			c[k] = '\0';
			}
		else strcpy(c,z);
		setcolor(TEXT);
		outtextxy(xx-35,yy-7,c);
		setcolor(0);
		showmouseptr();
		if ( R[0] ) { return(1); }
		else        { return(0); }
	}
	return(0);
	}
	};

/*
--------------------------------------------------------------------------------------------
Class name  :- Button
Members     :-
	xx  - Stores the X coordinate of the Button
	yy  - Stores the Y coordinate of the Button
	zz  - Stores the string entered in the Button
	 z  - Stores the label of the Button
       tip  - Stores the tool tip of the Button
--------------------------------------------------------------------------------------------
*/

class Button
{
public:
	int  xx,yy,zz;
	char z[12],tip[20];
	
	/*
	--------------------------------------------------------------------------------------------
	Button ( int i, int j, int k, char a[12], char b[12] );
	Constructor of the class Button
	Draws a button in the given X, Y coordinates
	Arguements :-
		i - X coordinate where the Button must be placed
		j - Y coordinate where the Button must be placed
		k - Type of the Button
		a - Label of the Button
		b - Tool tip of the Button
	--------------------------------------------------------------------------------------------
	*/

	Button ( int i, int j, int k, char a[12], char b[20] )
	{
	xx = i;
	yy = j;
	zz = k;
	if ( !k ) i = strlen(a);
	else      i = 1;
	strcpy(z,a);
	strcpy(tip,b);
	hidemouseptr();
	j = (i+2)*3;
	if ( k ) j = 9;
	setfillstyle(1,7);
	bar(xx-j,yy-9,xx+j,yy+9);
	setcolor(0);
	if ( !k ) outtextxy(xx-j+7,yy-7,z);
	else      screen(z,2,xx-7,yy-7,xx+7,yy+7);
	setcolor(15);
	line(xx-j,yy-9,xx-j,yy+9);
	line(xx-j,yy-9,xx+j,yy-9);
	setcolor(8);
	line(xx+j,yy-9,xx+j,yy+9);
	line(xx-j,yy+9,xx+j,yy+9);
	showmouseptr();
	}

	/*
	--------------------------------------------------------------------------------------------
	void change ( char a[12], char b[12] );
	Function to change the label and the tool tip of a particular picture button
	Arguements :-
		a - The new label of the button
		b - the new tool tip of the button
	Returns : NULL
	--------------------------------------------------------------------------------------------
	*/

	void change ( char a[12], char b[20] )
	{
	strcpy(z,a);
	strcpy(tip,b);
	screen(z,2,xx-7,yy-7,xx+7,yy+7);
	}

	/*
	--------------------------------------------------------------------------------------------
	int click ()
	Click event of the command button
	Arguements :- void
	Returns :-		
		1 if the pointer is clicked over the button
		0 if the pointer was not clicked on the button
	--------------------------------------------------------------------------------------------
	*/

	int click ()
	{
	void *image, *tooltip;
	int i,j;
	int l,r;
	if ( !zz ) i = (strlen(z)+2)*3;
	else       i = 9;
	j = 0;
	getclick();
	if ( x > xx-i && x < xx+i && y > yy-9 && y < yy+9 )
		{
		tooltip = malloc((textwidth(tip)+4)*14);
		image   = malloc(imagesize(xx-i-1,yy-10,xx+i+1,yy+10));
		hidemouseptr();
		setcolor(0);
		setfillstyle(1,15);
		if ( xx+4+textwidth(tip) > getmaxx() ) { l = -1; r = 0; }
		else                                   { l =  0; r = 1; }
		getimage(xx+(l*(4+textwidth(tip))),yy+13,xx+(r*(4+textwidth(tip))),yy+27,tooltip);
		bar(xx+(l*(4+textwidth(tip))),yy+13,xx+(r*(4+textwidth(tip))),yy+27);
		rectangle(xx+(l*(4+textwidth(tip))),yy+13,xx+(r*(4+textwidth(tip))),yy+27);
		outtextxy(xx+2+(l*(4+textwidth(tip))),yy+13,tip);

		getimage(xx-i-1,yy-10,xx+i+1,yy+10,image);
		rectangle(xx-i-1,yy-10,xx+i+1,yy+10);
		showmouseptr();
		while ( x > xx-i && x < xx+i && y > yy-9 && y < yy+9 )
			{
			getclick();
			if ( (button&1) == 1 )
				{
				setfillstyle(1,7);
				hidemouseptr();
				bar(xx-i,yy-9,xx+i,yy+9);
				setcolor(0);
				if ( !zz ) outtextxy(xx-i+8,yy-6,z);
				else       screen(z,2,xx-6,yy-6,xx+8,yy+8);
				showmouseptr();
				j = 1;
				while ( (button&1) == 1 ) getclick();
				break;
				}
			}
		hidemouseptr();
		putimage(xx+(l*(4+textwidth(tip))),yy+13,tooltip,COPY_PUT);
		putimage(xx-i-1,yy-10,image,COPY_PUT);
		showmouseptr();
		free(tooltip);
		free(image);
	}
	return(j);
	}
};

/*
--------------------------------------------------------------------------------------------
int menu ( void );
Draws a menu with submenus and provides all related graphics to it.

Arguements :-
 	 R[0] - X coordinate
	 R[1] - Y coordinate
	 R[2] - Number of main menu items
    R[3],R[4] - Position of the submenu1, Number of items in the submenu1
    R[5],R[6] - Position of the submenu2, Number of items in the submenu2
    R[7],R[8] - Position of the submenu3, Number of items in the submenu3
   R[9],R[10] - Position of the submenu4, Number of items in the submenu4
  R[11],R[12] - Position of the submenu5, Number of items in the submenu5
	-1 should be stored in the last register in the sequence
     ch[0]... - Strings to be displayed in the main menu followed by the strings in the submenus
R[13] - R[22] - Used for temporary calculation

Returns:-
-1 if a menu item was not clicked
(mainmenuitem_position * 10) - if a main item without submenu was clicked
(mainmenuitem_position * 10) + submenuitem_position - if a submenu item was clicked	
--------------------------------------------------------------------------------------------
*/

int menu ()
{
hidemouseptr();
R[14] = 0;
screen("m_menu",1,R[0],R[1],R[0]+75,R[1]+(R[2]*14));
setfillstyle(1,7);
bar(R[0],R[1],R[0]+75,R[1]+(R[2]*14));
setcolor(0);
rectangle(R[0],R[1],R[0]+75,R[1]+(R[2]*14));
for ( R[19] = 0 ; R[19] < R[2] ; R[19]++ )
outtextxy(R[0]+5,R[1]+(R[19]*14),ch[R[19]]);
for ( R[19] = 3,R[20] = 1; R[19] <= 11 ; R[19]=R[19]+2,R[20]++ )
	{
	if ( R[20] > R[2] ) break;
	if ( R[R[19]] == -1 ) break;
	outtextxy(R[0]+70,R[1]+(R[R[19]]*14),">");
	}
showmouseptr();

while (1)
	{
	getclick();
	if ( (button&1) == 1 )
		{
		hidemouseptr();
		screen("m_menu",2,R[0],R[1],R[0]+75,R[1]+(R[2]*14));
		if ( R[14] == 1 )
			{
			screen("s_menu",2,R[0]+76,R[1]+(R[R[15]]*14),R[0]+150,R[1]+(R[R[15]]*14)+(R[R[15]+1]*14));
			R[14] = 0;
			}
		showmouseptr();
		return(-1);
		}

	if ( in_sub() )
		{
		for ( R[18] = 0 ; R[18] < R[R[15]+1] ; R[18]++ )
			{
			getclick();
			if ( x > R[0]+75 && x < R[0]+150 && y > R[1]+(R[R[15]]*14)+(R[18]*14) && y < R[1]+(R[R[15]]*14)+(R[18]*14)+14 )
				{
				hidemouseptr();
				setfillstyle(1,9);
				bar(R[0]+76,R[1]+(R[R[15]]*14)+(R[18]*14),R[0]+149,R[1]+(R[R[15]]*14)+(R[18]*14)+14);
				setcolor(15);
				outtextxy(R[0]+80,R[1]+(R[R[15]]*14)+(R[18]*14),ch[R[16]+R[18]]);
				showmouseptr();
				setcolor(0);
				if ( stay(R[0]+76,R[1]+(R[R[15]]*14)+(R[18]*14),R[0]+149,R[1]+(R[R[15]]*14)+(R[18]*14)+14) == 1 )
					{
					hidemouseptr();
					screen("m_menu",2,R[0],R[1],R[0]+75,R[1]+(R[2]*14));
					screen("s_menu",2,R[0]+76,R[1]+(R[R[15]]*14),R[0]+150,R[1]+(R[R[15]]*14)+(R[R[15]+1]*14));
					showmouseptr();
					return(((R[13]+1)*10)+(R[18]+1));
					}
				else
					{
					hidemouseptr();
					setfillstyle(1,7);
					bar(R[0]+76,R[1]+(R[R[15]]*14)+(R[18]*14),R[0]+149,R[1]+(R[R[15]]*14)+(R[18]*14)+14);
					setcolor(0);
					rectangle(R[0]+76,R[1]+(R[R[15]]*14),R[0]+150,R[1]+(R[R[15]]*14)+((R[R[15]+1])*14));
					outtextxy(R[0]+80,R[1]+(R[R[15]]*14)+(R[18]*14),ch[R[16]+R[18]]);
					showmouseptr();
					}
				}
			}
		}

	if ( in_main() )
		{
		for ( R[19] = 0 ; R[19] < R[2] ; R[19]++ )
			{
			getclick();
			if ( x > R[0] && x < R[0]+75 && y > R[1]+(R[19]*14) && y < R[1]+(R[19]*14)+14 )
				{
				hidemouseptr();
				setfillstyle(1,9);
				bar(R[0]+1,R[1]+(R[19]*14),R[0]+74,R[1]+(R[19]*14)+14);
				setcolor(15);
				outtextxy(R[0]+5,R[1]+(R[19]*14),ch[R[19]]);
				for ( R[20] = 3 ; R[20] <= 11 ; R[20] = R[20]+2 )
					{
					if ( R[R[20]] == -1 ) break;
					if ( R[R[20]] == R[19] )
						{
						outtextxy(R[0]+70,R[1]+(R[19]*14),">");
						break;
						}
					}
				setcolor(0);
				showmouseptr();
				if ( stay(R[0]+1,R[1]+(R[19]*14),R[0]+74,R[1]+(R[19]*14)+14) == 1 )
					{
					R[13] = R[19];
					hidemouseptr();
					if ( R[14] == 1 ) screen("s_menu",2,R[0]+76,R[1]+(R[R[15]]*14),R[0]+150,R[1]+(R[R[15]]*14)+(R[R[15]+1]*14));
					showmouseptr();
					if ( !submenu() )
						{
						hidemouseptr();
						screen("m_menu",2,R[0],R[1],R[0]+75,R[1]+(R[2]*14));
						showmouseptr();
						return((R[19]+1)*10);
						}
					else
						{
						hidemouseptr();
						screen("s_menu",1,R[0]+76,R[1]+(R[19]*14),R[0]+150,R[1]+(R[19]*14)+(R[R[15]+1]*14));
						setfillstyle(1,7);
						bar(R[0]+76,R[1]+(R[19]*14),R[0]+150,R[1]+(R[19]*14)+((R[R[15]+1])*14));
						setcolor(0);
						rectangle(R[0]+76,R[1]+(R[19]*14),R[0]+150,R[1]+(R[19]*14)+((R[R[15]+1])*14));
						for ( R[20] = 0 ; R[20] < R[R[15]+1] ; R[20]++ )
						outtextxy(R[0]+80,R[1]+(R[19]*14)+(R[20]*14),ch[R[16]+R[20]]);
						showmouseptr();
						}
					}
				else
					{
					hidemouseptr();
					setfillstyle(1,7);
					bar(R[0]+1,R[1]+(R[19]*14),R[0]+74,R[1]+(R[19]*14)+14);
					setcolor(0);
					rectangle(R[0],R[1],R[0]+75,R[1]+(R[2]*14));
					outtextxy(R[0]+5,R[1]+(R[19]*14),ch[R[19]]);
					for ( R[20] = 3 ; R[20] <= 11 ; R[20] = R[20] + 2 )
						{
						if ( R[R[20]] == -1 ) break;
						if ( R[R[20]] == R[19] )
							{
							outtextxy(R[0]+70,R[1]+(R[19]*14),">");
							break;
							}
						}
					showmouseptr();
					}
				}
			}
		}
	}
}

/*
--------------------------------------------------------------------------------------------
int submenu ( void );
Used to check whether the main menu item clicked has a submenu or not
Arguements :- void
Returns:-
	1 if a submenu is present for the given main menu item
	0 if the main menu item does not have sub menu
--------------------------------------------------------------------------------------------
*/

int submenu ()
{
R[16] = R[2];
for ( R[20] = 3 ; R[20] <= 11 ; R[20] = R[20] + 2 )
	{
	if ( R[R[20]] == -1 )
		{
		R[14] = 0;
		return(0);
		}
	if ( R[R[20]] == R[19] )
		{
		R[14] = 1;
		R[15] = R[20];
		return(1);
		}
	R[14] = 0;
	R[16] = R[16] + R[R[20]+1];
}
return(0);
}

/*
--------------------------------------------------------------------------------------------
int in_main ( void );
Used to check whether the mouse pointer is clicked over a main menu item
Arguements :- void 	 
Returns:-
	1 if a main menu item was clicked
	0 if a main menu item was not clicked
--------------------------------------------------------------------------------------------
*/

int in_main ()
{
getclick();
if ( x > R[0]-1 && x < R[0]+75 && y > R[1]-1 && y < R[1]+(R[2]*14)+1 )
return(1);
else return(0);
}

/*
--------------------------------------------------------------------------------------------
int in_sub ( void );
Used to check whether the mouse pointer is clicked over a sub menu item
Arguements :- void 	 
Returns:-
	1 if a sub menu item was clicked
	0 if a sub menu item was not clicked
--------------------------------------------------------------------------------------------
*/

int in_sub ()
{
getclick();
if ( R[14] && x > R[0]+75 && x < R[0]+150 && y > R[1]+(R[13]*14) && y < R[1]+(R[13]*14)+(R[R[15]+1]*14)+1 )
return(1);
else return(0);
}

/*
--------------------------------------------------------------------------------------------
void graphics ( void );
Initializes the graphics mode, changes the mouse cursor and sets the default font style
Arguements :- void 	 
Returns:- void
--------------------------------------------------------------------------------------------
*/

void graphics ()
{
int gdriver = DETECT, gmode;
initgraph(&gdriver,&gmode,"");
settextstyle(2,HORIZ_DIR,4);
setfillstyle(1,15);
floodfill(100,100,15);
initmouse();
changecursor(cursor[0],0);
showmouseptr();
}

/*
--------------------------------------------------------------------------------------------
void screen ( char b[12], int t, int x1, int y1, int x2, int y2 )
Used to capture an image on the screen to the file or to display an image in the file to the screen
Arguements :-
	b - Name of the file where the image must be stored / retrieved
	t - indicates whether a image must be stored (1) or an image must be retrieved (2)
       x1 - Left coordinate of the image
       y1 - Top coordinate of the image
       x2 - Right coordinate of the image
       y2 - Bottom coordinate of the image
Returns :- void
--------------------------------------------------------------------------------------------
*/

void screen ( char b[12], int t, int x1, int y1, int x2, int y2 )
{
int i,j,k;
char a[12];
FILE *fp;
strcpy(a,b);
strcat(a,".dat");
hidemouseptr();
if ( t == 1 ) 
	{
	fp = fopen(a,"w");
	if ( fp == NULL ) 
		{ 
		printf("Cannot write file"); 
		getch(); 
		return; 
		}
	for ( i = x1 ; i <= x2 ; i++ ) 
		{
		for ( j = y1 ; j <= y2 ; j++ ) 
			{
			k = getpixel(i,j);
			fprintf(fp,"%d\n",k);
			} 
		}
	}
if ( t == 2 ) 
	{
	fp = fopen(a,"r");
	if ( fp == NULL ) 
		{ 
		printf("Cannot read file"); 
		getch(); 
		return; 
		}
	for ( i = x1 ; i <= x2 ; i++ ) 
		{
		for ( j = y1 ; j <= y2 ; j++ ) 
			{
			fscanf(fp,"%d\n",&k);
			putpixel(i,j,k);
			} 
		}
	}
showmouseptr();
fclose(fp);
}

/*
--------------------------------------------------------------------------------------------
int stay ( int x1, int y1, int x2, int y2 )
Used to check whether the mouse pointer is clicked within a particular area on the screen
Arguements :-
       x1 - Left coordinate of the image
       y1 - Top coordinate of the image
       x2 - Right coordinate of the image
       y2 - Bottom coordinate of the image
Returns :- 
	1 if the mouse pointer was clicked within the area
	0 if the mouse pointer moves out of the area
--------------------------------------------------------------------------------------------
*/

int stay ( int x1, int y1, int x2, int y2 )
{
void *image;
hidemouseptr();
image = malloc(imagesize(x1,y1,x2,y2));
if ( image == NULL )
	{
	printf("\aNot Enough Memory Space !!!");
	getch();
	exit(0);
	}
getimage(x1,y1,x2,y2,image);
setcolor(0);
rectangle(x1,y1,x2,y2);
showmouseptr();
while (1)
	{
	getmousepos(&button,&x,&y);
	if ( x < x1 || x > x2 || y < y1 || y > y2 )
		{
		hidemouseptr();
		putimage(x1,y1,image,COPY_PUT);
		showmouseptr();
		free(image);
		return(0);
		}
	if ((button&1) == 1 )
		{
		while((button&1) == 1 )
		getmousepos(&button,&x,&y);
		hidemouseptr();
		putimage(x1,y1,image,COPY_PUT);
		showmouseptr();
		free(image);
		return(1);
		}
	}
}

/*
--------------------------------------------------------------------------------------------
void workspace ( int x1, int y1, int x2, int y2, char a[50] )
Used to draw a window of particular size on the screen and display a text on it's title bar
Arguements :-
       x1 - Left coordinate of the image
       y1 - Top coordinate of the image
       x2 - Right coordinate of the image
       y2 - Bottom coordinate of the image
	a - Text to be displayed onthe title bar
Returns :-  void
--------------------------------------------------------------------------------------------
*/

void workspace ( int x1, int y1, int x2, int y2, char a[50] )
{
hidemouseptr();
setfillstyle(1,9);
bar(x1,y1,x2-1,y1+23);
setfillstyle(1,7);
bar(x1,y1+24,x2,y2);
settextstyle(5,HORIZ_DIR,4);
setusercharsize(1,2,1,2);
setcolor(0);
line(x1,y1+24,x2,y1+24);
rectangle(x1,y1,x2,y2);
outtextxy(x1+4,y1-1,a);
setcolor(8);
line(x2-1,y1+1,x2-1,y2-1);
line(x2-1,y2-1,x1+1,y2-1);
setcolor(15);
outtextxy(x1+5,y1,a);
settextstyle(2,HORIZ_DIR,4);
setcolor(0);
showmouseptr();
}

/*
--------------------------------------------------------------------------------------------
void show ( char a[] )
Used to display text on the status bar on the screen
Arguements :-
       	a - Text to be displayed on the status bar
Returns :-  void
--------------------------------------------------------------------------------------------
*/

void show ( char a[] )
{
setfillstyle(1,7);
hidemouseptr();
bar(0,getmaxy()-15,getmaxx()-151,getmaxy());
setcolor(0);
outtextxy(5,getmaxy()-15,a);
rectangle(0,getmaxy()-15,getmaxx(),getmaxy());
showmouseptr();
}

/*
--------------------------------------------------------------------------------------------
void winlinw ( int xx1, int yy1, int xx2, int yy2 )
Used to draw a line with 3D effects
Arguements :-
       xx1 - Left coordinate of the line
       yy1 - Top coordinate of the line
       xx2 - Right coordinate of the line
       yy2 - Bottom coordinate of the line
Returns :-  void
--------------------------------------------------------------------------------------------
*/

void winline(int xx1,int yy1,int xx2,int yy2)
{
setcolor(8);
line(xx1,yy1,xx2,yy2);
setcolor(15);
line(xx1+1,yy1+1,xx2+1,yy2+1);
}

/*
--------------------------------------------------------------------------------------------
void msgbox ( char msg[] )
Used to display a message box with text displayed in it.
Arguements :-
       msg - Text to be displayed in the message box
Returns :-  void
--------------------------------------------------------------------------------------------
*/

void msgbox ( char msg[] )
{
hidemouseptr();
int i = textwidth(msg)/2;
screen("msgbox",1,getmaxx()/2-i-40,getmaxy()/2-50,getmaxx()/2+i+40,getmaxy()/2+50);
workspace(getmaxx()/2-i-40,getmaxy()/2-50,getmaxx()/2+i+40,getmaxy()/2+50,"Message Box");
Button
	close(getmaxx()/2+i+28,getmaxy()/2-38,1,"CLOSE","Close"),
	ok   (getmaxx()/2,getmaxy()/2+38,0,"  OK  ","Ok");
setcolor(0);
outtextxy(getmaxx()/2-i,getmaxy()/2,msg);
showmouseptr();
while (1)
	{
	getclick();
	if ( ok.click() )    break;
	if ( close.click() ) break;
	}
screen("msgbox",2,getmaxx()/2-i-40,getmaxy()/2-50,getmaxx()/2+i+40,getmaxy()/2+50);
}