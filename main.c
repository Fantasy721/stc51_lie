#include <REGX52.H>
#include "Delay.h"
#include "motor.h"
#include "time0.h"
//#define IRstart IRjiema //标记红外数据解码完成
//#define IRend IRjieshou //标记红外数据接受完成
unsigned char IRtime;
unsigned char IRcode[4]; //红外编码发4个数据字节，（地址码，地址码的反码，命令码，命令码的反码）
unsigned char IRdata[33];//记录32个比特的时间（4个字节共32的bit），只有命令码的4个有用
bit IRjiema,IRjieshou;    //0代表停止，1代表开始
	//unsigned char IRtime; 		//检测红外高电平持续时间（脉宽）
	//unsigned char IRcord[4];    //此数组用于储存分离出来的4个字节的数据
	//unsigned char IRdata[33];   //此数组用于储存红外的33位数据
	//bit IRpro_ok, IRok;  //红外接收完成标志位
void time0_routine() interrupt 1
{
	++IRtime;
}
void int0_routine() interrupt 0
{
	static unsigned char i;
	static bit startflag;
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
			startflag=0;
		}
		
	}
	else
	{
		startflag=1;
		IRtime=0;
	}
	
}
void IRjiema_ok()
{
	unsigned char i,j,k=1,value=0,cord;
	for(i=0;i<4;++i)
	{
		for(j=0;j<8;++j)
		{
			cord=IRdata[k];
			if(cord>5)
			{
				value=value|0x80;
				
			}
			
			if(j<7)
			{
				value>>1;
				
			}
			++k;
			
		}
		IRcode[i]=value;
		value=0;
		IRjiema=1;
		
	}
	
}
int main()
{
	
	time0_init();
	
	while(1)
	{
		if(IRjiema!=0)
		{
			IRjiema_ok();
			IRjieshou=0;
			if(IRjiema!=0)
			{
				if(IRcode[2]==0x18)//前
				{
					right_stop();
					left_stop();
					Delay(200);
					left_forward();
					right_forward();
				}
				if(IRcode[2]==0x08)//左
				{
					left_stop();
					right_stop();
					Delay(200);
					left_forward();
					 
				}			
				if(IRcode[2]==0x5A)//右
				{
					left_stop();
					right_stop();
					Delay(200);
					 right_forward();
					 
				}
				if(IRcode[2]==0x52)//后
				{
					left_stop();
					right_stop();
					Delay(200);					
					 left_back();
					 right_back();
				}
				if(IRcode[2]==0x1C)
				{
					right_stop();
					left_stop();
					Delay(200);
				}
				IRjiema=0;
				
			}
			
		}
	}
	return 0;
}
