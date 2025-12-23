/*
--------------------------------------------------------------------------------------------
File Name   :-  Dc2_2.cpp
Authors     :-  Raja Manikandan, R
	        Rajiv Gogri
		Siva Prasad, T.G.
File Information :-
		Contains the simulation routines of all components created
--------------------------------------------------------------------------------------------
*/

int  logic_inv    ( int );
int  logic_or     ( int, int );
int  logic_and    ( int, int );
int  logic_exor   ( int, int );
int  logic_exor3  ( int, int, int );
int  logic_exor4  ( int, int, int, int );
int  logic_exor8  ( int, int, int, int, int, int, int, int );
int  logic_or3    ( int, int, int );
int  logic_and3   ( int, int, int );
int  logic_or4    ( int, int, int, int );
int  logic_and4   ( int, int, int, int );
int  logic_or8    ( int, int, int, int, int, int, int, int );
int  logic_and8   ( int, int, int, int, int, int, int, int );
int  logic_sr     ( int, int, int, int, int, int );
int  logic_jk     ( int, int, int, int, int, int );
int  logic_d      ( int, int, int, int, int );
int  logic_t      ( int, int, int, int, int );
int  bin2dec      ( int, int, int, int );
void adder        ( int, int, int );
void adder_4bit   ( int, int, int, int, int, int, int, int, int );
void add_sub_4bit ( int, int, int, int, int, int, int, int, int );
void mult_4bit    ( int, int, int, int, int, int, int, int );
void comp_4bit    ( int, int, int, int, int, int, int, int );
void prior_enc    ( int, int, int, int );
void encoder      ( int );
void decoder      ( int );
void mux          ( int );
void demux        ( int, int, int );
void dec2bin      ( int );
void bcdto7seg    ( int, int, int, int );
void bintogray    ( int, int, int, int );
void graytobin    ( int, int, int, int );
void pullup       ( int );

int flow_type = 0;

/*
--------------------------------------------------------------------------------------------
run_cir ();
Used to run the circuit once and display the outputs
Arguement :- NULL
Returns   :- NULL
--------------------------------------------------------------------------------------------
*/

