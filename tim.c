#include <xc.h>
#include "tim.h"
#pragma config WDTE = OFF

void init_tim(void)
{
    TMR2IF=0;
    TMR2IE=1;
    T2CON=0;
    PR2=250;
    
    TMR1IF=0; //Used if the time doesn't depend on rtc 
    TMR1IE=1;
    TMR1ON=0;
    TMR1=3036;
}
extern unsigned char s,ps,hs,temp_ch,sec,hr,min;
void __interrupt() isr(void)
{
    static unsigned int c=0,c2=0;
    if(TMR2IF)
    {
        TMR2IF=0;
        if(++c==20000)
        {
            c=0;
            if(s<5)
               s++;
            if(ps>0)
                ps--;
        }
    }
    
    if(TMR1IF)
    {
        TMR1IF=0;
        TMR1+=3036;
            if(++c2==40)
                hs=1;
            else if(c2==80)
            {
                c2=0;
                hs=0;
                if(temp_ch)
                {
                    if(sec++==59)
                    {
                        if(min++==59)
                        {
                            if(hr++==23)
                                hr=0;
                            min=0;
                        }
                        sec=0;
                    }
                }
            }
    }
}
