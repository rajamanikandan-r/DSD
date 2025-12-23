// HDL for 8 bit counter
// Program for a 8 bit counter
# include <chdl.h>

port
	vcc ( 1, "+ Vcc"),
	clk ( 0, "Clock"),
	set ( 0, "Set"),
	rst ( 0, "Reset"),
	op0 ( 0, "Opt_bit0"),
	op1 ( 0, "Opt_bit1"),
	op2 ( 0, "Opt_bit2"),
	op3 ( 0, "Opt_bit3"),
	op4 ( 0, "Opt_bit4"),
	op5 ( 0, "Opt_bit5"),
	op6 ( 0, "Opt_bit6"),
	op7 ( 0, "Opt_bit7");


memory
	bit0 ( 0,1,"Bit0"),
	bit1 ( 0,1,"Bit1"),
	bit2 ( 0,1,"Bit2"),
	bit3 ( 0,1,"Bit3"),
	bit4 ( 0,1,"Bit4"),
	bit5 ( 0,1,"Bit5"),
	bit6 ( 0,1,"Bit6"),
	bit7 ( 0,1,"Bit7");

picture
	viewer ( "bit8cntr",9,100);

void bit_8_cntr ( int );

main ()
{
int i;
graphics();
viewer.init(100,100,3,20);
for ( i = 0 ; i < 256 ; i++ ) bit_8_cntr(i%2);
viewer.draw();
}


void bit_8_cntr ( int i )
{
vcc = 1;
clk = i;
set = 0;
rst = 0;

op0 = state(bit0.q1);
op1 = state(bit1.q1);
op2 = state(bit2.q1);
op3 = state(bit3.q1);
op4 = state(bit4.q1);
op5 = state(bit5.q1);
op6 = state(bit6.q1);
op7 = state(bit7.q1);

bit0.t_neg_edge(vcc,clk,set,rst);
bit1.t_neg_edge(op0,clk,set,rst);
bit2.t_neg_edge(op0*op1,clk,set,rst);
bit3.t_neg_edge(op0*op1*op2,clk,set,rst);
bit4.t_neg_edge(op0*op1*op2*op3,clk,set,rst);
bit5.t_neg_edge(op0*op1*op2*op3*op4,clk,set,rst);
bit6.t_neg_edge(op0*op1*op2*op3*op4*op5,clk,set,rst);
bit7.t_neg_edge(op0*op1*op2*op3*op4*op5*op6,clk,set,rst);

viewer.update(9,state(clk),state(op0),state(op1),state(op2),state(op3),state(op4),state(op5),state(op6),state(op7));

}