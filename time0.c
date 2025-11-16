#include <REGX52.H>

void time0_init()
{
	TMOD=0x02;
	TH0=0x00;
	TL0=0x00;
	EA = 1;      //总中断
	ET0 = 1;	   //定时器0中断
	TR0 = 1;     //启动定时器0

	IT0 = 1;	   //设置外部中断0为跳沿触发方式
	EX0 = 1;	   //启动外部中断0
}
/*void time0_routine() interrupt 1
{
	++IRtime;
}
void int0_routine() interrupt 0
{
	static unsigned char i;
	static  bit startflag;
	if(startflag!=0)
	{
		if(IRtime<53&&IRtime>32)
	  {
			i=0;
		}
		IRdata[i]=IRtime;
		IRtime=0;
		++i;
		if(i==33)
		{
			i=0;
			IRend=1;
			
		}
	}
	else if
	{
		IRtime=0;
		startflag=1;
		
	}
	
}*/