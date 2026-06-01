#include<xc.h>
#include "rtc.h"
#include "i2c.h"
#pragma config WDTE=OFF

void init_rtc(void)
{
    unsigned char data=read_rtc(SEC_ADR);
    data=data&0x7f;
    write_rtc(SEC_ADR,data);
}
void write_rtc(unsigned char add,unsigned char data)
{
    start();
    i2c_write(SLAVE_WRITE);
    i2c_write(add);
    i2c_write(data);
    stop();
}
unsigned char read_rtc(unsigned char add)
{
    start();
    i2c_write(SLAVE_WRITE);
    i2c_write(add);
    rep_start();
    i2c_write(SLAVE_READ);
    unsigned char data=i2c_read(1);
    stop();
    return data;
}