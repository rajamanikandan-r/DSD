# define X 2
# define U 3
# define H 4
# define W 5
# define Z 6
# define L 7
# define K 8

class port
{
public:
    int x;
    char name[12];
    port ()                   { x = 0; strcpy(name,"NONAME"); }
    port (int a)              { x = a; strcpy(name,"NONAME"); }
    port (char b[12] )        { x = 0; strcpy(name,b); }
    port (int a, char b[12] ) { x = a; strcpy(name,b); }
    void operator = (int );
    void operator = (port);
    port operator + (port);
    port operator * (port);
    port operator ^ (port);
    void toggle();
};
int tablulate(int, ...);
int title(int, ...);
void show  ( port );
int state  ( port );
port not   ( port );
port and3  ( port, port, port );
port and4  ( port, port, port, port );
port and8  ( port, port, port, port, port, port, port, port );
port or3   ( port, port, port );
port or4   ( port, port, port, port );
port or8   ( port, port, port, port, port, port, port, port );
port nand3 ( port, port, port );
port nand4 ( port, port, port, port );
port nand8 ( port, port, port, port, port, port, port, port );
port nor3  ( port, port, port );
port nor4  ( port, port, port, port );
port nor8  ( port, port, port, port, port, port, port, port );

// AND operation
port port::operator * (port op)
{
port temp;
if ( op.x == 0 && x == 0 ) temp.x = 0;
if ( op.x == 0 && x == 1 ) temp.x = 0;
if ( op.x == 0 && x == X ) temp.x = 0;
if ( op.x == 0 && x == U ) temp.x = 0;
if ( op.x == 0 && x == H ) temp.x = 0;
if ( op.x == 0 && x == W ) temp.x = 0;
if ( op.x == 0 && x == Z ) temp.x = 0;
if ( op.x == 0 && x == L ) temp.x = 0;
//if ( op.x == 0 && x == K ) temp.x = 0;
if ( op.x == 1 && x == 0 ) temp.x = 0;
if ( op.x == 1 && x == 1 ) temp.x = 1;
if ( op.x == 1 && x == X ) temp.x = X;
if ( op.x == 1 && x == U ) temp.x = U;
if ( op.x == 1 && x == H ) temp.x = 1;
if ( op.x == 1 && x == W ) temp.x = X;
if ( op.x == 1 && x == Z ) temp.x = X;
if ( op.x == 1 && x == L ) temp.x = 0;
//if ( op.x == 1 && x == K ) temp.x = 0;
if ( op.x == X && x == 0 ) temp.x = 0;
if ( op.x == X && x == 1 ) temp.x = X;
if ( op.x == X && x == X ) temp.x = X;
if ( op.x == X && x == U ) temp.x = U;
if ( op.x == X && x == H ) temp.x = X;
if ( op.x == X && x == W ) temp.x = X;
if ( op.x == X && x == Z ) temp.x = X;
if ( op.x == X && x == L ) temp.x = 0;
//if ( op.x == X && x == K ) temp.x = 0;
if ( op.x == U && x == 0 ) temp.x = 0;
if ( op.x == U && x == 1 ) temp.x = U;
if ( op.x == U && x == X ) temp.x = U;
if ( op.x == U && x == U ) temp.x = U;
if ( op.x == U && x == H ) temp.x = U;
if ( op.x == U && x == W ) temp.x = U;
if ( op.x == U && x == Z ) temp.x = U;
if ( op.x == U && x == L ) temp.x = 0;
//if ( op.x == U && x == K ) temp.x = 0;
if ( op.x == H && x == 0 ) temp.x = 0;
if ( op.x == H && x == 1 ) temp.x = 1;
if ( op.x == H && x == X ) temp.x = X;
if ( op.x == H && x == U ) temp.x = U;
if ( op.x == H && x == H ) temp.x = 1;
if ( op.x == H && x == W ) temp.x = X;
if ( op.x == H && x == Z ) temp.x = X;
if ( op.x == H && x == L ) temp.x = 0;
//if ( op.x == H && x == K ) temp.x = 0;
if ( op.x == W && x == 0 ) temp.x = 0;
if ( op.x == W && x == 1 ) temp.x = X;
if ( op.x == W && x == X ) temp.x = X;
if ( op.x == W && x == U ) temp.x = U;
if ( op.x == W && x == H ) temp.x = X;
if ( op.x == W && x == W ) temp.x = X;
if ( op.x == W && x == Z ) temp.x = X;
if ( op.x == W && x == L ) temp.x = 0;
//if ( op.x == W && x == K ) temp.x = 0;
if ( op.x == Z && x == 0 ) temp.x = 0;
if ( op.x == Z && x == 1 ) temp.x = X;
if ( op.x == Z && x == X ) temp.x = X;
if ( op.x == Z && x == U ) temp.x = U;
if ( op.x == Z && x == H ) temp.x = X;
if ( op.x == Z && x == W ) temp.x = X;
if ( op.x == Z && x == Z ) temp.x = X;
if ( op.x == Z && x == L ) temp.x = 0;
//if ( op.x == Z && x == K ) temp.x = 0;
if ( op.x == L && x == 0 ) temp.x = 0;
if ( op.x == L && x == 1 ) temp.x = 0;
if ( op.x == L && x == X ) temp.x = 0;
if ( op.x == L && x == U ) temp.x = 0;
if ( op.x == L && x == H ) temp.x = 0;
if ( op.x == L && x == W ) temp.x = 0;
if ( op.x == L && x == Z ) temp.x = 0;
if ( op.x == L && x == L ) temp.x = 0;
//if ( op.x == L && x == K ) temp.x = 0;
//if ( op.x == K && x == 0 ) temp.x = 0;
//if ( op.x == K && x == 1 ) temp.x = 0;
//if ( op.x == K && x == X ) temp.x = 0;
//if ( op.x == K && x == U ) temp.x = 0;
//if ( op.x == K && x == H ) temp.x = 0;
//if ( op.x == K && x == W ) temp.x = 0;
//if ( op.x == K && x == Z ) temp.x = 0;
//if ( op.x == K && x == L ) temp.x = 0;
//if ( op.x == K && x == K ) temp.x = 0;
return (temp);
}

