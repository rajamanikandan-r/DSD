/*
--------------------------------------------------------------------------------------------
File Name   :-  Dc2_1.cpp
Authors     :-  Raja Manikandan, R
	        Rajiv Gogri
		Siva Prasad, T.G.
File Information :-
		Contains class definition for managing the components on the screen
--------------------------------------------------------------------------------------------
*/

# define Shift 3
void bcdto7seg ( int, int, int, int );

int invalid_color ( int i, int j )
{
return( ( getpixel(i,j) == 9 || getpixel(i,j) == 0 ) );
}

/*
--------------------------------------------------------------------------------------------
Class name  :- comp
Members     :-
	xx - Stores the X coordinate of the component
	yy - Stores the Y coordinate of the component
      type - Stores the type of the component
       opt - Stores the output state of the components
       ipt - Points to the output locations ( memory ) where the inputs are connected
      next - Points to the next link in the list
  baseaddr - Stores the base address of the linked list
  curraddr - Stores the address of the last created component
--------------------------------------------------------------------------------------------
*/

class comp
{
public:
int  type,xx,yy,*opt,**ipt;
comp *next;

/*
--------------------------------------------------------------------------------------------
comp ();
Constructor of the class "comp"
Used to initialise a component to default values and point all pointers to NULL
Arguement :- NULL
Returns   :- NULL
--------------------------------------------------------------------------------------------
*/

comp ()
{
ipt  = NULL;
opt  = NULL;
next = NULL;
}

/*
--------------------------------------------------------------------------------------------
~comp ();
Destructor of the class "comp"
Used to free memory assosciated with the component and also remove the lines connected with it
Arguement :- NULL
Returns   :- NULL
--------------------------------------------------------------------------------------------
*/

~comp ()
{
int i;

for ( cp = baseaddr ; cp != NULL ; cp = cp->next )
	{
	if ( baseaddr == this )
		{
		if ( baseaddr->next == NULL ) curraddr = NULL;
		baseaddr = baseaddr->next;
		number--;
		break;
		}
	if ( cp->next == this )
		{
		if ( next == NULL ) curraddr = cp;
		cp->next = this->next;
		number--;
		break;
		}
	}

if ( type == 3 && ipt+0 != NULL ) destroy_line(this,0);

if  ( type > 10 && type < 80 )
	{
	for ( i = 0 ; i < type%10 ; i++ )
	if  ( ipt+i != NULL ) destroy_line(this,i);
	}
if  ( type > 80 && type < 100 )
	{
	if  ( type%10 > 5 ) R[20] = 4; else R[20] = 5;
	for ( i = 0 ; i < R[20] ; i++ )
	if  ( ipt+i != NULL ) destroy_line(this,i);
	}

if ( type > 100 && type < 1000 )
	{
	for ( i = 0 ; i < (type/10)%10 ; i++ )
	if  ( ipt+i != NULL ) destroy_line(this,i);
	}

for ( t_line = line_base ; t_line != NULL ; t_line = t_line->next )
if ( t_line->op_addr == this )
	{
	*((t_line->ip_addr)->ipt+(t_line->i_no)) = NULL;
	destroy_line(t_line->ip_addr,t_line->i_no);
	}
free(ipt);
free(opt);
}

void draw       ();
void input      ();
void change     ();
void move       ();
int  output     ();
void properties ( int );
void changeto   ( int );
void logic_edge_sr ( int, int, int, int, int );
void logic_edge_jk ( int, int, int, int, int );
void logic_edge_d  ( int, int, int, int );
void logic_edge_t  ( int, int, int, int );
int  mouseptr_follower ( int, int );

};

comp *baseaddr, *curraddr, *cp, *op;
int number = 0;

void redraw       ();
void create_line  ();
void destroy_line ( comp *, int );

/*
--------------------------------------------------------------------------------------------
changeto ( int j );
Used to change a component from one type to another type
Deallocates memory of the old component and allocates required memory for the new component
Arguement :- 
	j - The type number of the new component to which the old component is to be converted
Returns   :- NULL
--------------------------------------------------------------------------------------------
*/

void comp::changeto( int j )
{
int **buffer,i,m;
if ( type    < 80 ) 
	i = type%10; 
else
	if ( type%10 >  5 ) 
		i = 4;       
	else
		i = 5;
buffer = ( int ** ) malloc ( i*2 );
for ( m = 0; m < i; m++ ) *(buffer+m) = *(ipt+m);
free(ipt);
type = j;
if ( type    < 80 ) 
	j = type%10; 
else
	if ( type%10 >  5 ) 
		j = 4;       
	else
		j = 5;
ipt = ( int ** ) malloc ( j*2 );
if ( i > j )
	{
	for ( m = j; m < i; m++ )
	if  ( *(buffer+m) != NULL ) destroy_line(this,m);
	i = j;
	}
for ( m = 0; m < i; m++ )
*(ipt+m) = *(buffer+m);
free(buffer);
}

/*
--------------------------------------------------------------------------------------------
properties ( int k );
Displays the properties dialog box of the components.
Used to manage the properties of the components
Arguement :-
	k - Used to distinguish between run time and design time properties dialog box
Returns   :- NULL
--------------------------------------------------------------------------------------------
*/

