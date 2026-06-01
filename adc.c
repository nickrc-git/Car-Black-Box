#include<xc.h>
#include "adc.h"
#pragma config WDTE = OFF

void init_adc(void)
{
    ADCON1=0x80;
    ADCON0=0x00;
}
int read_adc(void)
{
    ADON=1;
    __delay_us(20);
    GO=1;
    while(GO==1);
    return (ADRESH<<8)|ADRESL;
}