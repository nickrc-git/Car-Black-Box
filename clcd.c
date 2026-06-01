#include <xc.h>
#include "clcd.h"
#pragma config WDTE = OFF

void clcd_write(unsigned char byte,unsigned char mode)
{
    RE2=mode&0x01;
    PORTD=byte;
    RE1=1;
    __delay_us(1);
    RE1=0;
    __delay_us(4100);
}

void init_clcd(void)
{
    TRISD=0x00;
    TRISE1=0;TRISE2=0;
    __delay_ms(15);
    clcd_write(0x30,0);
    __delay_us(4100);
    clcd_write(0x30,0);
    __delay_us(100);
    clcd_write(0x30,0);
    __delay_us(1);
    clcd_write(0x38,0);
    __delay_us(100);
    clcd_write(0x0c,0);
    __delay_us(100);
    clear_screen();
    clcd_write(0x06,0);
}
void putchar(unsigned char ch,unsigned char add)
{
    clcd_write(add,0);
    clcd_write(ch,1);
}
void putstr(char str[],unsigned char add)
{
    clcd_write(add,0);
    while(*str)
        clcd_write(*str++,1);
}

void clear_screen(void)
{
    clcd_write(0x01,0);
    __delay_us(500);
}