void comp::properties ( int k )
{
int i = 0,j;
if ( type < 70                && x > xx- 8 && x < xx+18 && y > yy- 8 && y < yy+ 8 ) i = 1;
if ( type > 70  && type < 80  && x > xx- 5 && x < xx+ 2 && y > yy- 7 && y < yy+ 7 ) i = 1;
if ( type > 80  && type < 100 && x > xx-10 && x < xx+10 && y > yy-20 && y < yy+20 ) i = 1;
if ( type > 100 && type < 1000 )
	{
	if ( (type/10)%10 > type%10 ) 
		j = (type/10)%10; 
	else 
		j = type%10;
	j = (4*j);
	if ( x > xx-10 && x < xx+10 && y > yy-j && y < yy+j ) i = 1;
	}

if (i)
	{
	getclick();
	if ( (button&2) == 2 )
		{
		if ( x > getmaxx()-75 ) R[0] = x-75; else R[0] = x;
		if ( y > getmaxy()-28 ) R[1] = y-28; else R[1] = y;

		if ( type > 100 && type < 1000 )
			{
			if ( type > 700 )
				{
				R[2] = 1;
				R[3] = -1;
				strcpy(ch[0],"Delete");
				j = menu();
				if ( j == 10 ) 
					{ 
					delete this; 
					redraw(); 
					return; 
					}
				}
			R[2] = 2;
			R[3] = -1;
			strcpy(ch[0],"Details");
			strcpy(ch[1],"Delete");
			j = menu();
			if ( j == 20 ) 
				{ 
				delete this; 
				redraw(); 
				return; 
				}
		if ( j == 10 )
			{
			char title[20], file[20];
			if ( type == 131 ) { strcpy(title,"2 to 1 Multiplexer");       strcpy(file,"MUX131"); }
			if ( type == 161 ) { strcpy(title,"4 to 1 Multiplexer");       strcpy(file,"MUX161"); }
			if ( type == 101 ) { strcpy(title,"8 to 1 Multiplexer");       strcpy(file,"MUX101"); }
			if ( type == 242 ) { strcpy(title,"4 to 2 Encoder");           strcpy(file,"ENC242"); }
			if ( type == 283 ) { strcpy(title,"8 to 3 Encoder");           strcpy(file,"ENC283"); }
			if ( type == 243 ) { strcpy(title,"Priority Encoder");         strcpy(file,"ENC243"); }
			if ( type == 344 ) { strcpy(title,"Gray to Binary");           strcpy(file,"CODE344"); }
			if ( type == 347 ) { strcpy(title,"BCD to 7 Segment");         strcpy(file,"CODE347"); }
			if ( type == 424 ) { strcpy(title,"2 to 4 Decoder");           strcpy(file,"DEC424"); }
			if ( type == 438 ) { strcpy(title,"3 to 8 Decoder");           strcpy(file,"DEC438"); }
			if ( type == 444 ) { strcpy(title,"Binary to Gray");           strcpy(file,"DEC444"); }
			if ( type == 522 ) { strcpy(title,"1 to 2 Demultiplexer");     strcpy(file,"DEMUX522"); }
			if ( type == 534 ) { strcpy(title,"1 to 4 Demultiplexer");     strcpy(file,"DEMUX534"); }
			if ( type == 548 ) { strcpy(title,"1 to 8 Demultiplexer");     strcpy(file,"DEMUX548"); }
			if ( type == 622 ) { strcpy(title,"Half Adder");               strcpy(file,"ARITH622"); }
			if ( type == 632 ) { strcpy(title,"Full Adder");               strcpy(file,"ARITH632"); }
			if ( type == 695 ) { strcpy(title,"4 Bit Adder");              strcpy(file,"ARITH695"); }
			if ( type == 696 ) { strcpy(title,"4 Bit Adder / Subtractor"); strcpy(file,"ARITH696"); }
			if ( type == 688 ) { strcpy(title,"4 Bit Multiplier");         strcpy(file,"ARITH688"); }
			if ( type == 683 ) { strcpy(title,"4 Bit Comparator");         strcpy(file,"ARITH683"); }
			workspace(90,80,410,420,title);
			screen(file,2,100,110,400,410);
			Button close (398,92,1,"CLOSE","Close");
			while (1)
				{
				getclick();
				if ( close.click () ) 
					{ 
					redraw(); 
					return; 
					}
				}
			}
		}

		if ( type < 3 && k == 1 )
			{
			R[2] = 2;
			R[3] = 0;
			R[4] = 4;
			R[5] = -1;
			strcpy(ch[0],"Force to");
			strcpy(ch[1],"Clock");
			strcpy(ch[2],"Logic 1");
			strcpy(ch[3],"Logic 0");
			strcpy(ch[4],"Unknown");
			strcpy(ch[5],"Z");
			j = menu();
			if ( j > 10 && j < 20 ) type = 1;
			if ( j == 11 ) opt[0] = 1;
			if ( j == 12 ) opt[0] = 0;
			if ( j == 13 ) opt[0] = 2;
			if ( j == 14 ) opt[0] = 6;

			if ( j == 20 ) 
				{
				workspace(getmaxx()/2-100,getmaxy()/2-70,getmaxx()/2+100,getmaxy()/2+55,"Properties Dialog Box");
				Button
					close  (getmaxx()/2+88,getmaxy()/2-58,1,"CLOSE","close"),
					down1  (getmaxx()/2+66,getmaxy()/2+1,1,"DOWN","Initial Value"),
					ok     (getmaxx()/2,getmaxy()/2+40,0,"  OK  ","Ok");
				Textbox
					init   (getmaxx()/2+35,getmaxy()/2-27);
				setcolor(0);
				hidemouseptr();
				outtextxy(getmaxx()/2-90,getmaxy()/2-32,"Period");
				outtextxy(getmaxx()/2-90,getmaxy()/2- 4,"Initial Value");
				setfillstyle(1,15);
				bar(getmaxx()/2-5,getmaxy()/2-9,getmaxx()/2+57,getmaxy()/2+11);
				rectangle(getmaxx()/2-5,getmaxy()/2-9,getmaxx()/2+75,getmaxy()/2+11);
				if ( opt[0] == 0 ) outtextxy(getmaxx()/2,getmaxy()/2-7,"0");
				if ( opt[0] == 1 ) outtextxy(getmaxx()/2,getmaxy()/2-7,"1");
				if ( opt[0] == 2 ) outtextxy(getmaxx()/2,getmaxy()/2-7,"U");
				if ( opt[0] == 6 ) outtextxy(getmaxx()/2,getmaxy()/2-7,"Z");
				showmouseptr();

				while (1)
					{
					getclick();
					if ( close.click () ) { redraw(); break; }
					if ( down1.click () )
						{
						R[0] = getmaxx()/2-5;
						R[1] = getmaxy()/2+12;
						R[2] = 2;
						R[3] = -1;
						strcpy(ch[0],"  0  ");
						strcpy(ch[1],"  1  ");
						j = menu();
						setfillstyle(1,15);
						setcolor(0);
						if ( j != -1 )
							{
							hidemouseptr();
							bar(getmaxx()/2-5,getmaxy()/2-9,getmaxx()/2+57,getmaxy()/2+11);
							setcolor(0);
							rectangle(getmaxx()/2-5,getmaxy()/2-9,getmaxx()/2+75,getmaxy()/2+11);
							if ( j == 10 ) outtextxy(getmaxx()/2,getmaxy()/2-7,"0");
							if ( j == 20 ) outtextxy(getmaxx()/2,getmaxy()/2-7,"1");
							showmouseptr();
							}
						}

					if ( ok.click () )
						{
						type = 2;
						if ( j == 10 ) opt[0] = 0;
						if ( j == 20 ) opt[0] = 1;
						if ( atoi(init.z) > 0 && atoi(init.z) < 32765 ) opt[1] = atoi(init.z);
						opt[2] = 0;
						redraw();
						break;
						}

					if ( init.click  () )
						{
						if ( atoi(init.z) < 1 || atoi(init.z) > 32765 ) printf("\a");
						}

					}
				} 
			draw();
			return;
			}
		if ( type < 4 && k == 0 )
			{
			R[2] = 1;
			R[3] = -1;
			strcpy(ch[0],"Delete");
			j = menu();
			if ( j == 10 ) delete this;
			redraw();
			return;
			}
		if ( k == 0 && type > 10 && type < 100 )
			{
			R[2] = 2;
			R[3] = -1;
			strcpy(ch[0],"Properties");
			strcpy(ch[1],"Delete");
			R[5] = menu();
			if ( R[5] != -1 ) j = R[5];
			if ( j == 20 ) { delete this; redraw(); return; }
			if ( j == 10 )
				{
				hidemouseptr();
				workspace(getmaxx()/2-120,getmaxy()/2-70,getmaxx()/2+120,getmaxy()/2+70,"Properties Dialog Box");
				strcpy(ch[0],"Or");
				strcpy(ch[1],"Nor");
				strcpy(ch[2],"Exor");
				strcpy(ch[3],"Exnor");
				strcpy(ch[4],"And");
				strcpy(ch[5],"Nand");
				strcpy(ch[6],"Not");
				strcpy(ch[7],"Buffer");
				strcpy(ch[9],"SR");
				strcpy(ch[10],"D");
				strcpy(ch[11],"JK");
				strcpy(ch[12],"T");
				Button
					close  (getmaxx()/2+108,getmaxy()/2-58,1,"CLOSE","close"),
					ok     (getmaxx()/2,getmaxy()/2+55,0,"  OK  ","Ok"),
					down1  (getmaxx()/2+40,getmaxy()/2-20,1,"DOWN","Change to"),
					down2  (getmaxx()/2+40,getmaxy()/2 +2,1,"DOWN","Type");
				Textbox
					delay  (getmaxx()/2-10,getmaxy()/2+24);
					setfillstyle(1,15);
				bar(getmaxx()/2-50,getmaxy()/2-30,getmaxx()/2+30,getmaxy()/2-10);
				bar(getmaxx()/2-50,getmaxy()/2- 8,getmaxx()/2+30,getmaxy()/2+12);
				setcolor(0);
				outtextxy(getmaxx()/2-110,getmaxy()/2-30,"Change to ");
				outtextxy(getmaxx()/2-110,getmaxy()/2- 7,"     Type ");
				outtextxy(getmaxx()/2-110,getmaxy()/2+16,"    Delay ");
				line(getmaxx()/2+30,getmaxy()/2-30,getmaxx()/2+30,getmaxy()/2-10);
				line(getmaxx()/2+30,getmaxy()/2- 8,getmaxx()/2+30,getmaxy()/2+12);
				rectangle(getmaxx()/2-50,getmaxy()/2-30,getmaxx()/2+50,getmaxy()/2-10);
				rectangle(getmaxx()/2-50,getmaxy()/2- 8,getmaxx()/2+50,getmaxy()/2+12);
				memorycheck();
				setfillstyle(1,15);
				j = type/10;
				if ( type == 71 )
					{
					bar(getmaxx()/2-49,getmaxy()/2- 7,getmaxx()/2+29,getmaxy()/2+11);
					outtextxy(getmaxx()/2-45,getmaxy()/2-26,"Not");
					j = type;
					}
				if ( type == 72 )
					{
					bar(getmaxx()/2-49,getmaxy()/2- 7,getmaxx()/2+29,getmaxy()/2+11);
					outtextxy(getmaxx()/2-45,getmaxy()/2-26,"Buffer");
					j = type;
					}
				if ( j < 7 )        outtextxy(getmaxx()/2-45,getmaxy()/2-26,ch[j-1]);
				if ( j > 7 && j < 13 )
					{
					if ( j == 8 ) j = 9; else j = 11;
					if ( type%10 > 3 )  outtextxy(getmaxx()/2-45,getmaxy()/2-26,ch[++j]);
					else                outtextxy(getmaxx()/2-45,getmaxy()/2-26,ch[j]);
					}
				if ( j < 7 )
					{
					strcpy(ch[2],"2 Inputs");
					strcpy(ch[3],"3 Inputs");
					strcpy(ch[4],"4 Inputs");
					strcpy(ch[6],"8 Inputs");
					i = type%10;
					if ( i == 8 ) i = 6;
					outtextxy(getmaxx()/2-45,getmaxy()/2-5,ch[i]);
					}
				if ( j > 8 && j < 13 )
					{
					strcpy(ch[0],"Latch");
					strcpy(ch[1],"Pos_Edge FF");
					strcpy(ch[2],"Neg_Edge FF");
					i = (10-(type%5))+((j-9)*5);
					outtextxy(getmaxx()/2-45,getmaxy()/2-5,ch[4-(i%5)]);
					}
				showmouseptr();
					while (1)
					{
					getclick();
						if ( delay.click() )
						{
						int k;
						if ( strlen(delay.z) == 0 ) printf("\a");
						else
							{
							k = 0;
							while (1)
								{
								if ( delay.z[k] == '\0' ) break;
								if ( isdigit(delay.z[k]) ) k++;
								else { k = -1; printf("\a"); break; }
								}
							if ( k != -1 ) k = atoi(delay.z);
							}
						}
						if ( down1.click () )
						{
						strcpy(ch[0],"Or");
						strcpy(ch[1],"Nor");
						strcpy(ch[2],"Exor");
						strcpy(ch[3],"Exnor");
						strcpy(ch[4],"And");
						strcpy(ch[5],"Nand");
						strcpy(ch[6],"Not");
						strcpy(ch[7],"Buffer");
						strcpy(ch[8],"SR");
						strcpy(ch[9],"D");
						strcpy(ch[10],"JK");
						strcpy(ch[11],"T");
						R[0] = getmaxx()/2-50;
						R[1] = getmaxy()/2-10;
						R[2] = 12;
						R[3] = -1;
						R[4] = menu();
						if ( R[4] != -1 )
							{
							j = R[4]/10;
							setfillstyle(1,15);
							hidemouseptr();
							bar(getmaxx()/2-49,getmaxy()/2-29,getmaxx()/2+29,getmaxy()/2-11);
							outtextxy(getmaxx()/2-45,getmaxy()/2-26,ch[j-1]);
							if ( j == 7 )
								{
								j = 71;
								setfillstyle(1,15);
								bar(getmaxx()/2-49,getmaxy()/2- 7,getmaxx()/2+29,getmaxy()/2+11);
								}
							if ( j == 8 )
								{
								j = 72;
								setfillstyle(1,15);
								bar(getmaxx()/2-49,getmaxy()/2- 7,getmaxx()/2+29,getmaxy()/2+11);
								}
							if ( j > 8 && j < 13 && i > 6 ) i = 9 + ( j-9 )*5;
							showmouseptr();
							}
						}
						if ( down2.click () )
						{
						R[0] = getmaxx()/2-50;
						R[1] = getmaxy()/2+12;
						if ( j < 7 )
							{
							R[2] = 4;
							R[3] = -1;
							strcpy(ch[0],"2 Inputs");
							strcpy(ch[1],"3 Inputs");
							strcpy(ch[2],"4 Inputs");
							strcpy(ch[3],"8 Inputs");
							}
						else
							{
							R[2] = 3;
							R[3] = -1;
							strcpy(ch[0],"Latch");
							strcpy(ch[1],"Pos_edge FF");
							strcpy(ch[2],"Neg_edge FF");
							}
						if ( j != 71 && j != 72 )
							{
							R[4] = menu();
							if ( R[4] != -1 )
								{
								i = R[4];
								setfillstyle(1,15);
								hidemouseptr();
								bar(getmaxx()/2-49,getmaxy()/2- 7,getmaxx()/2+29,getmaxy()/2+11);
								outtextxy(getmaxx()/2-45,getmaxy()/2-5,ch[(i/10)-1]);
								showmouseptr();
								if ( j < 7 )
									{
									i = R[4]/10;
									if ( i == 4 ) i = 6; else i++;
									}
								if ( j > 8 && j < 13 )
									{
									i = R[4]/10;
									i = (10-i)+((j-9)*5);
									}
								}
							}
						}
						if ( close.click () )
						{
						redraw();
						return;
						}
						if ( ok.click () )
						{
						if ( j < 7 && i > 6 ) printf("\a"); else
						if ( j > 8 && j < 13 && (i < 7 || i > 24) ) printf("\a");
						else
							{
							if ( j  < 7 ) { if ( i == 6 ) i = 8; changeto((j*10)+i); } else
							if ( j  > 8 && j < 13 ) changeto((j*10)-i); else
							changeto(j);
							redraw();
							return;
							}
						}
					}
				}
			}
		}
	}
}