void run_cir ()
{
comp *cp;
FILE *fp;
int i,j,k;
fp = fopen("run_cir.dat","w");
for ( cp = baseaddr ; cp != NULL ; cp = cp->next )
	{
	if ( cp->type <  3 ) i = 0; else
	if ( cp->type == 3 ) i = 1; else
	if ( cp->type  > 10 && cp->type < 80 ) { i = cp->type%10; j = 1; } else
	if ( cp->type > 80 && cp->type < 100 )
		{
		if ( cp->type%10 < 5 ) i = 5; else i = 4;
		j = 2;
		}
	if ( cp->type > 100 && cp->type < 1000 )
		{
		i = ((cp->type)/10)%10;
		if ( i == 0 ) i = 11;
		j = (cp->type)%10;
		}
	for ( k = 0 ; k < i ; k++ )
	if ( *(cp->ipt+k) == NULL ) fprintf(fp,"%d ",6);
	else                        fprintf(fp,"%d ", **(cp->ipt+k));
}
fclose(fp);
fp = fopen("run_cir.dat","r");
for ( cp = baseaddr ; cp != NULL ; cp = cp->next )
	{
	if ( cp->type  < 3 ) i = 0;
	if ( cp->type == 3 ) i = 1;
	if ( cp->type > 10 && cp->type < 80 ) { i = cp->type%10; j = 1; }
	if ( cp->type > 80 && cp->type < 100 )
		{
		if ( cp->type%10 < 5 ) i = 5; else i = 4;
		j = 2;
		}
	if ( cp->type > 100 && cp->type < 1000 )
		{
		i = ((cp->type)/10)%10;
		if ( i == 0 ) i = 11;
		j = (cp->type)%10;
		}
	if ( flow_type == 0 ) for ( k = 0 ; k < i ; k++ ) fscanf(fp,"%d",R+k);
	if ( flow_type == 1 ) for ( k = 0 ; k < i ; k++ ) R[k] = **(cp->ipt+k);
	if ( cp->type == 2 )
		{
		if ( cp->opt[1] == cp->opt[2] )
			{
			cp->opt[2] = 0;
			cp->opt[0] = logic_inv(cp->opt[0]);
			}
		else cp->opt[2]++;
		}
	if ( cp->type > 10 && cp->type < 80 )
		{
		if ( cp->type > 10 && cp->type < 30 )
			{
			k = logic_or(R[0],R[1]);
			if ( cp->type%10 > 2 ) k = logic_or(k,R[2]);
			if ( cp->type%10 > 3 ) k = logic_or(k,R[3]);
			if ( cp->type%10 > 4 )
				{
				k = logic_or(k,R[4]);
				k = logic_or(k,R[5]);
				k = logic_or(k,R[6]);
				k = logic_or(k,R[7]);
				}
			if ( cp->type/10 == 2 ) k = logic_inv(k);
			}
	if ( cp->type > 50 && cp->type < 70 )
		{
		k = logic_and(R[0],R[1]);
		if ( cp->type%10 > 2 ) k = logic_and(k,R[2]);
		if ( cp->type%10 > 3 ) k = logic_and(k,R[3]);
		if ( cp->type%10 > 4 )
			{
			k = logic_and(k,R[4]);
			k = logic_and(k,R[5]);
			k = logic_and(k,R[6]);	
			k = logic_and(k,R[7]);
			}
		if ( cp->type/10 == 6 ) k = logic_inv(k);
		}
	if ( cp->type > 30 && cp->type < 50 )
		{
		k = logic_exor(R[0],R[1]);
		if ( cp->type%10 > 2 ) k = logic_exor(k,R[2]);
		if ( cp->type%10 > 3 ) k = logic_exor(k,R[3]);
		if ( cp->type%10 > 4 )
			{
			k = logic_exor(k,R[4]);
			k = logic_exor(k,R[5]);
			k = logic_exor(k,R[6]);
			k = logic_exor(k,R[7]);
			}
		if ( cp->type/10 == 4 ) k = logic_inv(cp->opt[0]);
		}
	if ( cp->type == 71 ) k = logic_inv(R[0]);
	if ( cp->type == 72 )
		{
		if ( R[1] == 1 ) k = R[0];
		else             k = 6;
		}
	cp->opt[0] = k;
	}
if ( cp->type > 80 && cp->type < 100 )
	{
	if ( cp->type == 81 ) k = logic_sr(R[0],R[1],R[2],R[3],R[4],cp->opt[0]);
	if ( cp->type == 82 ) cp->logic_edge_sr(R[0],R[1],R[2],R[3],R[4]);
	if ( cp->type == 83 ) cp->logic_edge_sr(R[0],R[1],logic_inv(R[2]),R[3],R[4]);
	if ( cp->type == 86 ) k = logic_d(R[0],R[1],R[2],R[3],cp->opt[0]);
	if ( cp->type == 87 ) cp->logic_edge_d(R[0],R[1],R[2],R[3]);
	if ( cp->type == 88 ) cp->logic_edge_d(R[0],R[1],logic_inv(R[2]),R[3]);
	if ( cp->type == 91 ) k = logic_jk(R[0],R[1],R[2],R[3],R[4],cp->opt[0]);
	if ( cp->type == 92 ) cp->logic_edge_jk(R[0],R[1],R[2],R[3],R[4]);
	if ( cp->type == 93 ) cp->logic_edge_jk(R[0],R[1],logic_inv(R[2]),R[3],R[4]);
	if ( cp->type == 96 ) k = logic_t(R[0],R[1],R[2],R[3],cp->opt[0]);
	if ( cp->type == 97 ) cp->logic_edge_t(R[0],R[1],R[2],R[3]);
	if ( cp->type == 98 ) cp->logic_edge_t(R[0],R[1],logic_inv(R[2]),R[3]);
	if ( cp->type%5 == 1 )
		{
		cp->opt[0] = k;
		cp->opt[1] = logic_inv(cp->opt[0]);
		}
	}
if ( cp->type > 100 && cp->type < 1000 )
	{
	if ( cp->type == 622 ) adder(R[0],R[1],0);
	if ( cp->type == 632 ) adder(R[0],R[1],R[2]);
	if ( cp->type == 695 ) adder_4bit(R[0],R[1],R[2],R[3],R[4],R[5],R[6],R[7],R[8]);
	if ( cp->type == 696 ) add_sub_4bit(R[0],R[1],R[2],R[3],R[4],R[5],R[6],R[7],R[8]);
	if ( cp->type == 688 ) mult_4bit(R[0],R[1],R[2],R[3],R[4],R[5],R[6],R[7]);
	if ( cp->type == 683 ) comp_4bit(R[0],R[1],R[2],R[3],R[4],R[5],R[6],R[7]);
	if ( cp->type == 242 ) encoder(4);
	if ( cp->type == 283 ) encoder(8);
	if ( cp->type == 243 ) prior_enc(R[0],R[1],R[2],R[3]);
	if ( cp->type == 424 ) decoder(4);
	if ( cp->type == 438 ) decoder(8);
	if ( cp->type == 131 ) mux(2);
	if ( cp->type == 161 ) mux(4);
	if ( cp->type == 101 ) mux(8);
	if ( cp->type == 522 ) demux(R[1],0,0);
	if ( cp->type == 534 ) demux(R[1],R[2],0);
	if ( cp->type == 548 ) demux(R[1],R[2],R[3]);
	if ( cp->type == 347 ) bcdto7seg(R[0],R[1],R[2],R[3]);
	if ( cp->type == 344 ) graytobin(R[0],R[1],R[2],R[3]);
	if ( cp->type == 444 ) bintogray(R[0],R[1],R[2],R[3]);
	if ( cp->type  > 700 && cp->type < 800 ) cp->draw();
	if ( cp->type == 821 ) pullup(2);
	if ( cp->type == 831 ) pullup(3);
	if ( cp->type == 841 ) pullup(4);	
	if ( cp->type == 881 ) pullup(8);
	for ( k = 0 ; k < j ; k++ ) cp->opt[k] = R[k];
	}
}
fclose(fp);
picture *p;
p = pic_base;
k = 0;
for ( cp = baseaddr ; cp != NULL ; cp = cp->next )
if  ( cp->type < 4 )
	{
	cp->draw();
	if ( k == MAXROWS )  { p = p->next; k = 0; }
	if ( cp->type == 3 ) p->update(1,*(cp->ipt[0]));
	else                 p->update(1,cp->opt[0]);
	k++;
	}
}


