/*
--------------------------------------------------------------------------------------------
File Name   :-  Reloaded.cpp
Authors     :-  Raja Manikandan, R
		Rajiv Gogri
		Siva Prasad, T.G.
File Information :-
		Contains functions to manage the GUI objects on the screen
--------------------------------------------------------------------------------------------
*/

# define MAXROWS 16
# include <all.h>
# include <stackt.h>
# include <gui.h>
# include <picture.h>
# include "dc2_1.cpp"
# include "dc2_2.cpp"

/*
--------------------------------------------------------------------------------------------
Function Declarations
--------------------------------------------------------------------------------------------
*/

void   connect     ();
void   file_menu   ();
void   insert_menu ();
void   option_menu ();
void   insert_gate ();
void   fan_in      ();
void   insert_flip ();
void   insert_comp ();
void   IO_click    ();
void   run_for     ();
void   run         ();
void   new_cir     ();
void   save_cir    ();
void   open_cir    ();
void   imp_cir     ();
void   DSD         ();
int    get_name    ();
int    netlist     ( int * );
int  * reconstruct ( int );
int    gateaddr    ( comp * );

/*
--------------------------------------------------------------------------------------------
main ();
Initialises the interface and waits for the user's inputs
--------------------------------------------------------------------------------------------
*/

void main ()
{
graphics();
R[21] = 2;
workspace(1,1,getmaxx()-1,getmaxy()-1,"Digital System Design !!!");
hidemouseptr();
winline(1,45,getmaxx()-1,45);
winline(1,65,getmaxx()-1,65);
winline(445,25,445,45);
setfillstyle(1,15);
bar(1,66,getmaxx()-1,getmaxy()-2);
setcolor(0);
rectangle(594,25,636,45);
bar(595,26,635,44);
outtextxy(455,28,"Default Fan In of gates:");
outtextxy(602,28,"2");
show("Digital System Design");
showmouseptr();

Button
	file        (20,35,0,"File","File Menu"),
	insert      (64,35,0,"Insert","Insert Menu"),
	option      (117,35,0,"Options","Option Menu"),
	close       (getmaxx()-12,13,1,"CLOSE","Exit"),
	NEW         (10,55,1,"NEW","New"),
	OPEN        (29,55,1,"OPEN","Open"),
	SAVE        (48,55,1,"SAVE","Save"),
	EXIT        (67,55,1,"CLOSE","Exit"),
	INSERT_GATE (86,55,1,"OR_GATE","Logic Gates"),
	FLIPFLOP    (105,55,1,"FLIPFLOP","Flip Flops"),
	COMPONENT   (124,55,1,"COMPONENT","Components"),
	IO          (143,55,1,"IO","Add I/Os"),
	WIRE        (162,55,1,"WIRE","Add Wire"),
	REFRESH     (181,55,0,"R","Refresh"),
	RUN         (200,55,1,"RUN","Run"),
	DC2         (219,55,1,"DC2","About"),
	DOWN        (626,35,1,"DOWN","Fan In");

memorycheck();
DSD ();

while(1)
	{
	getclick();
	if ( close.click() )      break;
	if ( file.click()  )      file_menu();
	if ( insert.click())      insert_menu();
	if ( option.click())      option_menu();
	if ( INSERT_GATE.click()) insert_gate();
	if ( DOWN.click()  )      fan_in();
	if ( EXIT.click()  )      break;
	if ( FLIPFLOP.click() )   insert_flip();
	if ( WIRE.click()  )      connect();
	if ( REFRESH.click() )    redraw();
	if ( DC2.click()   )      DSD ();
	if ( IO.click()    )      IO_click();
	if ( RUN.click()   )      run();
	if ( COMPONENT.click()  ) insert_comp();
	if ( NEW.click()   )      new_cir();
	if ( OPEN.click()  )      open_cir();
	if ( SAVE.click()  )      save_cir();
	for ( cp = baseaddr ; cp != NULL ; cp = cp->next )
		{
		cp->move();
		cp->properties(0);
		}
	}
closegraph();
}

/*
--------------------------------------------------------------------------------------------
void DSD ();
Shows the initial startup screen
--------------------------------------------------------------------------------------------
*/