/*
--------------------------------------------------------------------------------------------
Class name :- Line
Members    :-
      i_no  - Stores the number of input to which the line is connected
      o_no  - Stores the number of output to which the line is connected	
   ip_addr  - Stores the address of the input component to which the line is connected
   op_addr  - Stores the address of the output component to which the line is connected	
      next  - Points to the next line in the linked list
 line_base  - Stores the starting address of the Linked list
 line_curr  - Stores the address of the last line linked to the list
line_number - Denotes the number of lines in the linked list
--------------------------------------------------------------------------------------------
*/

class Line
{
public:
	int i_no,o_no;
	comp *ip_addr, *op_addr;
	Line *next;
	void draw ();
};

Line *line_base, *line_curr, *t_line;
int line_number = 0;

/*
--------------------------------------------------------------------------------------------
void draw ();
Used to draw a line between the input and output to represent a wire
Tries to connect the two terminals without overlapping any other component
Arguement :- NULL
Returns   :- NULL
--------------------------------------------------------------------------------------------
*/

void Line::draw ()
{
int i,j,x1,y1,x2,y2;

if ( ip_addr->type == 3 )
	{
	x1 = (ip_addr->xx)-11;
	y1 = (ip_addr->yy);
	}

if ( ip_addr->type > 10 && ip_addr->type < 70 )
	{
	if ( ip_addr->type%10 == 2 ) j =  4;
	if ( ip_addr->type%10 == 3 ) j =  8;
	if ( ip_addr->type%10 == 4 ) j = 12;
	if ( ip_addr->type%10 == 8 ) j = 28;
	x1 = (ip_addr->xx)-16;
	y1 = (ip_addr->yy)-j+(i_no*8);
	}

if ( ip_addr->type > 70 && ip_addr->type < 80 )
	{
	x1 = (ip_addr->xx)-10;
	if ( i_no == 0 ) y1 = (ip_addr->yy);
	else             y1 = (ip_addr->yy)+10;
	}

if ( ip_addr->type > 80 && ip_addr->type < 100 )
	{
	if ( i_no == 0 ) { x1 = (ip_addr->xx)   ; y1 = (ip_addr->yy)-28; }
	if ( i_no == 1 ) { x1 = (ip_addr->xx)   ; y1 = (ip_addr->yy)+28; }
	if ( i_no == 2 ) { x1 = (ip_addr->xx)-16; y1 = (ip_addr->yy)   ; }
	if ( i_no == 3 ) { x1 = (ip_addr->xx)-16; y1 = (ip_addr->yy)-10; }
	if ( i_no == 4 ) { x1 = (ip_addr->xx)-16; y1 = (ip_addr->yy)+10; }
	}

if ( ip_addr->type > 100 && ip_addr->type < 1000 )
	{
	i  = ((ip_addr->type)/10)%10;
	x1 = (ip_addr->xx)-15;
	y1 = (ip_addr->yy)-(4*i)+(i_no*8)+4;
	}

if ( op_addr->type > 100 && op_addr->type < 1000 )
	{
	i  = (op_addr->type)%10;
	x2 = (op_addr->xx)+15;
	y2 = (op_addr->yy)-(4*i)+(o_no*8)+4;
	}

if ( op_addr->type < 3 )
	{
	x2 = (op_addr->xx)+11;
	y2 = (op_addr->yy);
	}

if ( op_addr->type > 10 && op_addr->type < 70 )
	{
	x2 = (op_addr->xx)+19;
	y2 = (op_addr->yy);
	}

if ( op_addr->type > 70 && op_addr->type < 80 )
	{
	x2 = (op_addr->xx)+11;
	y2 = (op_addr->yy);
	}

if ( op_addr->type > 80 && op_addr->type < 100 )
	{
	x2 = (op_addr->xx)+19;
	if ( o_no == 0 ) y2 = (op_addr->yy)-10;
	else             y2 = (op_addr->yy)+10;
	}
hidemouseptr();
if ( x1 > x2 )
	{
	R[9] = (x1+x2)/2;
	for ( R[0] = (x1+x2)/2, R[2] = -1 ; ; R[0] = R[9]+(R[2]*Shift) )
		{
		R[6] = 1;
		if ( R[0] < x2 || R[0] > x1 ) break;
		for ( i = x2, j = y2 ; i <= R[0] ; i++ )
		if  ( invalid_color(i,j) ) { R[6] = 0; break; }
		if  ( y1 < y2 )
			{
			for ( j = y1 ; j <= y2 && R[6] ; j++ )
			if  ( invalid_color(i,j) ) { R[6] = 0; break; }
			}
		else
			{
			for ( j = y1         ; j >= y2 && R[6] ; j-- )
			if  ( invalid_color(i,j) ) { R[6] = 0; break; }
			}
		for ( i =  R[0]      ; i <= x1 && R[6] ; i++ )
		if  ( invalid_color(i,j) ) { R[6] = 0; break; }
		if ( R[6] )
			{
			setcolor(2);
			line(x1,y1,R[0],y1);
			line(R[0],y1,R[0],y2);
			line(R[0],y2,x2,y2);
			setcolor(0);
			showmouseptr();
			return;
			}
		if ( R[2] > 0 ) R[2]++;
		R[2] = -(R[2]);
		}
	}

if ( y1 > y2 )
	{
	i  = y1;
	y1 = y2;
	y2 =  i;
	i  = x1;
	x1 = x2;
	x2 =  i;
	}
R[7] = (y1+y2)/2;
for ( R[6] = R[7], R[8] = -1 ; ; R[6] = R[7] + (R[8]*Shift) )
	{
	if ( R[6] < 50 || R[6] > getmaxy()-10 ) break;
	if ( x1 < x2 )   { R[0] =   x1; R[1] =   x2; }
	else             { R[0] =   x2; R[1] =   x1; }
	if ( R[6] > y1 ) { R[2] =   y1; R[3] = R[6]; }
	else             { R[2] = R[6]; R[3] =   y1; }
	if ( R[6] < y2 ) { R[4] = R[6]; R[5] =   y2; }
	else             { R[4] =   y2; R[5] = R[6]; }
	R[9] = 1;
	for ( i = R[0], j = R[2] ; j <= R[3] && R[9] ; j++ )
	if  ( invalid_color(i,j) ) { R[9] = 0; break; }
	for ( i = R[0], j = R[6] ; i <= R[1] && R[9] ; i++ )
	if  ( invalid_color(i,j) ) { R[9] = 0; break; }
	for ( i = R[1], j = R[4] ; j <= R[5] && R[9] ; j++ )
	if  ( invalid_color(i,j) ) { R[9] = 0; break; }
	if  ( R[9] )
		{
		setcolor(2);
		line(x1,  y1,x1,R[6]);
		line(x1,R[6],x2,R[6]);
		line(x2,R[6],x2,  y2);
		setcolor(0);
		showmouseptr();
		return;
		}
	if  ( R[8] > 0 ) R[8]++;
	R[8] = -(R[8]);
	}
setcolor(2);
line(x1,y1,x2,y2);
setcolor(0);
showmouseptr();
}

