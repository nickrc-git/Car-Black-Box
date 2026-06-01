#include <xc.h>
#include "i2c.h"
#pragma config WDTE = OFF

void init_i2c(unsigned long baud)
{
    SSPM3=1;
    SSPADD=(unsigned char)(Fosc/(4*baud)-1);
    SSPEN=1;
}
void check_idle(void)
{
    while(R_nW || (SSPCON2&0x1f));
}

void start(void)
{
    check_idle();
    SEN=1;
}
void rep_start(void)
{
    check_idle();
    RSEN=1;
}
void stop(void)
{
    check_idle();
    PEN=1;
}
int i2c_write(unsigned char data)
{
    check_idle();
    SSPBUF=data;
    return !ACKSTAT;
}
unsigned char i2c_read(unsigned char ack)
{
    unsigned char data;
    check_idle();
    RCEN=1;
    check_idle();
    data=SSPBUF;
    if(ack==1)
        ACKDT=0;
    else
        ACKDT=1;
    return data;
}

