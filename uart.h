#ifndef UART_H
#define UART_H

#define FOSC 20000000
void uart_config(unsigned long baud);
void put_char(unsigned char s);
void puts(char *s);

#endif