/*
--------------------------------------------------------------------------------------------
create_line ();
Used to create a line and link it to the linked list. It also draws the line
Arguement :- NULL
Returns   :- NULL
--------------------------------------------------------------------------------------------
*/

void create_line ()
{
t_line = new Line;
if ( line_number == 0 )
line_base       = t_line; else
line_curr->next = t_line;
line_curr       = t_line;
t_line->next    = NULL;
line_number++;
t_line->ip_addr = cp;
t_line->op_addr = op;
t_line->i_no    = R[12];
t_line->o_no    = R[11];
t_line->draw();
}

/*
--------------------------------------------------------------------------------------------
destroy_line ();
Used to delete a line and remove it from the linked list.
Arguement :-
	t_comp - Component to which the line is connected in the input
	     i - Position of the input in the component
Returns   :- NULL
--------------------------------------------------------------------------------------------
*/

void destroy_line ( comp *t_comp, int i )
{
Line *r, *t_line;
for ( t_line = line_base ; t_line != NULL ; t_line = t_line->next )
	{
	if ( line_base->ip_addr == t_comp && line_base->i_no == i )
		{
		if ( line_base->next == NULL ) line_curr = NULL;
		line_base = line_base->next;
		line_number--;
		delete t_line;
		return;
		}
	if ( t_line->ip_addr == t_comp && t_line->i_no == i )
		{
		if ( t_line->next == NULL ) line_curr = r;
		r->next = t_line->next;
		line_number--;
		delete t_line;
		return;
		}
	r = t_line;
	}
}

