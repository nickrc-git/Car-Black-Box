#ifndef DKP_H
#define DKP_H

#define ar    0x1f
#define sw1   0x1e
#define sw2   0x1d
#define sw3   0x1b
#define sw4   0x17
#define sw5   0x0f
#define sw4lp 0x97
#define sw5lp 0x8f

#define EDGE 1
#define LEVEL 0

void init_dkp(void);
unsigned char disp_dkp(unsigned char mode);

#endif