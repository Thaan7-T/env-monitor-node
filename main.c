#include <reg52.h>
sbit LED = P1^0;

void uart_init(void)
{
    SCON = 0x50;      
    TMOD = 0x20;      
    TH1  = 0xFD;      // 11.0592MHz / 9600bps
    TL1  = 0xFD;
    TR1  = 1;
}

void uart_send_byte(unsigned char dat)
{
    SBUF = dat;
    while (!TI);      
    TI = 0;
}

void uart_send_string(unsigned char *str)
{
    while (*str)
        uart_send_byte(*str++);
}

void delay_ms(unsigned int ms)
{
    unsigned int i, j;
    for (i = ms; i > 0; i--)
        for (j = 110; j > 0; j--);
}

void main(void)
{
    uart_init();
    while (1)
    {
			LED = !LED;
      uart_send_string("Hello, 51!\r\n");
      delay_ms(500);
    }
}