/*
--------------------------------------------------------------------------------------------
change ();
Used to allocate required memory for the created component
Arguement :- NULL
Returns   :- NULL
--------------------------------------------------------------------------------------------
*/

void comp::change ()
{
int i,j,k;
if ( type  < 3 ) { i = 0; j = 3; }
if ( type == 3 ) { i = 1; j = 0; }
if ( type  > 10 && type <  80 ) { i = type%10; j = 1; }
if ( type  > 80 && type < 100 )
	{
	if ( type%10 < 5 ) i = 5;
	else               i = 4;
	j = 3;
	}
if ( type > 100 && type < 1000 )
	{
	i = (type/10)%10;
	if ( i == 0 ) i = 11;
	j = type%10;
	}
if ( i != 0 ) ipt = (int **)malloc(i*2);
if ( j != 0 ) opt = (int  *)malloc(j*2);
for ( k = 0 ; k < i ; k++ ) *(ipt+k) = NULL;
for ( k = 0 ; k < j ; k++ ) opt[k] = 2;
}

/*
--------------------------------------------------------------------------------------------
move ();
Used to move a component from one position to another on the workspace
Arguement :- NULL
Returns   :- NULL
--------------------------------------------------------------------------------------------
*/

void comp::move ()
{
int i = 0,j;
void *image;
if ( type <  4               && x > xx- 5 && x < xx+ 5 && y > yy- 3 && y < yy+ 3 ) i = 1;
if ( type > 10 && type <  70 && x > xx- 8 && x < xx+18 && y > yy- 8 && y < yy+ 8 ) i = 1;
if ( type > 70 && type <  80 && x > xx- 5 && x < xx+ 2 && y > yy- 7 && y < yy+ 7 ) i = 1;
if ( type > 80 && type < 100 && x > xx-10 && x < xx+10 && y > yy-20 && y < yy+20 ) i = 1;
if ( type > 100 && type < 1000 )
	{
	if ( (type/10)%10 > type%10 ) j = (type/10)%10; else j = type%10;
	j = (4*j);
	if ( x > xx-10 && x < xx+10 && y > yy-j && y < yy+j ) i = 1;
	}

if (i)
	{
	getclick();
	if ( (button&1) )
		{
		show("Drag the component to its new position");
		restrictmouseptr(20,75,getmaxx()-20,getmaxy()-30);
		image = malloc(imagesize(x-10,y-10,x+10,y+10));
		hidemouseptr();
		getimage(x-10,y-10,x+10,y+10,image);
		showmouseptr();
		i = x-10;
		j = y-10;

		while ( getclick() )
			{
			while ( x-10 == i && y-10 == j ) if ( getclick() != 1 ) goto over;
			hidemouseptr();
			putimage(i,j,image,COPY_PUT);
			getimage(x-10,y-10,x+10,y+10,image);
			setcolor(0);
			rectangle(x-10,y-10,x+10,y+10);
			showmouseptr();
			i = x-10;
			j = y-10;
			}
over:
		hidemouseptr();
		putimage(i,j,image,COPY_PUT);
		showmouseptr();
		xx = x;
		yy = y;
		redraw();
		restrictmouseptr(0,0,getmaxx(),getmaxy());
		free(image);
		}
	}
}

/*
--------------------------------------------------------------------------------------------
input ();
Used to connect the input of a particular component to the output of another component
Arguement :- NULL
Returns   :- NULL
--------------------------------------------------------------------------------------------
*/

void comp::input ()
{
int i,j;
comp *t_comp;
getclick();

if ( type > 80 && type < 100 )
	{
	if ( x > xx- 3 && x < xx+ 3 )
		{
		if ( y > yy-30 && y < yy-24 )
			{
			if ( stay(xx- 3,yy-30,xx+ 3,yy-24) )
			if ( mouseptr_follower(xx,yy-27) )
				{
				R[12] = 0;
				t_comp = cp;
				destroy_line(t_comp,R[12]);
				create_line();
				*(cp->ipt+R[12]) = op->opt+R[11];
				redraw();
				}
			}
		if ( y > yy+24 && y < yy+30 )
			{
			if ( stay(xx- 3,yy+24,xx+ 3,yy+30) )
			if ( mouseptr_follower(xx,yy+27) )
				{
				R[12] = 1;
				t_comp = cp;
				destroy_line(t_comp,R[12]);
				create_line();
				*(cp->ipt+R[12]) = op->opt+R[11];
				redraw();
				}
			}
		}
	if ( x > xx-18 && x < xx-12 )
		{
		if ( y > yy- 3 && y < yy+ 3 )
		if ( stay(xx-18,yy- 3,xx-12,yy+ 3) )
		if ( mouseptr_follower(xx-15,yy) )
			{
			R[12] = 2;
			t_comp = cp;
			destroy_line(t_comp,R[12]);
			create_line();
			*(cp->ipt+R[12]) = op->opt+R[11];
			redraw();
			}
		if ( y > yy-13 && y < yy- 7 )
		if ( stay(xx-18,yy-13,xx-12,yy- 7) )
		if ( mouseptr_follower(xx-15,yy-10) )
			{
			R[12] = 3;
			t_comp = cp;
			destroy_line(t_comp,R[12]);
			create_line();
			*(cp->ipt+R[12]) = op->opt+R[11];
			redraw();
			}
		if ( type%10 < 5 )
		if ( y > yy+ 7 && y < yy+13 )
		if ( stay(xx-18,yy+ 7,xx-12,yy+13) )
		if ( mouseptr_follower(xx-15,yy+10) )
			{
			R[12] = 4;
			t_comp = cp;
			destroy_line(t_comp,R[12]);
			create_line();
			*(cp->ipt+R[12]) = op->opt+R[11];
			redraw();
			}
		}
	}
if ( type > 70 && type <  80 )
	{
	if ( x > xx-12 && x < xx- 8 )
		{
		if ( y > yy- 2 && y < yy+ 2 )
		if ( stay(xx-13,yy- 3,xx- 7,yy+ 3) )
		if ( mouseptr_follower(xx-10,yy) )
			{
			R[12] = 0;
			t_comp = cp;
			destroy_line(t_comp,R[12]);
			create_line();
			*(cp->ipt+R[12]) = op->opt+R[11];
			redraw();
			}
		if ( type == 72 )
		if ( y > yy+ 8 && y < yy+12 )
		if ( stay(xx-13,yy+ 7,xx- 7,yy+13) )
		if ( mouseptr_follower(xx-10,yy+10) )
			{
			R[12] = 1;
			t_comp = cp;		
			destroy_line(t_comp,R[12]);
			create_line();
			*(cp->ipt+R[12]) = op->opt+R[11];
			redraw();
			}
		}
	}
if ( type == 3 )
	{
	if ( x > xx-13 && x < xx-7 && y > yy-3 && y < yy+3 )
	if ( stay(xx-13,yy-3,xx-7,yy+3) )
	if ( mouseptr_follower(xx-10,yy) )
		{
		R[12] = 0;
		comp *t_comp;
		t_comp = cp;
		destroy_line(t_comp,R[12]);
		create_line();
		*(cp->ipt+R[12]) = op->opt+R[11];
		redraw();
		}
	}
if ( type > 100 && type < 1000 )
	{
	if ( x > xx-17 && x < xx-11 )
		{
		i = (type/10)%10;
		for ( j = 0 ; j < i ; j++ )
			{
			if ( y > yy-(4*i)+(j*8)+1 && y < yy-(4*i)+(j*8)+7 )
			if ( stay(xx-17,yy-(4*i)+(j*8)+1,xx-11,yy-(4*i)+(j*8)+7) )
			if ( mouseptr_follower(xx-10,yy-(4*i)+(j*8)+4) )
				{
				R[12] = j;
				comp *t_comp;
				t_comp = cp;
				destroy_line(t_comp,R[12]);
				create_line();
				*(cp->ipt+R[12]) = op->opt+R[11];
				redraw();
				}
			}
		}
	}
if ( type > 10 && type < 70 )
	{
	if ( x > xx-18 && x < xx-12 )
		{
		if ( type%10 == 2 ) j =  4;
		if ( type%10 == 3 ) j =  8;
		if ( type%10 == 4 ) j = 12;
		if ( type%10 == 8 ) j = 28;
		for ( i = 0 ; i < type%10 ; i++ )
			{
			getclick();
			if ( y > (yy-j)+(i*8)-3 && y < (yy-j)+(i*8)+3 )
			if ( stay(xx-18,(yy-j)+(i*8)-3,xx-12,(yy-j)+(i*8)+3) )
			if ( mouseptr_follower(xx-15,(yy-j)+(i*8)) )
				{
				R[12] = i;
				comp *t_comp;
				t_comp = cp;
				destroy_line(t_comp,R[12]);
				create_line();
				*(cp->ipt+R[12]) = op->opt+R[11];
				redraw();
				}
			}
		}
	}
}