// OR operation
port port::operator + (port op)
{
port temp;
if ( op.x == 0 && x == 0 ) temp.x = 0;
if ( op.x == 0 && x == 1 ) temp.x = 1;
if ( op.x == 0 && x == X ) temp.x = X;
if ( op.x == 0 && x == U ) temp.x = U;
if ( op.x == 0 && x == H ) temp.x = 1;
if ( op.x == 0 && x == W ) temp.x = X;
if ( op.x == 0 && x == Z ) temp.x = X;
if ( op.x == 0 && x == L ) temp.x = 0;
//if ( op.x == 0 && x == K ) temp.x = 0;
if ( op.x == 1 && x == 0 ) temp.x = 1;
if ( op.x == 1 && x == 1 ) temp.x = 1;
if ( op.x == 1 && x == X ) temp.x = 1;
if ( op.x == 1 && x == U ) temp.x = 1;
if ( op.x == 1 && x == H ) temp.x = 1;
if ( op.x == 1 && x == W ) temp.x = 1;
if ( op.x == 1 && x == Z ) temp.x = 1;
if ( op.x == 1 && x == L ) temp.x = 0;
//if ( op.x == 1 && x == K ) temp.x = 0;
if ( op.x == X && x == 0 ) temp.x = X;
if ( op.x == X && x == 1 ) temp.x = 1;
if ( op.x == X && x == X ) temp.x = X;
if ( op.x == X && x == U ) temp.x = U;
if ( op.x == X && x == H ) temp.x = 1;
if ( op.x == X && x == W ) temp.x = X;
if ( op.x == X && x == Z ) temp.x = X;
if ( op.x == X && x == L ) temp.x = X;
//if ( op.x == X && x == K ) temp.x = 0;
if ( op.x == U && x == 0 ) temp.x = U;
if ( op.x == U && x == 1 ) temp.x = 1;
if ( op.x == U && x == X ) temp.x = U;
if ( op.x == U && x == U ) temp.x = U;
if ( op.x == U && x == H ) temp.x = 1;
if ( op.x == U && x == W ) temp.x = U;
if ( op.x == U && x == Z ) temp.x = U;
if ( op.x == U && x == L ) temp.x = 0;
//if ( op.x == U && x == K ) temp.x = 0;
if ( op.x == H && x == 0 ) temp.x = 1;
if ( op.x == H && x == 1 ) temp.x = 1;
if ( op.x == H && x == X ) temp.x = 1;
if ( op.x == H && x == U ) temp.x = 1;
if ( op.x == H && x == H ) temp.x = 1;
if ( op.x == H && x == W ) temp.x = 1;
if ( op.x == H && x == Z ) temp.x = 1;
if ( op.x == H && x == L ) temp.x = 1;
//if ( op.x == H && x == K ) temp.x = 0;
if ( op.x == W && x == 0 ) temp.x = X;
if ( op.x == W && x == 1 ) temp.x = 1;
if ( op.x == W && x == X ) temp.x = X;
if ( op.x == W && x == U ) temp.x = U;
if ( op.x == W && x == H ) temp.x = 1;
if ( op.x == W && x == W ) temp.x = X;
if ( op.x == W && x == Z ) temp.x = X;
if ( op.x == W && x == L ) temp.x = X;
//if ( op.x == W && x == K ) temp.x = 0;
if ( op.x == Z && x == 0 ) temp.x = X;
if ( op.x == Z && x == 1 ) temp.x = 1;
if ( op.x == Z && x == X ) temp.x = X;
if ( op.x == Z && x == U ) temp.x = U;
if ( op.x == Z && x == H ) temp.x = 1;
if ( op.x == Z && x == W ) temp.x = X;
if ( op.x == Z && x == Z ) temp.x = X;
if ( op.x == Z && x == L ) temp.x = X;
//if ( op.x == Z && x == K ) temp.x = 0;
if ( op.x == L && x == 0 ) temp.x = 0;
if ( op.x == L && x == 1 ) temp.x = 1;
if ( op.x == L && x == X ) temp.x = X;
if ( op.x == L && x == U ) temp.x = U;
if ( op.x == L && x == H ) temp.x = 1;
if ( op.x == L && x == W ) temp.x = X;
if ( op.x == L && x == Z ) temp.x = X;
if ( op.x == L && x == L ) temp.x = 0;
//if ( op.x == L && x == K ) temp.x = 0;
//if ( op.x == K && x == 0 ) temp.x = 0;
//if ( op.x == K && x == 1 ) temp.x = 0;
//if ( op.x == K && x == X ) temp.x = 0;
//if ( op.x == K && x == U ) temp.x = 0;
//if ( op.x == K && x == H ) temp.x = 0;
//if ( op.x == K && x == W ) temp.x = 0;
//if ( op.x == K && x == Z ) temp.x = 0;
//if ( op.x == K && x == L ) temp.x = 0;
//if ( op.x == K && x == K ) temp.x = 0;
return (temp);
}