void DSD ()
{
hidemouseptr();
workspace(getmaxx()/2-200,getmaxy()/2-150,getmaxx()/2+200,getmaxy()/2+200,"Digital System Design");
setfillstyle(1,0);
bar(getmaxx()/2-200,getmaxy()/2-126,getmaxx()/2+200,getmaxy()/2+200);
settextstyle(2,HORIZ_DIR,8);
setcolor(10);
outtextxy(getmaxx()/2-(textwidth("DIGITAL SYSTEM DESIGN")/2),getmaxy()/2-100,"DIGITAL SYSTEM DESIGN");
settextstyle(2,HORIZ_DIR,6);
setcolor(9);
outtextxy(getmaxx()/2-153,getmaxy()/2-60,"Created by Back Bench Boys");
settextstyle(2,HORIZ_DIR,4);
setcolor(15);
outtextxy(getmaxx()/2-153,getmaxy()/2-20,"Raja Manikandan R [ III year ECE ]");
outtextxy(getmaxx()/2-153,getmaxy()/2,"Rajiv Gogri [ III year ECE ]");
outtextxy(getmaxx()/2-153,getmaxy()/2+20,"Siva Prasad T G [ III year ECE ]");
setcolor(12);
outtextxy(getmaxx()/2-153,getmaxy()/2+60,"Version : 1");
outtextxy(getmaxx()/2-153,getmaxy()/2+80,"Release Date : 15 Jan 2005");
outtextxy(getmaxx()/2-153,getmaxy()/2+120,"Send your constructive criticism to rmnforever@gmail.com");
setcolor(14);
outtextxy(getmaxx()/2+20,getmaxy()/2+180,"Press any key to continue...");
showmouseptr();
getch();
redraw();
}

/*
--------------------------------------------------------------------------------------------
void imp_cir ();

Generates the ".asm" file for the given circuit and saves it under the given file name

Arguements :- NULL
Returns    :- NULL

--------------------------------------------------------------------------------------------
*/

void imp_cir ()
{
FILE *fp;
int i,ip_addr,j,op_addr,ipt = 0;
if ( get_name() == -1 ) return;
if ( strlen(ch[0]) == 0 )
	{
	msgbox("You must enter a file name to save the file");
	return;
	}
strcat(ch[0],".asm");
fp = fopen(ch[0],"w");
fprintf(fp,"; Name of the file :- %s ",ch[0]);
fprintf(fp,"\n; Written for 8051 based system");
fprintf(fp,"\n; Created using Digital System Design");
fprintf(fp,"\n; Authors :- Raja Manikandan, Rajiv Gogri, Siva Prasad");
fprintf(fp,"\nORG 1000h");
fprintf(fp,"\nAssemble:");
fprintf(fp,"\n\tlcall Input");
for ( cp = baseaddr ; cp != NULL ; cp = cp->next )
	{
	ip_addr = gateaddr(cp)+100;
	if ( cp->type  < 3 ) i = 0;
	if ( cp->type == 3 ) i = 1;
	if ( cp->type  > 10 && cp->type <  80 ) i = (cp->type)%10;
	if ( cp->type  > 80 && cp->type < 100 )
	if ( (cp->type)%10 < 5 ) i = 5;
	else                     i = 4;
	if ( cp->type > 100 && cp->type < 1000 )
		{
		i = ((cp->type)/10)%10;
		if ( i == 0 ) i = 11;
		}
	if ( cp->type < 3 )
		{
		fprintf(fp,"\n\n;Input Switches subroutine");
		fprintf(fp,"\n\tmov  dptr, #%dd",ipt);
		fprintf(fp,"\n\tmovx a, @dptr");
		fprintf(fp,"\n\tmov  dptr, #%dd",ip_addr+11);
		fprintf(fp,"\n\tmovx @dptr, a");
		ipt++;
		}
	for ( j = 0 ; j < i ; j++ )
		{
		op_addr = netlist(*(cp->ipt+j))+100;
		fprintf(fp,"\n\tmov  dptr, #%dd",op_addr);
		fprintf(fp,"\n\tmovx a, @dptr");
		fprintf(fp,"\n\tmov  dptr, #%dd",ip_addr+j);
		fprintf(fp,"\n\tmovx @dptr, a");
		}
	}
fprintf(fp,"\nSimulation:");
for ( cp = baseaddr ; cp != NULL ; cp = cp->next )
	{
	if  ( cp->type < 10 || cp->type > 100 ) continue;
	fprintf(fp,"\n\tlcall Refresh");
	fprintf(fp,"\n\tmov   dptr, #%dd",gateaddr(cp)+100);
	fprintf(fp,"\n\tlcall Load");
	if ( cp->type == 12 ) fprintf(fp,"\n\tlcall Or");
	if ( cp->type == 13 ) fprintf(fp,"\n\tlcall Or3");
	if ( cp->type == 14 ) fprintf(fp,"\n\tlcall Or4");
	if ( cp->type == 18 ) fprintf(fp,"\n\tlcall Or8");
	if ( cp->type == 22 ) fprintf(fp,"\n\tlcall Nor");
	if ( cp->type == 23 ) fprintf(fp,"\n\tlcall Nor3");
	if ( cp->type == 24 ) fprintf(fp,"\n\tlcall Nor4");
	if ( cp->type == 28 ) fprintf(fp,"\n\tlcall Nor8");
	if ( cp->type == 32 ) fprintf(fp,"\n\tlcall Xor");
	if ( cp->type == 33 ) fprintf(fp,"\n\tlcall Xor3");
	if ( cp->type == 34 ) fprintf(fp,"\n\tlcall Xor4");
	if ( cp->type == 38 ) fprintf(fp,"\n\tlcall Xor8");
	if ( cp->type == 42 ) fprintf(fp,"\n\tlcall Xnor");
	if ( cp->type == 43 ) fprintf(fp,"\n\tlcall Xnor3");
	if ( cp->type == 44 ) fprintf(fp,"\n\tlcall Xnor4");
	if ( cp->type == 48 ) fprintf(fp,"\n\tlcall Xnor8");
	if ( cp->type == 52 ) fprintf(fp,"\n\tlcall And");
	if ( cp->type == 53 ) fprintf(fp,"\n\tlcall And3");
	if ( cp->type == 54 ) fprintf(fp,"\n\tlcall And4");
	if ( cp->type == 58 ) fprintf(fp,"\n\tlcall And8");
	if ( cp->type == 62 ) fprintf(fp,"\n\tlcall Nand");
	if ( cp->type == 63 ) fprintf(fp,"\n\tlcall Nand3");
	if ( cp->type == 64 ) fprintf(fp,"\n\tlcall Nand4");
	if ( cp->type == 68 ) fprintf(fp,"\n\tlcall Nand8");
	if ( cp->type == 71 ) fprintf(fp,"\n\tlcall Not");
	if ( cp->type == 72 ) fprintf(fp,"\n\tlcall Buffer");
	if ( cp->type > 80 && cp->type < 85  ) fprintf(fp,"\n\tlcall Sr");
	if ( cp->type > 85 && cp->type < 90  ) fprintf(fp,"\n\tlcall D");
	if ( cp->type > 90 && cp->type < 95  ) fprintf(fp,"\n\tlcall Jk");
	if ( cp->type > 95 && cp->type < 100 ) fprintf(fp,"\n\tlcall T");
	fprintf(fp,"\n\tmov   dptr, #%dd",gateaddr(cp)+100);
	fprintf(fp,"\n\tlcall Store");
	}
ipt = 32;
fprintf(fp,"\n\n;Output LED subroutine");
for ( cp = baseaddr ; cp != NULL ; cp = cp->next )
	{
	if ( cp->type != 3 ) continue;
	ip_addr = gateaddr(cp);
	fprintf(fp,"\n\tmov  dptr, #%dd",ip_addr+100);
	fprintf(fp,"\n\tmovx a, @dptr");
	fprintf(fp,"\n\tmov  dptr, #%dd",ipt);
	fprintf(fp,"\n\tmovx @dptr, a");
	ipt++;
	}
fprintf(fp,"\n\tlcall Output");
fprintf(fp,"\n\n; Include the header files here ( RTI_opcodes.asm ) ");
fclose(fp);
}

