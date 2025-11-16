#include <REGX52.H>
sbit ena=P1^5;
sbit in1=P1^4;
sbit in2=P1^3;
sbit in3=P1^2;
sbit in4=P1^1;
sbit enb=P1^0;
void left_stop()
{
	ena=1;
	in1=0;
	in2=0;
	
}
void left_forward()
{
	ena=1;
	in1=1;
	in2=0;
}
void left_back()
{
	ena=1;
	in1=0;
	in2=1;
}
void right_stop()
{
	enb=1;
	in3=0;
	in4=0;
	
}
void right_forward()
{
	enb=1;
	in3=0;
	in4=1;
}
void right_back()
{
	enb=1;
	in3=1;
	in4=0;
}