/*
--------------------------------------------------------------------------------------------
output ();
Used to identify whether the output terminal of a component is clicked
Arguement :- NULL
Returns   :- 
	1 if an output terminal is clicked
	0 if an output terminal was not clicked
--------------------------------------------------------------------------------------------
*/

int comp::output ()
{
int i;
if ( type < 3 )
	{
	getclick();
	if ( x > xx+7 && x < xx+13 && y > yy-3 && y < yy+3 )
	if ( stay(xx+7,yy-3,xx+13,yy+3 ) )
		{
		R[11] = 0;
		return(1);
		}
	}
if ( type > 10 && type < 70 )
	{
	getclick();
	if ( x > xx+15 && x < xx+21 && y > yy-3 && y < yy+3 )
	if ( stay(xx+15,yy-3,xx+21,yy+3) )
		{
		R[11] = 0;
		return(1);
		}
	}
if ( type > 70 && type < 80 )
	{
	getclick();
	if ( x > xx+7 && x < xx+13 && y > yy-3 && y < yy+3 )
	if ( stay(xx+7,yy-3,xx+13,yy+3) )
		{
		R[11] = 0;
		return(1);
		}
	}
if ( type > 80 && type < 100 )
	{
	getclick();
	if ( x > xx+15 && x < xx+21 )
		{
		if ( y > yy-13 && y < yy-7 )
		if ( stay(xx+15,yy-13,xx+21,yy-7) )
			{
			R[11] = 0;
			return(1);
			}
		if ( y > yy+7 && y < yy+13 )
		if ( stay(xx+15,yy+7,xx+21,yy+13) )
			{
			R[11] = 1;
			return(1);
			}
		}
	}
int k;
if ( type > 100 && type < 1000 )
	{
	getclick();
	if ( x > xx+11 && x < xx+17 )
		{
		i = type%10;
		for ( k = 0 ; k < i ; k++ )
			{
			if ( y > yy-(4*i)+(k*8)+1 && y < yy-(4*i)+(k*8)+7 )
			if ( stay(xx+11,yy-(4*i)+(k*8)+1,xx+17,yy-(4*i)+(k*8)+7) )
				{
				R[11] = k;
				return(1);
				}
			}
		}
	}
return(0);
}

/*
--------------------------------------------------------------------------------------------
mouseptr_follower ();
Used to connect a particular point to another point with a line.
Arguement :- 
	xx - X coordinate from which the line must be drawn
	yy - Y coordinate from which the line must be drawn
Returns   :- NULL
--------------------------------------------------------------------------------------------
*/

int comp::mouseptr_follower ( int xx, int yy )
{
void *image1, *image2;
int i,j,k = 0;
setcolor(0);
show("Click on an output terminal to complete the connection, Right click to return");
restrictmouseptr(20,75,getmaxx()-20,getmaxy()-30);
while (1)
	{
	getclick();
	if ( (button&2) )
		{
		if ( k )
			{
			hidemouseptr();
			putimage(R[0],R[1],image1,COPY_PUT);
			putimage(R[2],R[3],image2,COPY_PUT);
			showmouseptr();
			free(image1);
			free(image2);
			}
		redraw();
		restrictmouseptr(0,0,getmaxx(),getmaxy());
		return(0);
		}
	if ( k && i == x && j == y )
	while ( i == x && j == y )
		{
		for ( op = baseaddr ; op != NULL ; op = op->next )
		if  ( op->output() )
			{
			hidemouseptr();
			putimage(R[0],R[1],image1,COPY_PUT);
			putimage(R[2],R[3],image2,COPY_PUT);
			free(image1);
			free(image2);
			showmouseptr();
			redraw();
			restrictmouseptr(0,0,getmaxx(),getmaxy());
			show("Click on the input terminal to make connections, Right click to return");
			return(1);
			}
		if ( (button&2) )
			{
			redraw();
			restrictmouseptr(0,0,getmaxx(),getmaxy());
			return(0);
			}
		}
	if (k)
		{
		hidemouseptr();
		putimage(R[0],R[1],image1,COPY_PUT);
		putimage(R[2],R[3],image2,COPY_PUT);
		showmouseptr();
		free(image1);
		free(image2);
		}
	else k = 1;
	hidemouseptr();
	if ( x < xx )
		{
		image2 = malloc(imagesize(x,yy,xx,yy));
		getimage(x,yy,xx,yy,image2);
		line(x,yy,xx,yy);
		R[2] =  x;
		R[3] = yy;
		if ( y < yy )
			{
			image1 = malloc(imagesize(x,y,x,yy));
			getimage(x,y,x,yy,image1);
			line(x,y,x,yy);
			R[0] = x;
			R[1] = y;
			}
		else
			{
			image1 = malloc(imagesize(x,yy,x,y));
			getimage(x,yy,x,y,image1);
			line(x,yy,x,y);
			R[0] = x;
			R[1] = yy;
			}
		}
	else
		{
		image2 = malloc(imagesize(xx,yy,x,yy));
		getimage(xx,yy,x,yy,image2);
		line(xx,yy,x,yy);
		R[2] = xx;
		R[3] = yy;
		if ( y < yy )
			{
			image1 = malloc(imagesize(x,y,x,yy));
			getimage(x,y,x,yy,image1);
			line(x,y,x,yy);
			R[0] = x;
			R[1] = y;
			}
		else
			{
			image1 = malloc(imagesize(x,yy,x,y));
			getimage(x,yy,x,y,image1);
			line(x,yy,x,y);
			R[0] = x;
			R[1] = yy;
			}
		}
	i = x;
	j = y;
	showmouseptr();
	} 
}