/*
--------------------------------------------------------------------------------------------
int gateaddr ( comp *t );

Used to return the position of the component in the linked list

Arguements :-
	t - Address of the component

Returns :-
	Position of the component in the linked list

--------------------------------------------------------------------------------------------
*/

int gateaddr ( comp *t )
{
comp *y;
int i = 0;
for ( y = baseaddr ; y != NULL ; y = y->next, i = i + 22 )
if  ( y == t ) return(i);
return(-1);
}

void new_cir ()
{
for ( cp = baseaddr ; cp != NULL ; cp = cp->next ) delete cp;
redraw();
}

/*
--------------------------------------------------------------------------------------------
int gate_name ();

Used to get the name of a file from the user through a dialog box

Arguements :- NULL
Returns :-
	1 if the OK button is clicked
       -1 if the CLOSE button is clicked

--------------------------------------------------------------------------------------------
*/


int get_name ()
{
hidemouseptr();
workspace(getmaxx()/2-120,getmaxy()/2-70,getmaxx()/2+120,getmaxy()/2+20,"File name Dialog Box");
Button
	close  (getmaxx()/2+108,getmaxy()/2-58,1,"CLOSE","close"),
	ok     (getmaxx()/2,getmaxy()/2+5,0,"  OK  ","Ok");
Textbox
	name   (getmaxx()/2+70,getmaxy()/2-24);
setcolor(0);
outtextxy(getmaxx()/2-95,getmaxy()/2-31,"Enter the file name:");
showmouseptr();
while (1)
	{
	getclick();
	if ( close.click () ) { redraw(); return(-1); }
	if ( ok.click () )    { redraw(); return(1); }
	if ( name.click() )
	if ( strlen(name.z) != 0 ) strcpy(ch[0],name.z);
	}
}

