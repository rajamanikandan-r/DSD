/*
--------------------------------------------------------------------------------------------
File Name   :-  Stackt.h
Authors     :-  Raja Manikandan, R
	        Rajiv Gogri
		Siva Prasad, T.G.
File Information :-
		Contains the definition of the Stack class and its methods 
--------------------------------------------------------------------------------------------
*/

# define freememory 56960

char ch[50][20];
/*
ch[0] :- Infix String
ch[1] :- postfix String
*/
int  R[22];
/*
Register Banks
R[6] :- used for indicating stack underflow
R[7] :- used for stack size
*/

void memorycheck (void);
void postfix     (void);
int  isoperator  (void);
int  isoperand   (void);

/*
--------------------------------------------------------------------------------------------
Class name  :- Stack
Members     :-
	top - Indicates the position where data is to be pushed or popped from the stack
      nodes - Memory area for the stack to flow
--------------------------------------------------------------------------------------------
*/

class Stack
{
private:
	int top;
	int *nodes;
public:
	Stack();
	~Stack();
	int  empty ( void );
	void push  ( int  );
	int  pop   ( void );
};

Stack :: Stack ()
{
top   = -1;
nodes = new int[R[7]];
}

Stack :: ~Stack ()
{
delete nodes;
}

int Stack::empty (void)
{
return top == -1;
}

void Stack::push (int j)
{
if ( top == R[7] )
{
cout<<"Stack overflow"<<endl;
return;
}
nodes[++top] = j;
}

int Stack::pop (void)
{
int p;
if ( empty() )
{
cout<<"Stack Underflow"<<endl;
R[6] = 1;
return p;
};
R[6] = 0;
p = nodes[top--];
return p;
}

/*
--------------------------------------------------------------------------------------------
postfix ();
Converts an expression in infix form to postfix form
Infix form to be placed in ch[0]
Postfix form will be placed in ch[1]
Operands allowed  :- 'a' to 'p' and 'A' to 'P'
Operators allowed :- '+' , '.' , '^'
Arguement :- NULL
Returns   :- NULL
--------------------------------------------------------------------------------------------
*/

void postfix ()
{
R[7] = strlen(ch[0]);
Stack s;
R[0] = 0;
R[1] = 0;
while ( ch[0][R[0]] != '\0' )
	{
	if ( ch[0][R[0]] == '(' ) 
		s.push('('); 
	else
		if ( isoperand () )
			{
			ch[1][R[1]++] = ch[0][R[0]];
			if ( ch[0][R[0]+1] == '\'' ) ch[1][R[1]++] = '\'';
			if ( !s.empty() )
				{
				ch[2][0] = s.pop();
				if ( ch[2][0] == '(' ) s.push('(');
				else ch[1][R[1]++] = ch[2][0];
				}
			}
		if ( isoperator () ) s.push(ch[0][R[0]]);
		if ( ch[0][R[0]] == ')' )
			{
			while (1)
				{
				ch[2][0] = s.pop();
				if ( ch[2][0] == '(' ) break;
				else ch[1][R[1]++] = ch[2][0];
				}
			}
		R[0]++;
	}
while ( !s.empty() ) ch[1][R[1]++] = s.pop();
ch[1][R[1]] = '\0';
}

int isoperator ()
{
if ( ch[0][R[0]] == '+' || ch[0][R[0]] == '.' || ch[0][R[0]] == '^' )
	return(1);
else 
	return(0);
}

int isoperand ()
{
if ( ch[0][R[0]] >= 'a' && ch[0][R[0]] <= 'p' ) return(1);
if ( ch[0][R[0]] >= 'A' && ch[0][R[0]] <= 'P' ) return(1);
return(0);
}

/*
--------------------------------------------------------------------------------------------
memorycheck ();
Used to display the amount of free memory left
Arguement :- NULL
Returns   :- NULL
--------------------------------------------------------------------------------------------
*/

void memorycheck ()
{
unsigned long m = (unsigned long)coreleft();
int i = ((freememory-m)*45/freememory);
hidemouseptr();
setfillstyle(1,15);
bar(getmaxx()-151,getmaxy()-14,getmaxx(),getmaxy()-1);
setcolor(0);
outtextxy(getmaxx()-140,getmaxy()-15,"% Used Memory:");
if ( i < 25 )            setfillstyle(1,2);
if ( i >= 25 && i < 37 ) setfillstyle(1,14);
if ( i >= 37 )           setfillstyle(1,4);
bar(getmaxx()-51,getmaxy()-15,getmaxx()-51+i,getmaxy());
setcolor(0);
rectangle(getmaxx()-51,getmaxy()-15,getmaxx(),getmaxy());
i = ((freememory-m)*100/freememory);
itoa(i,ch[50],10);
strcat(ch[50]," %");
outtextxy(getmaxx()-45,getmaxy()-15,ch[50]);
showmouseptr();
}