// NOT operation
port not ( port op )
{
port temp;
if ( op.x == 0 ) temp.x = 1;
if ( op.x == 1 ) temp.x = 0;
if ( op.x == X ) temp.x = X;
if ( op.x == U ) temp.x = U;
if ( op.x == H ) temp.x = 0;
if ( op.x == W ) temp.x = X;
if ( op.x == Z ) temp.x = X;
if ( op.x == L ) temp.x = 1;
if ( op.x == K ) temp.x = 1;
return(temp);
}

// EXOR operation
port port::operator ^ (port op) {
port temp;
if ( op.x == x ) temp.x = 0;
else             temp.x = 1;
return (temp); }


// AND3 operation
port and3 ( port op1, port op2, port op3 ) {
port temp;
if ( op1.x == 1 && op2.x == 1 && op3.x == 1 ) temp.x = 1;
else                                          temp.x = 0;
return(temp); }

// AND4 operation
port and4 ( port op1, port op2, port op3, port op4 ) {
port temp;
if ( op1.x == 1 && op2.x == 1 && op3.x == 1 && op4.x == 1 ) temp.x = 1;
else                                                        temp.x = 0;
return(temp); }

// AND8 operation
port and3 ( port op1, port op2, port op3, port op4, port op5, port op6, port op7, port op8 ) {
port temp;
if ( op1.x == 1 && op2.x == 1 && op3.x == 1 && op4.x == 1 &&
     op5.x == 1 && op6.x == 1 && op7.x == 1 && op8.x == 1    ) temp.x = 1;
else                                                           temp.x = 0;
return(temp); }