/*
--------------------------------------------------------------------------------------------
void save_cir ();
Saves the circuit under the give name
Arguements :- NULL
Returns    :- NULL
--------------------------------------------------------------------------------------------
*/

void save_cir ()
{
int i = 0, k = 0;
FILE *fp;
if ( get_name() == -1 ) return;
if ( strlen(ch[0]) == 0 )
	{
	msgbox("You must enter a file name to save the file");
	return;
	}
strcat(ch[0],".cir");
fp = fopen(ch[0],"w");
fprintf(fp,"\n%d",number);
for ( cp = baseaddr ; cp != NULL ; cp = cp->next )
fprintf(fp,"\n%d\n%d\n%d",cp->type,cp->xx,cp->yy);
for ( cp = baseaddr ; cp != NULL ; cp = cp->next )
	{
	if ( cp->type  < 3 ) i = 0;
	if ( cp->type == 3 ) i = 1;
	if ( cp->type  > 10 && cp->type <  80 ) i = (cp->type)%10;
	if ( cp->type  > 80 && cp->type < 100 )
	if ( (cp->type)%10 < 5 ) i = 5;
	else                     i = 4;
	if ( cp->type > 100 && cp->type < 1000 )
		{
		i = ((cp->type)/10)%10;
		if ( i == 0 ) i = 11;
		}
	for ( k = 0 ; k < i ; k++ ) fprintf(fp,"\n%d",netlist(*(cp->ipt+k)));
	}
msgbox("File has been successfully saved");
fclose(fp);
}

/*
--------------------------------------------------------------------------------------------
void open_cir ();
Retrieves the circuit of the given name from the system
Arguements :- NULL
Returns    :- NULL
--------------------------------------------------------------------------------------------
*/

void open_cir ()
{
int i,k;
FILE *fp;
if ( get_name() == -1 ) return;
if ( strlen(ch[0]) == 0 )
	{
	msgbox("Invalid name.");
	return;
	}
strcat(ch[0],".cir");
fp = fopen(ch[0],"r");
if ( fp == NULL )
	{
	msgbox("Requested file doesnot exist.");
	return;
	}
fscanf(fp,"%d",&i);
new_cir();
for ( k = 0 ; k < i ; k++ )
	{
	cp = new comp;
	fscanf(fp,"%d%d%d",&cp->type,&cp->xx,&cp->yy);
	cp->change();
	if ( number == 0 ) baseaddr = cp;
	else curraddr->next = cp;
	curraddr = cp;
	cp->next = NULL;
	number++;
	}
for ( cp = baseaddr ; cp != NULL ; cp = cp->next )
	{
	if ( cp->type  < 3 ) i = 0;
	if ( cp->type == 3 ) i = 1;
	if ( cp->type  > 10 && cp->type <  80 ) i = (cp->type)%10;
	if ( cp->type  > 80 && cp->type < 100 )
	if ( (cp->type)%10 < 5 ) i = 5;
	else                     i = 4;
	if ( cp->type > 100 && cp->type < 1000 )
		{
		i = ((cp->type)/10)%10;
		if ( i == 0 ) i = 11;
		}
	int j;
	for ( k = 0 ; k < i ; k++ )
		{
		fscanf(fp,"%d",&j);
		*(cp->ipt+k) = reconstruct(j);
		if ( reconstruct(j) != NULL )
			{
			R[12] = k;
			comp *t_comp;
			t_comp = cp;
			destroy_line(t_comp,R[12]);
			create_line();
			}
		}
	}
redraw();
}

/*
--------------------------------------------------------------------------------------------
int netlist ( int * ptr );
USed to return the number of a particular input terminal
Arguements :- 
	ptr - Input terminal's address
Returns    :-
	The number of the corresponding input terminal memory location
--------------------------------------------------------------------------------------------
*/

int netlist ( int *ptr )
{
int l = 0, j = 0, k = 0;
comp *dp;
for ( dp = baseaddr ; dp != NULL ; dp = dp->next )
	{
	if ( dp->type  < 3 ) j = 3;
	if ( dp->type == 3 ) j = 0;
	if ( dp->type  > 10 && dp->type <  80 )  j = 1;
	if ( dp->type  > 80 && dp->type < 100 )  j = 3;
	if ( dp->type > 100 && dp->type < 1000 ) j = (dp->type)%10;
	for ( k = 0 ; k < j ; k++ )
	if ( ptr == dp->opt+k ) return(l+k+11);
	l = l + 22;
	}
return(-1);
}

int * reconstruct ( int i )
{
comp *dp;
int j = 0;
if ( i == -1 ) return(NULL);
for ( j = 0, dp = baseaddr ; j < i/22 ; j++, dp = dp->next );
R[11] = i%11;
op = dp;
return((dp->opt)+(i%11));
}