/*
--------------------------------------------------------------------------------------------
int logic_or ( int i, int j );

Performs logical OR between the two inputs and returns the result

Arguement :- 
	i - Input 1
	j - Input 2

----------------------------------------
Returns         Input1          Input2
----------------------------------------
0		0		0
1		1		0
1		0		1
1		1		1
----------------------------------------

Symbol :- '+'
--------------------------------------------------------------------------------------------
*/


int logic_or ( int i, int j )
{
if ( i == 1 || j == 1 ) return(1);
if ( i == 0 && j == 0 ) return(0);
return(2);
}


/*
--------------------------------------------------------------------------------------------
int logic_and ( int i, int j );

Performs logical AND between the two inputs and returns the result

Arguement :- 
	i - Input 1
	j - Input 2

----------------------------------------
Returns         Input1          Input2
----------------------------------------
0		0		0
0		1		0
0		0		1
1		1		1
----------------------------------------

Symbol :- '.'
--------------------------------------------------------------------------------------------
*/


int logic_and ( int i, int j )
{
if ( i == 0 || j == 0 ) return(0);
if ( i == 1 && j == 1 ) return(1);
return(2);
}


/*
--------------------------------------------------------------------------------------------
int logic_inv ( int i );

Performs logical NOT of the input and returns the result

Arguement :- 
	i - Input

----------------------------------------	
Returns         Input
----------------------------------------
0		1	
1		0
----------------------------------------

Symbol :- '`'
--------------------------------------------------------------------------------------------
*/


int logic_inv ( int i )
{
if ( i == 0 ) return(1);
if ( i == 1 ) return(0);
return(2);
}


/*
--------------------------------------------------------------------------------------------
int logic_exor ( int i, int j );

Performs logical EXOR between the two inputs and returns the result

Arguement :- 
	i - Input 1
	j - Input 2

----------------------------------------
Returns         Input1          Input2
----------------------------------------
0		0		0
1		1		0
1		0		1
0		1		1
----------------------------------------

Symbol :- '^'
--------------------------------------------------------------------------------------------
*/


int logic_exor ( int i, int j )
{
if ( ( i != 1 && i != 0 ) || ( j != 1 && j != 0 ) ) return(2);
if ( i == j ) return(0);
else          return(1);
}


/*
--------------------------------------------------------------------------------------------
int logic_exor3 ( int i, int j, int k );

Performs logical EXOR between the three inputs and returns the result

Arguement :- 
	i - Input 1
	j - Input 2
	k - Input 3

Returns :- ( i ^ j ^ k )

--------------------------------------------------------------------------------------------
*/


int logic_exor3 ( int i, int j, int k )
{
i = logic_exor(i,j);
i = logic_exor(i,k);
return(i);
}


/*
--------------------------------------------------------------------------------------------
int logic_exor4 ( int i, int j, int k, int l );

Performs logical EXOR between the four inputs and returns the result

Arguement :- 
	i - Input 1
	j - Input 2
	k - Input 3
	l - Input 4
	
Returns :- ( i ^ j ^ k ^ l )

--------------------------------------------------------------------------------------------
*/


int logic_exor4 ( int i, int j, int k, int l )
{
i = logic_exor(i,j);
i = logic_exor(i,k);
i = logic_exor(i,l);
return(i);
}


