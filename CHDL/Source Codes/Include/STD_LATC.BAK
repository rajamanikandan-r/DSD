class memory
{
public:
    int edge;
    char name[12];
    port i1 , i2;
    port q1 , q2;
    port clock;
    port s , r;
    memory ()                 	           { strcpy(name,"NONAME"); q1 = 0; q2 = 1; edge = 0; }
    memory ( port a, port b ) 	           { strcpy(name,"NONAME"); q1 = a; q2 = b; edge = 0; }
    memory ( char a[12] )     	           { strcpy(name,a);        q1 = 0; q2 = 1; edge = 0; }
    memory ( port a, port b, char c [12] ) { strcpy(name,c);        q1 = a; q2 = b; edge = 0; }
    port sr      ( port a, port b, port c, port d, port e );
    port jk      ( port a, port b, port c, port d, port e );
    port d       ( port a, port c, port d, port e );
    port t       ( port a, port c, port d, port e );
    port sr_pos_edge ( port a, port b, port c, port d, port e );
    port jk_pos_edge ( port a, port b, port c, port d, port e );
    port d_pos_edge  ( port a, port c, port d, port e );
    port t_pos_edge  ( port a, port c, port d, port e );
    port sr_neg_edge ( port a, port b, port c, port d, port e );
    port jk_neg_edge ( port a, port b, port c, port d, port e );
    port d_neg_edge  ( port a, port c, port d, port e );
    port t_neg_edge  ( port a, port c, port d, port e );
};

port memory :: sr ( port a, port b, port c, port d, port e )
{
if ( state(d) == 1 ) { q1 = 1; q2 = 0; return(q1); }
if ( state(e) == 1 ) { q1 = 0; q2 = 1; return(q1); }
if ( state(c) == 1 )
{
if ( state(a) == 1 && state(b) == 1 ) { printf("Undeterminate state: \n"); getch(); }
if ( state(a) == 1 ) { q1 = 1; q2 = 0; return(q1); }
if ( state(b) == 1 ) { q1 = 0; q2 = 1; return(q1); }
}
return(q1);
}

port memory :: d ( port a, port c, port d, port e )
{
return(sr(a,not(a),c,d,e));
}

port memory :: jk ( port a, port b, port c, port d, port e )
{
if ( state(d) == 1 ) { q1 = 1; q2 = 0; return(q1); }
if ( state(e) == 1 ) { q1 = 0; q2 = 1; return(q1); }
if ( state(c) == 1 )
{
if ( state(a) == 1 && state(b) == 1 ) { q1.toggle(); q2.toggle(); return(q1); }
if ( state(a) == 1 ) { q1 = 1; q2 = 0; return(q1); }
if ( state(b) == 1 ) { q1 = 0; q2 = 1; return(q1); }
}
return(q1);
}

port memory :: t ( port a, port c, port d, port e )
{
return(jk(a,a,c,d,e));
}

port memory :: sr_pos_edge ( port a, port b, port c, port d, port e )
{
if ( state(d) == 1 ) { q1 = 1; q2 = 0; return(q1); }
if ( state(e) == 1 ) { q1 = 0; q2 = 1; return(q1); }
if ( state(c) == 0 )
{
if ( state(a) == 1 && state(b) == 1 ) { printf("Undeterminate state: \n"); getch(); }
if ( state(a) == 1 ) { edge = 1; return(q1); }
if ( state(b) == 1 ) { edge = 0; return(q1); }
}
if ( state(c) == 1 )
{
q1 = edge;
q2 = not(q1);
return(q1);
}
return(q1);
}

port memory :: d_pos_edge ( port a, port c, port d, port e )
{
return(sr_pos_edge(a,not(a),c,d,e));
}

port memory :: jk_pos_edge ( port a, port b, port c, port d, port e )
{
if ( state(d) == 1 ) { q1 = 1; q2 = 0; return(q1); }
if ( state(e) == 1 ) { q1 = 0; q2 = 1; return(q1); }
if ( state(c) == 0 )
{
if ( state(a) == 1 && state(b) == 1 ) { if ( edge == 0 ) edge = 1; else edge = 0; return(q1); }
if ( state(a) == 1 ) { edge = 1; return(q1); }
if ( state(b) == 1 ) { edge = 0; return(q1); }
}
if ( state(c) == 1 )
{
q1 = edge;
q2 = not(q1);
return(q1);
}
return(q1);
}
port memory :: t_pos_edge ( port a, port c, port d, port e )
{
return(jk_pos_edge(a,a,c,d,e));
}

port memory :: sr_neg_edge ( port a, port b, port c, port d, port e )
{
if ( state(d) == 1 ) { q1 = 1; q2 = 0; return(q1); }
if ( state(e) == 1 ) { q1 = 0; q2 = 1; return(q1); }
if ( state(c) == 1 )
{
if ( state(a) == 1 && state(b) == 1 ) { printf("Undeterminate state: \n"); getch(); }
if ( state(a) == 1 ) { edge = 1; return(q1); }
if ( state(b) == 1 ) { edge = 0; return(q1); }
}
if ( state(c) == 0 )
{
q1 = edge;
q2 = not(q1);
return(q1);
}
return(q1);
}

port memory :: d_neg_edge ( port a, port c, port d, port e )
{
return(sr_neg_edge(a,not(a),c,d,e));
}

port memory :: jk_neg_edge ( port a, port b, port c, port d, port e )
{
if ( state(d) == 1 ) { q1 = 1; q2 = 0; return(q1); }
if ( state(e) == 1 ) { q1 = 0; q2 = 1; return(q1); }
if ( state(c) == 1 )
{
if ( state(a) == 1 && state(b) == 1 ) { if ( edge == 0 ) edge = 1; else edge = 0; return(q1); }
if ( state(a) == 1 ) { edge = 1; return(q1); }
if ( state(b) == 1 ) { edge = 0; return(q1); }
}
if ( state(c) == 0 )
{
q1 = edge;
q2 = not(q1);
return(q1);
}
return(q1);
}
port memory :: t_neg_edge ( port a, port c, port d, port e )
{
return(jk_neg_edge(a,a,c,d,e));
}