#include <xc.h>
#include "i2c.h"
#include "exteeprom.h"
#pragma config WDTE = OFF

unsigned char read_eeprom(unsigned char add)
{
    start();
    i2c_write(WRITE_EEPROM);
    i2c_write(add);
    rep_start();
    i2c_write(READ_EEPROM);
    unsigned char data=i2c_read(1);
    stop();
    return data;
}

void write_eeprom(unsigned char add,unsigned char data)
{
    start();
    i2c_write(WRITE_EEPROM);
    i2c_write(add);
    i2c_write(data);
    stop();
    for(unsigned int w=3000;w--;);
}

void write_str(char *str,unsigned char add)
{
    while(*str)
    {
        write_eeprom(add,*str);
        add++;
        str++;
    }
}