/*
--------------------------------------------------------------------------------------------
int logic_exor8 ( int i, int j, int k, int l, int m, int n, int o, int p );

Performs logical EXOR between the 8 inputs and returns the result

Arguement :- 
	i - Input 1
	j - Input 2
	k - Input 3
	l - Input 4
	m - Input 5
	n - Input 6
	o - Input 7
	p - Input 8

Returns :- ( i ^ j ^ k ^ l ^ m ^ n ^ o ^ p )

--------------------------------------------------------------------------------------------
*/


int logic_exor8 ( int i, int j, int k, int l, int m, int n, int o, int p )
{
if ( ( i != 1 && i != 0 ) || ( j != 1 && j != 0 ) || ( k != 0 && k != 1 ) || ( l != 0 && l != 1 ) )
if ( ( p != 1 && p != 0 ) || ( m != 1 && m != 0 ) || ( n != 0 && n != 1 ) || ( o != 0 && o != 1 ) )
return(2);
if ( i == j && i == k && i == l && i == m && i == n && i == o && i == p )
return(0);
else return(1);
}


/*
--------------------------------------------------------------------------------------------
int logic_or3 ( int i, int j, int k );

Performs logical OR between the two inputs and returns the result

Arguement :- 
	i - Input 1
	j - Input 2
	k - Input 3

Returns :- ( i + j + k )

--------------------------------------------------------------------------------------------
*/


int logic_or3 ( int i, int j, int k )
{
i = logic_or(i,j);
i = logic_or(i,k);
return(i);
}


/*
--------------------------------------------------------------------------------------------
int logic_or4 ( int i, int j, int k, int l );

Performs logical OR between the four inputs and returns the result

Arguement :- 
	i - Input 1
	j - Input 2
	k - Input 3
	l - Input 4
	
Returns :- ( i + j + k + l )

--------------------------------------------------------------------------------------------
*/


int logic_or4 ( int i, int j, int k, int l )
{
i = logic_or(i,j);
i = logic_or(i,k);
i = logic_or(i,l);
return(i);
}


/*
--------------------------------------------------------------------------------------------
int logic_or8 ( int i, int j, int k, int l, int m, int n, int o, int p );

Performs logical Or between the 8 inputs and returns the result

Arguement :- 
	i - Input 1
	j - Input 2
	k - Input 3
	l - Input 4
	m - Input 5
	n - Input 6
	o - Input 7
	p - Input 8

Returns :- ( i + j + k + l + m + n + o + p )

--------------------------------------------------------------------------------------------
*/


int logic_or8 ( int i, int j, int k, int l, int m, int n, int o, int p )
{
i = logic_or(i,j);
i = logic_or(i,k);
i = logic_or(i,l);
i = logic_or(i,m);
i = logic_or(i,n);
i = logic_or(i,o);
i = logic_or(i,p);
return(i);
}


/*
--------------------------------------------------------------------------------------------
int logic_and3 ( int i, int j, int k );

Performs logical AND between the three inputs and returns the result

Arguement :- 
	i - Input 1
	j - Input 2
	k - Input 3

Returns :- ( i . j . k )

--------------------------------------------------------------------------------------------
*/


int logic_and3 ( int i, int j, int k )
{
i = logic_and(i,j);
i = logic_and(i,k);
return(i);
}


/*
--------------------------------------------------------------------------------------------
int logic_and4 ( int i, int j, int k, int l );

Performs logical AND between the four inputs and returns the result

Arguement :- 
	i - Input 1
	j - Input 2
	k - Input 3
	l - Input 4
	
Returns :- ( i . j . k . l )

--------------------------------------------------------------------------------------------
*/


int logic_and4 ( int i, int j, int k, int l )
{
i = logic_and(i,j);
i = logic_and(i,k);
i = logic_and(i,l);
return(i);
}


/*
--------------------------------------------------------------------------------------------
int logic_and8 ( int i, int j, int k, int l, int m, int n, int o, int p );

Performs logical AND between the 8 inputs and returns the result

Arguement :- 
	i - Input 1
	j - Input 2
	k - Input 3
	l - Input 4
	m - Input 5
	n - Input 6
	o - Input 7
	p - Input 8

Returns :- ( i . j . k . l . m . n . o . p )

--------------------------------------------------------------------------------------------
*/


int logic_and8 ( int i, int j, int k, int l, int m, int n, int o, int p )
{
i = logic_and(i,j);
i = logic_and(i,k);
i = logic_and(i,l);
i = logic_and(i,m);
i = logic_and(i,n);
i = logic_and(i,o);
i = logic_and(i,p);
return(i);
}


/*
--------------------------------------------------------------------------------------------
int logic_sr ( int S, int R, int C, int s, int r, int q )

Calculates the q output when the inputs S, R, C, s, r are given for a Rs flipflop

Arguement :- 
	S - Asynchronous Set
	R - Asynchronous Reset
	C - Clock Input
	s - 'S' input
	r - 'R' input
	q - Current state of the flip flop
	
Returns :-
	The value of 'q' based on the inputs
--------------------------------------------------------------------------------------------
*/