/*
--------------------------------------------------------------------------------------------
draw ();
Used to draw the component on the screen
Arguement :- NULL
Returns   :- NULL
--------------------------------------------------------------------------------------------
*/

void comp::draw ()
{
int i,j,k,s;
hidemouseptr();
setcolor(0);
if ( type > 100 && type < 1000 )
	{
	i = (type/10)%10;
	if ( i == 0 ) i = 11;
	j = type%10;
	if ( i > j ) s = i; else s = j;
	setcolor(0);
	for ( k = 0 ; k < i ; k++ ) line(xx-14,yy-(4*i)+(8*k)+4,xx-10,yy-(4*i)+(8*k)+4);
	for ( k = 0 ; k < j ; k++ ) line(xx+14,yy-(4*j)+(8*k)+4,xx+10,yy-(4*j)+(8*k)+4);
	if ( type == 720 )
		{
		line(xx-10,yy-4,xx-10,yy-8);
		line(xx-10,yy+4,xx-2,yy+4);
		line(xx-2,yy+4,xx-2,yy-8);
		line(xx-12,yy-8,xx,yy-8);
		line(xx-12,yy-8,xx-12,yy-12);
		line(xx,yy-8,xx,yy-12);
		arc(xx-6,yy-12,0,180,6);
		if ( **(ipt+0) == 1 && **(ipt+1) == 0 ) setfillstyle(1,12);
		else                                    setfillstyle(1,15);
		floodfill(xx-6,yy-13,0);
		showmouseptr();
		return;
		}
	setfillstyle(1,9);
	bar(xx-10,yy-(4*s),xx+10,yy+(4*s));
	rectangle(xx-10,yy-(4*s),xx+10,yy+(4*s));
	if ( type == 780 )
		{
		setfillstyle(1,0);
		bar(xx-10,yy-(4*s),xx+10,yy+(4*s));
		if ( **(ipt+7) == 0 )
			{
			setcolor(12);
			if ( **(ipt+0) == 1 ) line(xx-6,yy-12,xx+6,yy-12);
			if ( **(ipt+1) == 1 ) line(xx+6,yy-12,xx+6,yy   );
			if ( **(ipt+2) == 1 ) line(xx+6,yy   ,xx+6,yy+12);
			if ( **(ipt+3) == 1 ) line(xx+6,yy+12,xx-6,yy+12);
			if ( **(ipt+4) == 1 ) line(xx-6,yy+12,xx-6,yy   );
			if ( **(ipt+5) == 1 ) line(xx-6,yy   ,xx-6,yy-12);
			if ( **(ipt+6) == 1 ) line(xx-6,yy   ,xx+6,yy   );
			}
		}
	if ( type == 750 )
		{
		setfillstyle(1,0);
		bar(xx-10,yy-(4*s),xx+10,yy+(4*s));
		if ( **(ipt+4) == 0 && ipt+4 != NULL )
			{
			bcdto7seg(**(ipt+0),**(ipt+1),**(ipt+2),**(ipt+3));
			setcolor(12);
			if ( R[0] == 1 ) line(xx-6,yy-12,xx+6,yy-12);
			if ( R[1] == 1 ) line(xx+6,yy-12,xx+6,yy   );
			if ( R[2] == 1 ) line(xx+6,yy   ,xx+6,yy+12);
			if ( R[3] == 1 ) line(xx+6,yy+12,xx-6,yy+12);
			if ( R[4] == 1 ) line(xx-6,yy+12,xx-6,yy   );
			if ( R[5] == 1 ) line(xx-6,yy   ,xx-6,yy-12);
			if ( R[6] == 1 ) line(xx-6,yy   ,xx+6,yy   );
			}
		}
	showmouseptr();
	return;
	}
if ( type < 3 )
	{
	line(xx-5,yy-3,xx-5,yy+3);
	line(xx-5,yy+3,xx,yy+3);
	line(xx,yy+3,xx+5,yy);
	line(xx+5,yy,xx,yy-3);
	line(xx,yy-3,xx-5,yy-3);
	line(xx+5,yy,xx+10,yy);
	if ( opt[0] == 0 ) setfillstyle(1,12); else
	if ( opt[0] == 1 ) setfillstyle(1,10); else
	if ( opt[0] == 6 ) setfillstyle(1, 9); else
	setfillstyle(1,14);
	floodfill(xx,yy,0);
	showmouseptr();
	return;
	}
if ( type == 3 )
	{
	line(xx+5,yy-3,xx+5,yy+3);
	line(xx+5,yy+3,xx,yy+3);
	line(xx,yy+3,xx-5,yy);
	line(xx-5,yy,xx,yy-3);
	line(xx,yy-3,xx+5,yy-3);
	line(xx-5,yy,xx-10,yy);
	if ( *(ipt+0) != NULL )
		{
		if ( **(ipt+0) == 0 ) setfillstyle(1,12); else
		if ( **(ipt+0) == 1 ) setfillstyle(1,10); else
		if ( **(ipt+0) == 2 ) setfillstyle(1,14); else
		if ( **(ipt+0) == 6 ) setfillstyle(1, 9);
		}
	else
	setfillstyle(1,9);
	floodfill(xx,yy,0);
	showmouseptr();
	return;
	}
if ( type > 80 && type < 100 )
	{
	rectangle(xx-10,yy-20,xx+10,yy+20);
	setfillstyle(SOLID_FILL,0);
	circle(xx,yy-22,2);
	floodfill(xx,yy-22,0);
	circle(xx,yy+22,2);
	floodfill(xx+12,yy+10,0);
	line(xx,yy-24,xx,yy-27);
	line(xx,yy+24,xx,yy+27);
	line(xx+14,yy+10,xx+18,yy+10);
	line(xx+10,yy-10,xx+18,yy-10);
	line(xx-15,yy-10,xx-10,yy-10);
	}
if ( type == 71 || type == 72 )
	{
	line(xx-5,yy-7,xx-5,yy+7);
	line(xx-5,yy-7,xx+2,yy);
	line(xx-5,yy+7,xx+2,yy);
	line(xx-5,yy,xx-10,yy);
	}
if ( type == 71 )
	{
	circle(xx+4,yy,2);
	setfillstyle(SOLID_FILL,0);
	floodfill(xx+4,yy,0);
	line(xx+6,yy,xx+10,yy);
	}
if ( type == 72 )
	{
	line(xx+2,yy,xx+10,yy);
	line(xx,yy+2,xx,yy+10);
	line(xx,yy+10,xx-10,yy+10);
	}
if ( type/10 > 0 && type/10 < 7 )
	{
	line(xx-10,yy- 8,xx-10,yy+ 8);
	line(xx+15,yy   ,xx+18,yy   );
	if ( type%10 == 2 )
		{
		line(xx-10,yy- 4,xx-15,yy- 4);
		line(xx-10,yy+ 4,xx-15,yy+ 4);
		}
	if ( type%10 == 3 )
		{
		line(xx-10,yy- 8,xx-15,yy- 8);
		line(xx-10,yy   ,xx-15,yy   );
		line(xx-10,yy+ 8,xx-15,yy+ 8);
		}
	if ( type%10 > 3 )
		{
		if ( type/10 < 5 ) i = 12; else i = 10;
		line(xx-i,yy-12,xx-i,yy-10);
		line(xx-i,yy+12,xx-i,yy+10);
		line(xx-10,yy-4,xx-15,yy-4);
		line(xx-10,yy+4,xx-15,yy+4);
		line(xx-i,yy-12,xx-15,yy-12);
		line(xx-i,yy+12,xx-15,yy+12);
		if ( type%10 == 8 )
			{
			if ( type/10 < 5 ) i = 12; else i = 10;
			line(xx-i,yy-28,xx-i,yy-10);
			line(xx-i,yy+28,xx-i,yy+10);
			line(xx-i,yy-20,xx-15,yy-20);
			line(xx-i,yy+20,xx-15,yy+20);
			line(xx-i,yy-28,xx-15,yy-28);
			line(xx-i,yy+28,xx-15,yy+28);
			}
		}
	}
if ( type/10 == 5 || type/10 == 6 )
	{
	line(xx-10,yy-10,xx-10,yy+10);
	line(xx-10,yy-10,xx+ 6,yy-10);
	line(xx-10,yy+10,xx+ 6,yy+10);
	line(xx+ 6,yy-10,xx+11,yy- 5);
	line(xx+ 6,yy+10,xx+11,yy+ 5);
	line(xx+11,yy- 5,xx+11,yy+ 5);
	}
if ( type/10 > 0 && type/10 < 5 )
	{
	line(xx-10,yy- 8,xx-12,yy-10);
	line(xx-10,yy+ 8,xx-12,yy+10);
	line(xx+ 2,yy-10,xx+12,yy   );
	line(xx+ 2,yy+10,xx+12,yy   );
	}
if ( type/10 == 4 || type/10 == 3 )
	{
	line(xx-9,yy-10,xx+2,yy-10);
	line(xx-9,yy+10,xx+2,yy+10);
	line(xx-7,yy-8,xx-7,yy+8);
	line(xx-7,yy-8,xx-9,yy-10);
	line(xx-7,yy+8,xx-9,yy+10);
	}
if ( type/10 == 1 || type/10 == 2 )
	{
	line(xx-12,yy-10,xx+ 2,yy-10);
	line(xx-12,yy+10,xx+ 2,yy+10);
	}
if ( type/10 == 2 || type/10 == 4 || type/10 == 6 )
	{
	circle(xx+13,yy,2);
	setfillstyle(SOLID_FILL,0);
	floodfill(xx+13,yy,0);
	}
if ( type/10 == 1 || type/10 == 3 || type/10 == 5 )
line(xx+12,yy,xx+16,yy);
setfillstyle(SOLID_FILL,9);
floodfill(xx,yy,0);
if ( type > 80 && type < 100 )
	{
	setfillstyle(SOLID_FILL,0);
	line(xx+1,yy-18,xx-1,yy-18);
	line(xx-1,yy-18,xx-1,yy-16);
	line(xx-1,yy-16,xx+1,yy-16);
	line(xx+1,yy-16,xx+1,yy-14);
	line(xx+1,yy-14,xx-1,yy-14);
	line(xx-1,yy+18,xx-1,yy+14);
	line(xx-1,yy+15,xx,yy+14);
	line(xx,yy+14,xx+1,yy+14);
	if ( type%5 != 1 )
		{
		line(xx-10,yy-5,xx-5,yy);
		line(xx-10,yy+5,xx-5,yy);
		line(xx-3,yy-2,xx-3,yy+2);
		line(xx-3,yy-2,xx-1,yy-2);
		line(xx-3,yy+2,xx-1,yy+2);
		if ( type%5 == 3 ) { circle(xx-11,yy,2); floodfill(xx-11,yy,0); }
		}
	else
		{
		line(xx-8,yy-2,xx-8,yy+2);
		line(xx-8,yy-2,xx-6,yy-2);
		line(xx-8,yy+2,xx-6,yy+2);
		}
	if ( type%10 < 5 ) line(xx-15,yy+10,xx-10,yy+10);
	line(xx-15,yy,xx-10,yy);
	setcolor(15);
	if ( type > 80 && type < 85 )
		{
		line(xx- 6,yy-12,xx- 8,yy-12);
		line(xx- 8,yy-12,xx- 8,yy-10);
		line(xx- 8,yy-10,xx- 6,yy-10);
		line(xx- 6,yy-10,xx- 6,yy- 8);
		line(xx- 6,yy- 8,xx- 8,yy- 8);
		line(xx- 8,yy+12,xx- 8,yy+ 8);
		line(xx- 8,yy+10,xx- 6,yy+12);
		rectangle(xx-8,yy+10,xx-6,yy+8);
		}
	if ( type > 85 && type < 90 )
		{
		rectangle(xx-8,yy-12,xx-6,yy-8);
		}
	if ( type > 90 && type < 95 )
		{
		line(xx-7,yy-12,xx-7,yy-8);
		line(xx-6,yy-12,xx-8,yy-12);
		line(xx-8,yy- 8,xx-7,yy-8);
		line(xx-8,yy+12,xx-8,yy+8);
		line(xx-8,yy+10,xx-6,yy+8);
		line(xx-8,yy+10,xx-6,yy+12);
		}
	if ( type > 95 && type < 100 )
		{
		line(xx-7,yy-8,xx-7,yy-12);
		line(xx-6,yy-12,xx-8,yy-12);
		}
	}
showmouseptr();
setcolor(0);
}