// OR3 operation
port or3 ( port op1, port op2, port op3 ) {
port temp;
if ( op1.x == 1 || op2.x == 1 || op3.x == 1 ) temp.x = 1;
else                                          temp.x = 0;
return(temp); }

// OR4 operation
port or4 ( port op1, port op2, port op3, port op4 ) {
port temp;
if ( op1.x == 1 || op2.x == 1 || op3.x == 1 || op4.x == 1 ) temp.x = 1;
else                                                        temp.x = 0;
return(temp); }

// OR8 operation
port or3 ( port op1, port op2, port op3, port op4, port op5, port op6, port op7, port op8 ) {
port temp;
if ( op1.x == 1 || op2.x == 1 || op3.x == 1 || op4.x == 1 ||
     op5.x == 1 || op6.x == 1 || op7.x == 1 || op8.x == 1    ) temp.x = 1;
else                                                           temp.x = 0;
return(temp); }

// NAND3 operation
port nand3 ( port op1, port op2, port op3 ) {
port temp;
if ( op1.x == 1 && op2.x == 1 && op3.x == 1 ) temp.x = 0;
else                                          temp.x = 1;
return(temp); }

// NAND4 operation
port nand4 ( port op1, port op2, port op3, port op4 ) {
port temp;
if ( op1.x == 1 && op2.x == 1 && op3.x == 1 && op4.x == 1 ) temp.x = 0;
else                                                        temp.x = 1;
return(temp); }

// NAND8 operation
port nand3 ( port op1, port op2, port op3, port op4, port op5, port op6, port op7, port op8 ) {
port temp;
if ( op1.x == 1 && op2.x == 1 && op3.x == 1 && op4.x == 1 &&
     op5.x == 1 && op6.x == 1 && op7.x == 1 && op8.x == 1    ) temp.x = 0;
else                                                           temp.x = 1;
return(temp); }

// NOR3 operation
port nor3 ( port op1, port op2, port op3 ) {
port temp;
if ( op1.x == 1 || op2.x == 1 || op3.x == 1 ) temp.x = 0;
else                                          temp.x = 1;
return(temp); }

// NOR4 operation
port nor4 ( port op1, port op2, port op3, port op4 ) {
port temp;
if ( op1.x == 1 || op2.x == 1 || op3.x == 1 || op4.x == 1 ) temp.x = 0;
else                                                        temp.x = 1;
return(temp); }

// NOR8 operation
port nor3 ( port op1, port op2, port op3, port op4, port op5, port op6, port op7, port op8 ) {
port temp;
if ( op1.x == 1 || op2.x == 1 || op3.x == 1 || op4.x == 1 ||
     op5.x == 1 || op6.x == 1 || op7.x == 1 || op8.x == 1    ) temp.x = 0;
else                                                           temp.x = 1;
return(temp); }

// Toggling function
void port::toggle() { if ( x == 0 ) x = 1; else if ( x == 1 ) x = 0; }

// State of a port
int state ( port op1 ) { return(op1.x); }

// Show function
void show ( port op1 ) { printf("%s : ",op1.name);
if ( op1.x == 0 ) printf("0\n");
if ( op1.x == 1 ) printf("1\n");
if ( op1.x == 2 ) printf("X\n");
if ( op1.x == 3 ) printf("U\n");
if ( op1.x == 4 ) printf("H\n");
if ( op1.x == 5 ) printf("W\n");
if ( op1.x == 6 ) printf("Z\n");
if ( op1.x == 7 ) printf("L\n");
if ( op1.x == 8 ) printf("K\n");
}

// EQUAL operation
void port::operator = (port op) { x = op.x; }
void port::operator = (int i)   { x = i;    }