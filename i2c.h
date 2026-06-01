#ifndef I2C_H
#define I2C_H

#define Fosc 20000000

void init_i2c(unsigned long baud);
void check_idle(void);
void start(void);
void rep_start(void);
void stop(void);
int i2c_write(unsigned char data);
unsigned char i2c_read(unsigned char ack);

#endif