/*
--------------------------------------------------------------------------------------------
void insert_comp ();
Displays a dialog box from which the user can select the component to be inserted
Arguements :- NULL
Returns    :- NULL
--------------------------------------------------------------------------------------------
*/

void insert_comp ()
{
int i = -1,j = -1;
workspace(getmaxx()/2-100,getmaxy()/2-70,getmaxx()/2+100,getmaxy()/2+55,"Components window");
Button
	close  (getmaxx()/2+88,getmaxy()/2-58,1,"CLOSE","Close"),
	down1  (getmaxx()/2+76,getmaxy()/2-27,1,"DOWN","Class"),
	down2  (getmaxx()/2+76,getmaxy()/2+1,1,"DOWN","Type"),
	ok     (getmaxx()/2,getmaxy()/2+40,0,"  OK  ","Ok");
setcolor(0);
hidemouseptr();
outtextxy(getmaxx()/2-90,getmaxy()/2-32,"Class");
outtextxy(getmaxx()/2-90,getmaxy()/2- 4,"Type");
setfillstyle(1,15);
bar(getmaxx()/2-15,getmaxy()/2-9,getmaxx()/2+67,getmaxy()/2+11);
bar(getmaxx()/2-15,getmaxy()/2-37,getmaxx()/2+67,getmaxy()/2-17);
rectangle(getmaxx()/2-15,getmaxy()/2-9,getmaxx()/2+85,getmaxy()/2+11);
rectangle(getmaxx()/2-15,getmaxy()/2-37,getmaxx()/2+85,getmaxy()/2-17);
showmouseptr();
while (1)
	{
	getclick();
	if ( close.click () ) { redraw(); break; }
	if ( ok.click () )
		{
		if ( i == 1 )
			{
			if ( j == 1 ) { redraw(); create(131); break; }
			if ( j == 2 ) { redraw(); create(161); break; }
			if ( j == 3 ) { redraw(); create(101); break; }
			}
		if ( i == 2 )
			{
			if ( j == 1 ) { redraw(); create(242); break; }
			if ( j == 2 ) { redraw(); create(283); break; }
			if ( j == 3 ) { redraw(); create(243); break; }
			}
		if ( i == 3 )
			{
			if ( j == 1 ) { redraw(); create(344); break; }
			if ( j == 2 ) { redraw(); create(347); break; }
			}
		if ( i == 4 )
			{
			if ( j == 1 ) { redraw(); create(424); break; }
			if ( j == 2 ) { redraw(); create(438); break; }
			if ( j == 3 ) { redraw(); create(444); break; }
			}
		if ( i == 5 )
			{
			if ( j == 1 ) { redraw(); create(522); break; }
			if ( j == 2 ) { redraw(); create(534); break; }
			if ( j == 3 ) { redraw(); create(548); break; }
			}
		if ( i == 6 )
			{
			if ( j == 1 ) { redraw(); create(622); break; }
			if ( j == 2 ) { redraw(); create(632); break; }
			if ( j == 3 ) { redraw(); create(695); break; }
			if ( j == 4 ) { redraw(); create(696); break; }
			if ( j == 5 ) { redraw(); create(688); break; }
			if ( j == 6 ) { redraw(); create(683); break; }
			}
		if ( i == 7 )
			{
			if ( j == 1 ) { redraw(); create(720); break; }
			if ( j == 2 ) { redraw(); create(780); break; }
			if ( j == 3 ) { redraw(); create(750); break; }
			}
		if ( i == 8 )
			{
			if ( j == 1 ) { redraw(); create(821); break; }
			if ( j == 2 ) { redraw(); create(831); break; }
			if ( j == 3 ) { redraw(); create(841); break; }
			if ( j == 4 ) { redraw(); create(881); break; }
			}
		}
	if ( down1.click () )
		{
		R[0] = getmaxx()/2-15;
		R[1] = getmaxy()/2-17;
		R[2] = 8;
		R[3] = -1;
		strcpy(ch[0],"MUXs");
		strcpy(ch[1],"Encoders");
		strcpy(ch[2],"Code Conv");
		strcpy(ch[3],"Decoders");
		strcpy(ch[4],"DEMUXs");
		strcpy(ch[5],"Arithmetic");
		strcpy(ch[6],"Displays");
		strcpy(ch[7],"IO Expander");
		R[4] = i;
		i = menu();
		if ( i != -1 )
			{
			i = i/10;
			setfillstyle(1,15);
			hidemouseptr();
			bar(getmaxx()/2-15,getmaxy()/2-37,getmaxx()/2+67,getmaxy()/2-17);
			bar(getmaxx()/2-15,getmaxy()/2-9,getmaxx()/2+67,getmaxy()/2+11);
			rectangle(getmaxx()/2-15,getmaxy()/2-37,getmaxx()/2+85,getmaxy()/2-17);
			rectangle(getmaxx()/2-15,getmaxy()/2-9,getmaxx()/2+85,getmaxy()/2+11);
			outtextxy(getmaxx()/2-10,getmaxy()/2-32,ch[i-1]);
			showmouseptr();
			}
		else i = R[4];
		}
	if ( down2.click () )
		{
		R[0] = getmaxx()/2-15;
		R[1] = getmaxy()/2+11;
		R[3] = -1;
		if ( i != -1 )
			{
			if ( i == 1 )
				{
				strcpy(ch[0],"2 to 1 MUX");
				strcpy(ch[1],"4 to 1 MUX");
				strcpy(ch[2],"8 to 1 MUX");
				R[2] = 3;
				}
			if ( i == 2 )
				{
				strcpy(ch[0],"4 to 2 ENC");
				strcpy(ch[1],"8 to 3 ENC");
				strcpy(ch[2],"Priority ENC");
				R[2] = 3;
				}
			if ( i == 3 )
				{
				strcpy(ch[0],"Gray to Bin");
				strcpy(ch[1],"BCD to 7 Seg");
				R[2] = 2;
				}
			if ( i == 4 )
				{
				strcpy(ch[0],"2 to 4 DEC");
				strcpy(ch[1],"3 to 8 DEC");
				strcpy(ch[2],"Bin to Gray");
				R[2] = 3;
				}
			if ( i == 5 )
				{
				strcpy(ch[0],"1 to 2 DEMUX");
				strcpy(ch[1],"1 to 4 DEMUX");
				strcpy(ch[2],"1 to 8 DEMUX");
				R[2] = 3;
				}
			if ( i == 6 )
				{
				strcpy(ch[0],"Half Adder");
				strcpy(ch[1],"Full Adder");
				strcpy(ch[2],"4Bit Adder");
				strcpy(ch[3],"4Bit Add/Sub");
				strcpy(ch[4],"4Bit Mult");
				strcpy(ch[5],"4Bit Comp");
				R[2] = 6;
				}
			if ( i == 7 )
				{
				strcpy(ch[0],"LED");
				strcpy(ch[1],"7 Segment");
				strcpy(ch[2],"HEX Display");
				R[2] = 3;
				}
			if ( i == 8 )
				{
				strcpy(ch[0],"2 Input");
				strcpy(ch[1],"3 Input");
				strcpy(ch[2],"4 Input");
				strcpy(ch[3],"8 Input");
				R[2] = 4;
				}
			R[22] = j;
			j = menu();
			if ( j != -1 )
				{
				j = j/10;
				setfillstyle(1,15);
				setcolor(0);
				hidemouseptr();
				bar(getmaxx()/2-15,getmaxy()/2-9,getmaxx()/2+67,getmaxy()/2+11);
				rectangle(getmaxx()/2-15,getmaxy()/2-9,getmaxx()/2+85,getmaxy()/2+11);
				outtextxy(getmaxx()/2-10,getmaxy()/2-5,ch[j-1]);
				showmouseptr();
				}
			else j = R[22];
			}
		}
	}
}

