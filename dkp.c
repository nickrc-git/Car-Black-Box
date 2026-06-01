#include <xc.h>
#include "dkp.h"
#pragma config WDTE = OFF

void init_dkp(void)
{
    TRISB|=ar;
}
unsigned char disp_dkp(unsigned char mode)
{
    static unsigned char f=1,rel_f,a,lpf=1;
    static unsigned int de=0;
    if(mode==LEVEL)
        return (PORTB&ar);
    else if(mode ==EDGE)
    {
        if((PORTB&ar)!=ar && f)
        {
           f=0;
           a=PORTB&ar; 
           rel_f=1; //For single time cnt detection on release
        }
        else if((PORTB&ar)!=ar && lpf && !f) //lpf is long press flag
        {
            if(de++>=20)
            {
                lpf=0;
                de=0;
                rel_f=0;  //cnt shouldn't be detected if released from long hold
                return a|0x80;
            }
        }
        else if((PORTB&ar)==ar)
        {
            f=1;de=0;lpf=1; 
            if(rel_f)
            {
                rel_f=0;
                return a;
            }
        }
    }
    return ar;
}