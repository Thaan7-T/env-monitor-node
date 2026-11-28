#include <reg52.h>

#define LCD_DATA P0
sbit LCD_RS = P2^0;
sbit LCD_E  = P2^1;

void delay_ms(unsigned int ms)
{
    unsigned int i, j;
    for (i = ms; i > 0; i--)
        for (j = 110; j > 0; j--);
}

void lcd_write_cmd(unsigned char cmd)
{
    LCD_RS = 0;            // 0 = ??
    LCD_DATA = cmd;
    LCD_E = 1;
    delay_ms(2);
    LCD_E = 0;
    delay_ms(2);
}

void lcd_write_data(unsigned char dat)
{
    LCD_RS = 1;            // 1 = ??
    LCD_DATA = dat;
    LCD_E = 1;
    delay_ms(2);
    LCD_E = 0;
    delay_ms(2);
}

void lcd_init(void)
{
    delay_ms(15);          // ????
    lcd_write_cmd(0x38);   // 8??? / 2??? / 5x7 ??
    delay_ms(5);
    lcd_write_cmd(0x0C);   // ???,???
    delay_ms(5);
    lcd_write_cmd(0x06);   // ????????
    delay_ms(5);
    lcd_write_cmd(0x01);   // ??
    delay_ms(5);
}

void lcd_show_string(unsigned char x, unsigned char y, unsigned char *str)
{
    lcd_write_cmd((y == 0) ? (0x80 + x) : (0xC0 + x));
    while (*str)
    {
        lcd_write_data(*str++);
    }
}

void main(void)
{
    lcd_init();
    lcd_show_string(0, 0, "Hello, 51!");
    lcd_show_string(0, 1, "env-monitor");
    while (1);
}