int logic_sr ( int S, int R, int C, int s, int r, int q )
{
if ( S == 0 ) return(1);
if ( R == 0 ) return(0);
if ( C == 1 )
	{
	if ( s == 1 && r == 1 ) return(2);
	if ( s == 1 ) return(1);
	if ( r == 1 ) return(0);
	}
return(q);
}


/*
--------------------------------------------------------------------------------------------
int logic_jk ( int S, int R, int C, int j, int k, int q )

Calculates the q output when the inputs S, R, C, j, k are given for a JK flipflop

Arguement :- 
	S - Asynchronous Set
	R - Asynchronous Reset
	C - Clock Input
	j - 'J' input
	k - 'K' input
	q - Current state of the flip flop
	
Returns :-
	The value of 'q' based on the inputs
--------------------------------------------------------------------------------------------
*/


int logic_jk ( int S, int R, int C, int j, int k, int q )
{
if ( S == 0 ) return(1);
if ( R == 0 ) return(0);
if ( C == 1 )
	{
	if ( j == 1 && k == 1 )
		{
		if ( q == 1 ) return(0);
		if ( q == 0 ) return(1);
		return(2);
		}
	if ( j == 1 ) return(1);
	if ( k == 1 ) return(0);
	}
return(q);
}


/*
--------------------------------------------------------------------------------------------
int logic_d ( int S, int R, int C, int d, int q )

Calculates the q output when the inputs S, R, C, d are given for a D flipflop

Arguement :- 
	S - Asynchronous Set
	R - Asynchronous Reset
	C - Clock Input
	d - 'D' input
	q - Current state of the flip flop
	
Returns :-
	The value of 'q' based on the inputs
--------------------------------------------------------------------------------------------
*/


int logic_d ( int S, int R, int C, int d, int q )
{
return(logic_sr(S,R,C,d,logic_inv(d),q));
}


/*
--------------------------------------------------------------------------------------------
int logic_t ( int S, int R, int C, int t, int q )

Calculates the q output when the inputs S, R, C, d are given for a T flipflop

Arguement :- 
	S - Asynchronous Set
	R - Asynchronous Reset
	C - Clock Input
	t - 'T' input
	q - Current state of the flip flop
	
Returns :-
	The value of 'q' based on the inputs
--------------------------------------------------------------------------------------------
*/


int logic_t ( int S, int R, int C, int t, int q )
{
return(logic_jk(S,R,C,t,t,q));
}


/*
--------------------------------------------------------------------------------------------
int logic_sr ( int S, int R, int C, int s, int r )

Calculates the q output when the inputs S, R, C, s, r are given for a RS edge triggerd flipflop

Arguement :- 
	S - Asynchronous Set
	R - Asynchronous Reset
	C - Clock Input
	s - 'S' input
	r - 'R' input
	
Returns :- NULL
--------------------------------------------------------------------------------------------
*/


void comp::logic_edge_sr ( int S, int R, int C, int s, int r )
{
if ( S == 0 ) { opt[0] = 1; opt[1] = 0; }
if ( R == 0 ) { opt[0] = 0; opt[1] = 1; }
if ( C == 0 ) { opt[2] = 0; return; }
if ( C == 1 && opt[2] == 0 )
	{
	opt[0] = logic_sr(S,R,C,s,r,opt[0]);
	opt[1] = logic_inv(opt[0]);
	opt[2] = 1;
	}
}


/*
--------------------------------------------------------------------------------------------
int logic_jk ( int S, int R, int C, int j, int k )

Calculates the q output when the inputs S, R, C, j, k are given for a JK edge triggerd flipflop

Arguement :- 
	S - Asynchronous Set
	R - Asynchronous Reset
	C - Clock Input
	j - 'J' input
	k - 'K' input
	
Returns :- NULL
--------------------------------------------------------------------------------------------
*/


void comp::logic_edge_jk ( int S, int R, int C, int j, int k )
{
if ( S == 0 ) { opt[0] = 1; opt[1] = 0; }
if ( R == 0 ) { opt[0] = 0; opt[1] = 1; }
if ( C == 0 ) { opt[2] = 0; return; }
if ( C == 1 && opt[2] == 0 )
	{
	opt[0] = logic_jk(S,R,C,j,k,opt[0]);
	opt[1] = logic_inv(opt[0]);
	opt[2] = 1;
	}
}


/*
--------------------------------------------------------------------------------------------
int logic_d ( int S, int R, int C, int d )

Calculates the q output when the inputs S, R, C, d are given for a D edge triggerd flipflop

Arguement :- 
	S - Asynchronous Set
	R - Asynchronous Reset
	C - Clock Input
	d - 'D' input
	
Returns :- NULL
--------------------------------------------------------------------------------------------
*/


