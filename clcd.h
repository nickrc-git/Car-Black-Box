#ifndef CLCD_H
#define CLCD_H

#define _XTAL_FREQ 20000000

void init_clcd(void);
void putchar(unsigned char ch,unsigned char add);
void putstr(char str[],unsigned char add);
void clcd_write(unsigned char byte,unsigned char mode);
void clear_screen(void);

#endif
