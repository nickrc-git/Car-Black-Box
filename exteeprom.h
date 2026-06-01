#ifndef EXTEEPROM_H
#define EXTEEPROM_H

#define READ_EEPROM		    0xA1
#define WRITE_EEPROM		0xA0

unsigned char read_eeprom(unsigned char add);
void write_eeprom(unsigned char add,unsigned char data);
void write_str(char *str,unsigned char add);

#endif