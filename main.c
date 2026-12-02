#include <reg52.h>

sbit DHT = P1^0;

void uart_init(void)//串口初始化
{
	SCON = 0x50;
	TMOD = 0x20;
	TH1 = 0xFD;
	TL1 = 0xFD;
	TR1 = 1;
}

void uart_send_byte(unsigned char dat)//发送一个字节
{
	SBUF = dat;
	while(!TI);
	TI = 0;
}

void uart_send_string(unsigned char *str)//发送一个字符串
{
	while(*str)
		uart_send_byte(*str++);//取当前指向字符，只要不是'\0\就继续
}

void uart_send_uint(unsigned int v)//发送一个无符号整数
{
	unsigned char buf[6];
	unsigned char i = 0;
	if(v == 0)
	{
		uart_send_byte('0');
		return;
	}//单独处理字符0
	while(v > 0)
	{
		buf[i++] = (unsigned char)('0' + v % 10);
		v /= 10;//将个位的数字倒装进数组，例如v=83，则buf = {3，8}
	}
	while(i > 0)
		uart_send_byte(buf[--i]);
}

void delay_ms(unsigned int ms)
{
	unsigned int i,j;
	for(i = ms; i > 0; i--)
	   for(j = 110; j > 0; j--);
}

unsigned char dht_read_bit(void)//数一个位的高电平持续了多久
{
	unsigned char cnt = 0;
	while (DHT == 0);//放空低电平，等到变为高电平开始数
	while (DHT == 1)
		cnt++;
	return cnt;
}

void dht_read_frame(void)
{
	unsigned char i,c;
	DHT = 0;
	delay_ms(20);
	DHT = 1;//放空，开始测数据
	while (DHT == 1);//等待DHT11拉低总线
	while (DHT == 0);
	while (DHT == 1);//对齐时间轴
	
	//开始读40位数据
	uart_send_string("bits: ");
	for(i = 0; i < 40; i++)
	{
		c = dht_read_bit();//数这一位的高电平
		uart_send_uint(c);//打印c
		uart_send_byte(' ');
		
		if((i%8) ==7)
			uart_send_string("\r\n");//每8位换一行
	}
	uart_send_string("----\r\n");
}

void main(void)
{
	uart_init();
	uart_send_string("boot\r\n");
	while(1)
	{
		dht_read_frame();
		delay_ms(2000);
	}
}