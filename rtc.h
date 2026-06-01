#ifndef RTC_H
#define RTC_H

#define SLAVE_WRITE 0b11010000
#define SLAVE_READ 0b11010001

#define SEC_ADR 0x00
#define MIN_ADR 0X01
#define HR_ADR 0x02

void init_rtc(void);
void write_rtc(unsigned char add,unsigned char data);
unsigned char read_rtc(unsigned char add);

#endif