/*
--------------------------------------------------------------------------------------------
void run ();
Shows the Simulation tool bar and waits for user's commands
Arguements :- NULL
Returns    :- NULL
--------------------------------------------------------------------------------------------
*/

void run ()
{
int i = 0,j;
picture *p;
screen("temp",1,1,44,230,66);
setfillstyle(1,7);
hidemouseptr();
bar(1,46,229,64);
winline(1,45,getmaxx()-1,45);
showmouseptr();
Button
	Run     (10,55,1,"RUN","Simulate"),
	runfor  (29,55,1,"RUNFOR","Run For"),
	flow    (48,55,1,"SEQ_FLOW","Sequential Flow"),
	wave    (67,55,1,"VIEWER","View Waveforms"),
	stop    (86,55,1,"CLOSE","Stop");
for ( cp = baseaddr ; cp != NULL ; cp = cp->next )
if  ( cp->type < 4 ) i++;
if ( i == 0 )
	{
	msgbox("No inputs or outputs !!! Stopping Simulation.");
	screen("temp",2,1,44,230,66);
	return;
	}
flow_type  = 0;
pic_number = 0;
pic_base   = NULL;
pic_curr   = NULL;
int l = i/MAXROWS + 1;
for ( j = 0 ; j <= (i-1)/MAXROWS ; j++ )
	{
	char no[3];
	strcpy(ch[0],"Picture");
	itoa(j,no,10);
	strcat(ch[0],no);
	int k;
	if ( l > 1 ) k = MAXROWS;
	else         k = i%MAXROWS;
	l--;
	p = new picture(ch[0],k,25);
	p->init(100,100,10,10);
	}
while (1)
	{
	if ( Run.click()    ) run_cir();
	if ( runfor.click() ) run_for();
	if ( flow.click()   )
	if ( flow_type == 1 ) { flow.change("SEQ_FLOW","Sequential Flow"); flow_type = 0; }
	else                  { flow.change("CON_FLOW","Concurrent Flow"); flow_type = 1; }
	if ( wave.click()   )
		{
		R[0] = 58;
		R[1] = 65;
		R[2] = pic_number;
		R[3] = -1;
		for ( i = 0, p = pic_base ; p != NULL ; i++, p = p->next ) strcpy(ch[i],p->name);
		j = menu();
		if ( j != -1 )
			{
			j = j/10;
			for ( i = 1, p = pic_base ; i < j ; i++, p = p->next );
			p->draw();
			}
		}
	if ( stop.click()   ) break;
	for ( cp = baseaddr ; cp != NULL ; cp = cp->next ) cp->properties(1);
	}
screen("temp",2,1,44,230,66);
}