void comp::logic_edge_d ( int S, int R, int C, int d )
{
if ( S == 0 ) { opt[0] = 1; opt[1] = 0; }
if ( R == 0 ) { opt[0] = 0; opt[1] = 1; }
if ( C == 0 ) { opt[2] = 0; return; }
if ( C == 1 && opt[2] == 0 )
	{
	opt[0] = logic_sr(S,R,C,d,logic_inv(d),opt[0]);
	opt[1] = logic_inv(opt[0]);
	opt[2] = 1;
	}
}


/*
--------------------------------------------------------------------------------------------
int logic_t ( int S, int R, int C, int t )

Calculates the q output when the inputs S, R, C, t are given for a T edge triggerd flipflop

Arguement :- 
	S - Asynchronous Set
	R - Asynchronous Reset
	C - Clock Input
	t - 'T' input
	
Returns :- NULL
--------------------------------------------------------------------------------------------
*/


void comp::logic_edge_t ( int S, int R, int C, int t )
{
if ( S == 0 ) { opt[0] = 1; opt[1] = 0; }
if ( R == 0 ) { opt[0] = 0; opt[1] = 1; }
if ( C == 0 ) { opt[2] = 0; return; }
if ( C == 1 && opt[2] == 0 )
	{
	opt[0] = logic_jk(S,R,C,t,t,opt[0]);
	opt[1] = logic_inv(opt[0]);
	opt[2] = 1;
	}
}


/*
--------------------------------------------------------------------------------------------
void adder ( int x, int y, int z )

Performs binary addition between x and y with z as Carry input

Arguement :- 
	x - Input 1
	y - Input 2
	z - carry in

Returns :- NULL
--------------------------------------------------------------------------------------------
*/


void adder ( int x, int y, int z )
{
R[1] = logic_or(y,z);
R[1] = logic_and(x,R[1]);
R[0] = logic_and(y,z);
R[1] = logic_or(R[1],R[0]);
R[0] = logic_exor3(x,y,z);
}


/*
--------------------------------------------------------------------------------------------
void adder_4bit ( int a0, int a1, int a2, int a3, int b0, int b1, int b2, int b3, int c )

Performs binary addition between "a0a1a2a3" and "b0b1b2b3" with c as carry input

Arguement :- 
	a0a1a2a3 - A 4 bit number
	b0b1b2b3 - A 4 bit number

Returns :- NULL
--------------------------------------------------------------------------------------------
*/


void adder_4bit ( int a0, int a1, int a2, int a3, int b0, int b1, int b2, int b3, int c )
{
adder(a0,b0,c);
R[5] = R[0];
adder(a1,b1,R[1]);
R[6] = R[0];
adder(a2,b2,R[1]);
R[2] = R[0];
R[7] = R[1];
adder(a3,b3,R[1]);
R[3] = R[0];
R[4] = R[1];
R[0] = R[5];
R[1] = R[6];
R[5] = logic_exor(R[4],R[7]);
}

/*
--------------------------------------------------------------------------------------------
void add_sub_4bit ( int a0, int a1, int a2, int a3, int b0, int b1, int b2, int b3, int c )

Performs binary addition or binary subtraction between "a0a1a2a3" and "b0b1b2b3" based on the value of c

--------------------------
c       Action performed 
--------------------------
0	Addition
1	Subtraction
--------------------------

Arguement :- 
	a0a1a2a3 - A 4 bit number
	b0b1b2b3 - A 4 bit number

Returns :- NULL
--------------------------------------------------------------------------------------------
*/


void add_sub_4bit ( int a0, int a1, int a2, int a3, int b0, int b1, int b2, int b3, int c )
{
b0 = logic_exor(b0,c);
b1 = logic_exor(b1,c);
b2 = logic_exor(b2,c);
b3 = logic_exor(b3,c);
adder_4bit(a0,a1,a2,a3,b0,b1,b2,b3,c);
}


/*
--------------------------------------------------------------------------------------------
void mult_4bit ( int a0, int a1, int a2, int a3, int b0, int b1, int b2, int b3 )

Performs binary multiplication between "a0a1a2a3" and "b0b1b2b3"

Arguement :- 
	a0a1a2a3 - A 4 bit number
	b0b1b2b3 - A 4 bit number

Returns :- NULL
--------------------------------------------------------------------------------------------
*/


void mult_4bit ( int a0, int a1, int a2, int a3, int b0, int b1, int b2, int b3 )
{
R[0] = bin2dec(a0,a1,a2,a3) * bin2dec(b0,b1,b2,b3);
dec2bin(R[0]);
}


