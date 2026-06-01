#include <xc.h>
#include "uart.h"
#pragma config WDTE = OFF

void uart_config(unsigned long baud)
{
    SPBRG=(unsigned char)((FOSC/(16*baud))-1);
    BRGH=1;
    SYNC=0;
    SPEN=1;
}

void put_char(unsigned char s)
{
    TXEN=1;
    TXREG=s;
    while(TXIF!=1);
    TXIF=0;
}
void puts(char *s)
{
    while(*s)
        put_char(*s++);
}