/*
--------------------------------------------------------------------------------------------
void run_for ();
Allows the user to enter the number of cycles for which the circuit must be simulated
Arguements :- NULL
Returns    :- NULL
--------------------------------------------------------------------------------------------
*/

void run_for ()
{
hidemouseptr();
workspace(getmaxx()/2-100,getmaxy()/2-50,getmaxx()/2+100,getmaxy()/2+50,"Run For Dialog box");
outtextxy(getmaxx()/2-90,getmaxy()/2-10,"Run for");
Button
	close(getmaxx()/2+89,getmaxy()/2-38,1,"CLOSE","Close"),
	ok   (getmaxx()/2,getmaxy()/2+35,0," OK ","Ok");
Textbox
	runfor(getmaxx()/2+10,getmaxy()/2-5);
showmouseptr();

while (1)
	{
	if ( close.click() )  { redraw(); break; }
	if ( runfor.click() );
	if ( ok.click() )
		{
		int i;
		if ( atoi(runfor.z) )
			{
			redraw();
			for ( i = 0 ; i < atoi(runfor.z) ; i++ ) run_cir();
			break;
			}
		else msgbox("Invalid number of cycles entered");
		}
	}
}

/*
--------------------------------------------------------------------------------------------
void file_menu ();
Displays the contents of the FILE menu
Arguements :- NULL
Returns    :- NULL
--------------------------------------------------------------------------------------------
*/

void file_menu ()
{
int i;
R[0] = 2;
R[1] = 45;
R[2] = 4;
R[3] = -1;
strcpy(ch[0],"New");
strcpy(ch[1],"Open");
strcpy(ch[2],"Save");
strcpy(ch[3],"Exit");
i = menu();
if ( i == 10 ) new_cir();
if ( i == 20 ) open_cir();
if ( i == 30 ) save_cir();
if ( i == 40 ) exit(0);
}

/*
--------------------------------------------------------------------------------------------
void insert_menu ();
Displays the contents of the INSERT menu
Arguements :- NULL
Returns    :- NULL
--------------------------------------------------------------------------------------------
*/

void insert_menu ()
{
int i;
R[0]  = 40;
R[1]  = 45;
R[2]  = 6;
R[3]  = 0;
R[4]  = 8;
R[5]  = 1;
R[6]  = 3;
R[7]  = 2;
R[8]  = 3;
R[9]  = 3;
R[10] = 3;
R[11] = 4;
R[12] = 3;
strcpy(ch[0],"Gates");
strcpy(ch[1],"SR");
strcpy(ch[2],"D");
strcpy(ch[3],"JK");
strcpy(ch[4],"T");
strcpy(ch[5],"Components");
strcpy(ch[6],"Or");
strcpy(ch[7],"Nor");
strcpy(ch[8],"Exor");
strcpy(ch[9],"Exnor");
strcpy(ch[10],"And");
strcpy(ch[11],"Nand");
strcpy(ch[12],"Not");
strcpy(ch[13],"Buffer");
strcpy(ch[14],"Latch");
strcpy(ch[15],"Pos_Edge FF");
strcpy(ch[16],"Neg_Edge FF");
strcpy(ch[17],"Latch");
strcpy(ch[18],"Pos_Edge FF");
strcpy(ch[19],"Neg_Edge FF");
strcpy(ch[20],"Latch");
strcpy(ch[21],"Pos_Edge FF");
strcpy(ch[22],"Neg_Edge FF");
strcpy(ch[23],"Latch");
strcpy(ch[24],"Pos_Edge FF");
strcpy(ch[25],"Neg_Edge FF");
i = menu();
if ( i != -1 )
	{
	if ( i == 60 ) insert_comp();
	if ( i < 20 ) decode((i%10)*10);
	if ( i > 20 && i < 60 ) create((i-10)+75-(((i-10)/10)*5));
	}
}