/*
--------------------------------------------------------------------------------------------
void comp_4bit ( int a0, int a1, int a2, int a3, int b0, int b1, int b2, int b3 )

Compares the magnitudes of "a0a1a2a3" and "b0b1b2b3"

Arguement :- 
	a0a1a2a3 - A 4 bit number
	b0b1b2b3 - A 4 bit number

Returns :- NULL
--------------------------------------------------------------------------------------------
*/


void comp_4bit ( int a0, int a1, int a2, int a3, int b0, int b1, int b2, int b3 )
{
if ( bin2dec(a0,a1,a2,a3) == bin2dec(b0,b1,b2,b3) ) { R[0] = 1; R[1] = 0; R[2] = 0; return; }
if ( bin2dec(a0,a1,a2,a3)  > bin2dec(b0,b1,b2,b3) ) { R[0] = 0; R[1] = 0; R[2] = 0; return; }
if ( bin2dec(a0,a1,a2,a3)  < bin2dec(b0,b1,b2,b3) ) { R[0] = 0; R[1] = 0; R[2] = 1; return; }
}


/*
--------------------------------------------------------------------------------------------
void encoder ( int ipt_size )

Encodes the given size of bits

Arguement :- 
	ipt_size - The number of bits to be encoded
Returns :- NULL
--------------------------------------------------------------------------------------------
*/


void encoder ( int ipt_size )
{
for ( R[9] = 0 ; R[9] < ipt_size ; R[9]++ )
if  ( R[R[9]] == 1 ) { dec2bin(R[9]); return; }
}


/*
--------------------------------------------------------------------------------------------
void decoder ( int opt_size )

Decodes the given size of bits

Arguement :- 
	opt_size - The number of bits to be decoded
Returns :- NULL
--------------------------------------------------------------------------------------------
*/


void decoder ( int opt_size )
{
if ( opt_size == 4 ) R[2] = 0;
R[9] = bin2dec(R[0],R[1],R[2],0);
for ( R[10] = 0 ; R[10] < opt_size ; R[10]++ ) R[R[10]] = 0;
R[R[9]] = 1;
}


/*
--------------------------------------------------------------------------------------------
void prior_enc ( int a3, int a2, int a1, int a0 )

Performs priority encoding over the given number of bits

Arguement :- 
	a3 - Bit 3
	a2 - Bit 2
	a1 - Bit 1
	a0 - Bit 0
Returns :- NULL
--------------------------------------------------------------------------------------------
*/


void prior_enc ( int a3, int a2, int a1, int a0 )
{
R[1] = logic_or(a2,a3);
a2   = logic_inv(a2);
a2   = logic_and(a2,a1);
R[0] = logic_or(a3,a2);
R[2] = logic_or4(a0,a1,a2,a3);
}


/*
--------------------------------------------------------------------------------------------
void mux ( int ipt_size );

Functions as a logical multiplexer with "ipt_size" number of inputs

Arguement :- 
Returns :- NULL
--------------------------------------------------------------------------------------------
*/


void mux ( int ipt_size )
{
if ( ipt_size == 2 ) R[12] = R[2];
if ( ipt_size == 4 ) R[12] = bin2dec(R[4],R[5],0,0);
if ( ipt_size == 8 ) R[12] = bin2dec(R[8],R[9],R[10],0);
R[0] = R[R[12]];
}


/*
--------------------------------------------------------------------------------------------
void demux ( int s0, int s1, int s2 )

Performs demultiplexing with s0, s1 and s2 as select signals

Arguement :- 
	s0 - Select signal 1
	s1 - Select signal 2
	s2 - Select signal 3
Returns :- NULL
--------------------------------------------------------------------------------------------
*/


void demux ( int s0, int s1, int s2 )
{
R[9]  = bin2dec(s0,s1,s2,0);
R[11] = R[0];
for ( R[10] = 0 ; R[10] <  8 ; R[10]++ ) R[R[10]] = 0;
R[R[9]] = R[11];
}


/*
--------------------------------------------------------------------------------------------
void graytobin ( int g0, int g1, int g2, int g3 )

Converts the given gray code "g0g1g2g3" to its binary form

Arguement :- 
	g0 - Bit 0
	g1 - Bit 1
	g2 - Bit 2
	g3 - Bit 3

Returns :- NULL
--------------------------------------------------------------------------------------------
*/


void graytobin ( int g0, int g1, int g2, int g3 )
{
R[0] = g0;
R[1] = logic_exor(g0,g1);
R[2] = logic_exor(R[1],g2);
R[3] = logic_exor(R[2],g3);
}