/*
--------------------------------------------------------------------------------------------
create ();
Used to create the components by placing them on the screen
Arguement :- 
	j - type number of the component to be created
Returns   :- NULL
--------------------------------------------------------------------------------------------
*/

void create ( int j )
{
show("Select a position to place the Component, right click to stop inserting components");
int i;
changecursor(cursor[2],8);
restrictmouseptr(20,75,getmaxx()-20,getmaxy()-30);
showmouseptr();
while (1)
	{
	i = getclick();
	if ( i == 1 )
		{
		while ( getclick() == 1 );
		comp *cp;
		cp = new comp;
		if ( cp == NULL )
			{
			msgbox("\aNot Enough Memory Space. Quiting application");
			closegraph();
			exit(0);
			}
		cp->xx = x;
		cp->yy = y;
		cp->type = j;
		cp->change();
		cp->draw();
		if ( number == 0 ) baseaddr = cp;
		else curraddr->next = cp;
		curraddr = cp;
		cp->next = NULL;
		number++;
		}
	if ( i == 2 ) break;
}
show("Digital System Design");
changecursor(cursor[0],0);
restrictmouseptr(0,0,getmaxx(),getmaxy());
showmouseptr();
memorycheck();
}

void decode ( int i )
{
if ( i  < 70 ) create(i+R[21]);
if ( i == 70 ) create(71);
if ( i == 80 ) create(72);
}

/*
--------------------------------------------------------------------------------------------
redraw ();
Used to redraw the entire circuit on the screen
Arguement :- NULL
Returns   :- NULL
--------------------------------------------------------------------------------------------
*/

void redraw ()
{
comp *cp;
Line *t_line;
hidemouseptr();
setfillstyle(1,15);
bar(1,66,getmaxx()-1,getmaxy()-2);
show("Digital System Design");
memorycheck();
for ( cp = baseaddr ; cp != NULL ; cp = cp->next ) cp->draw();
for ( t_line = line_base ; t_line != NULL ; t_line = t_line->next ) t_line->draw();
showmouseptr();
}