/*
--------------------------------------------------------------------------------------------
void option_menu ();
Displays the contents of the OPTION menu
Arguements :- NULL
Returns    :- NULL
--------------------------------------------------------------------------------------------
*/

void option_menu ()
{
int i;
R[0] = 90;
R[1] = 45;
R[2] = 3;
R[3] = -1;
strcpy(ch[0],"Simulate");
strcpy(ch[1],"Implement");
strcpy(ch[2],"Refresh");
i = menu();
if ( i == 10 ) run();
if ( i == 20 ) imp_cir();
if ( i == 30 ) redraw();
}

/*
--------------------------------------------------------------------------------------------
void insert_gate ();
Displays the contents of the INSERT GATE menu
Arguements :- NULL
Returns    :- NULL
--------------------------------------------------------------------------------------------
*/

void insert_gate ()
{
int i;
R[0] = 77;
R[1] = 65;
R[2] = 8;
R[3] = -1;
strcpy(ch[0],"Or");
strcpy(ch[1],"Nor");
strcpy(ch[2],"Exor");
strcpy(ch[3],"Exnor");
strcpy(ch[4],"And");
strcpy(ch[5],"Nand");
strcpy(ch[6],"Not");
strcpy(ch[7],"Buffer");
i = menu();
if ( i != -1 ) decode(i);
}

/*
--------------------------------------------------------------------------------------------
void insert_flip ();
Displays the contents of the INSERT FLIP FLOP menu
Arguements :- NULL
Returns    :- NULL
--------------------------------------------------------------------------------------------
*/

void insert_flip ()
{
int i;
R[0]  = 96;
R[1]  = 65;
R[2]  = 4;
R[3]  = 0;
R[4]  = 3;
R[5]  = 1;
R[6]  = 3;
R[7]  = 2;
R[8]  = 3;
R[9]  = 3;
R[10] = 3;
strcpy(ch[0],"SR");
strcpy(ch[1],"D");
strcpy(ch[2],"JK");
strcpy(ch[3],"T");
strcpy(ch[4],"Latch");
strcpy(ch[5],"Pos_Edge FF");
strcpy(ch[6],"Neg_Edge FF");
strcpy(ch[7],"Latch");
strcpy(ch[8],"Pos_Edge FF");
strcpy(ch[9],"Neg_Edge FF");
strcpy(ch[10],"Latch");
strcpy(ch[11],"Pos_Edge FF");
strcpy(ch[12],"Neg_Edge FF");
strcpy(ch[13],"Latch");
strcpy(ch[14],"Pos_Edge FF");
strcpy(ch[15],"Neg_Edge FF");
i = menu();
if ( i != -1 ) create(i+75-((i/10)*5));
}

/*
--------------------------------------------------------------------------------------------
void IO_click ();
Displays the contents of the IO click menu
Arguements :- NULL
Returns    :- NULL
--------------------------------------------------------------------------------------------
*/

void IO_click ()
{
int i;
R[0] = 134;
R[1] = 65;
R[2] = 2;
R[3] = -1;
strcpy(ch[0],"Input");
strcpy(ch[1],"Output");
i = menu();
if ( i == 10 ) create(1);
if ( i == 20 ) create(3);
}

/*
--------------------------------------------------------------------------------------------
void fan_in ();
Displays the contents of the FAN IN menu
Arguements :- NULL
Returns    :- NULL
--------------------------------------------------------------------------------------------
*/

void fan_in ()
{
int i;
R[0] = 560;
R[1] = 45;
R[2] = 4;
R[3] = -1;
strcpy(ch[0],"2 Inputs");
strcpy(ch[1],"3 Inputs");
strcpy(ch[2],"4 Inputs");
strcpy(ch[3],"8 Inputs");
i = menu();
if ( i != -1 )
	{
	setfillstyle(1,15);
	hidemouseptr();
	bar(595,26,615,44);
	if ( i == 10 )  { R[21] = 2; outtextxy(602,28,"2"); }
	if ( i == 20 )  { R[21] = 3; outtextxy(602,28,"3"); }
	if ( i == 30 )  { R[21] = 4; outtextxy(602,28,"4"); }
	if ( i == 40 )  { R[21] = 8; outtextxy(602,28,"8"); }
	showmouseptr();
	}
}

void connect ()
{
changecursor(cursor[1],0);
showmouseptr();
restrictmouseptr(10,35,getmaxx()-10,getmaxy()-15);
show("Click on the input terminal to make connections, Right click to return");
while (1)
	{
	getclick();
	if ( (button&2) == 2 ) break;
	for ( cp = baseaddr ; cp != NULL ; cp = cp->next ) cp->input();
	}
changecursor(cursor[0],0);
showmouseptr();
restrictmouseptr(0,0,getmaxx(),getmaxy());
}