/*
--------------------------------------------------------------------------------------------
void bintogray ( int b0, int b1, int b2, int b3 )

Converts the given gray code "b0b1b2b3" to its binary form

Arguement :- 
	b0 - Bit 0
	b1 - Bit 1
	b2 - Bit 2
	b3 - Bit 3

Returns :- NULL
--------------------------------------------------------------------------------------------
*/


void bintogray ( int b0, int b1, int b2, int b3 )
{
R[0] = logic_exor(b0,b1);
R[1] = logic_exor(b1,b2);
R[2] = logic_exor(b2,b3);
R[3] = b3;
}


void pullup ( int i )
{
for ( R[9] = 0 ; R[9] < i ; R[9]++ )
if  ( R[R[9]] == 0 ) { R[0] = 0; return; }
else                   R[0] = 1;
}


void bcdto7seg ( int a, int b, int c, int d )
{
R[8] = bin2dec(a,b,c,d);
if ( R[8] ==  0 ) { R[0] = 1; R[1] = 1; R[2] = 1; R[3] = 1; R[4] = 1; R[5] = 1; R[6] = 0; }
if ( R[8] ==  1 ) { R[0] = 0; R[1] = 1; R[2] = 1; R[3] = 0; R[4] = 0; R[5] = 0; R[6] = 0; }
if ( R[8] ==  2 ) { R[0] = 1; R[1] = 1; R[2] = 0; R[3] = 1; R[4] = 1; R[5] = 0; R[6] = 1; }
if ( R[8] ==  3 ) { R[0] = 1; R[1] = 1; R[2] = 1; R[3] = 1; R[4] = 0; R[5] = 0; R[6] = 1; }
if ( R[8] ==  4 ) { R[0] = 0; R[1] = 1; R[2] = 1; R[3] = 0; R[4] = 0; R[5] = 1; R[6] = 1; }
if ( R[8] ==  5 ) { R[0] = 1; R[1] = 0; R[2] = 1; R[3] = 1; R[4] = 0; R[5] = 1; R[6] = 1; }
if ( R[8] ==  6 ) { R[0] = 1; R[1] = 0; R[2] = 1; R[3] = 1; R[4] = 1; R[5] = 1; R[6] = 1; }
if ( R[8] ==  7 ) { R[0] = 1; R[1] = 1; R[2] = 1; R[3] = 0; R[4] = 0; R[5] = 0; R[6] = 0; }
if ( R[8] ==  8 ) { R[0] = 1; R[1] = 1; R[2] = 1; R[3] = 1; R[4] = 1; R[5] = 1; R[6] = 1; }
if ( R[8] ==  9 ) { R[0] = 1; R[1] = 1; R[2] = 1; R[3] = 1; R[4] = 0; R[5] = 1; R[6] = 1; }
if ( R[8] == 10 ) { R[0] = 1; R[1] = 1; R[2] = 1; R[3] = 0; R[4] = 1; R[5] = 1; R[6] = 1; }
if ( R[8] == 11 ) { R[0] = 0; R[1] = 0; R[2] = 1; R[3] = 1; R[4] = 1; R[5] = 1; R[6] = 1; }
if ( R[8] == 12 ) { R[0] = 1; R[1] = 0; R[2] = 0; R[3] = 1; R[4] = 1; R[5] = 1; R[6] = 0; }
if ( R[8] == 13 ) { R[0] = 0; R[1] = 1; R[2] = 1; R[3] = 1; R[4] = 1; R[5] = 0; R[6] = 1; }
if ( R[8] == 14 ) { R[0] = 1; R[1] = 0; R[2] = 0; R[3] = 1; R[4] = 1; R[5] = 1; R[6] = 1; }
if ( R[8] == 15 ) { R[0] = 1; R[1] = 0; R[2] = 0; R[3] = 0; R[4] = 1; R[5] = 1; R[6] = 1; }
}


/*
--------------------------------------------------------------------------------------------
void dec2bin ( int a )
Arguement :- 
	a - The decimal number to be converted
Returns :- NULL
--------------------------------------------------------------------------------------------
*/


void dec2bin ( int a )
{
int i;
for ( i = 0 ; i < 8 ; i++ )
	{
	R[i] = a%2;
	a = a/2;
	}
}


/*
--------------------------------------------------------------------------------------------
int bin2dec ( int a, int b, int c, int d )
Arguement :- 
	a - Bit 0
	b - Bit 1
	c - Bit 2
	d - Bit 3
Returns :- 
	The decimal equivalent of the binary
--------------------------------------------------------------------------------------------
*/


int bin2dec ( int a, int b, int c, int d )
{
if ( a > 1 ) a = 0;
if ( b > 1 ) b = 0;
if ( c > 1 ) c = 0;
if ( d > 1 ) d = 0;
return(a+(b*2)+(c*4)+(d*8));
}