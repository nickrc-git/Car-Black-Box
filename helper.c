#include <xc.h>
#include "i2c.h"
#include "helper.h"
#include "rtc.h"
#include "clcd.h"
#include "string.h"
#include "exteeprom.h"
#include "dkp.h"
#include "tim.h"
#include"uart.h"
#pragma config WDTE = OFF

/* loga -> temporary array used to store one log
 * pos -> Points to next empty position in eeprom log (if>9) wraps around
 * tot -> Total number of valid entries which is used to limit in viewlog
 * mask -> Log empty or not flag
 * hs -> half second blink used in set time
 * temp_ch -> Read time form rtc or tmr1 indication flag
 * marker -> Follows position is log cnt > 10 
 */


char reg[3],time[7],loga[11]; 
unsigned char pos,s,ps,tot,marker,mask=1,hs;
extern unsigned char temp_ch,hr,sec,min;
extern char save_p[4];
char *menu[5]={
   "View Log","Clear Log","Download Log",
   "Set Time","Change Password"
};

static void disp_time(void)
{
    if(temp_ch==0) //RTC
    {
        time[0]=((reg[0]>>4)&0x03)+'0';
        time[1]=(reg[0]&0x0f)+'0';
        putchar(time[0],0xc0);
        putchar(time[1],0xc0+1);
        putchar(':',0xc0+2);
    
        time[2]=((reg[1]>>4)&0x07)+'0';
        time[3]=(reg[1]&0x0f)+'0';
        putchar(time[2],0xc0+3);
        putchar(time[3],0xc0+4);
        putchar(':',0xc0+5);
    
        time[4]=((reg[2]>>4)&0x07)+'0';
        time[5]=(reg[2]&0x0f)+'0';
        putchar(time[4],0xc0+6);
        putchar(time[5],0xc0+7);
        time[6]='\0';
    }
    else //TMR1
    {
        putchar(time[0],0xc0);
        putchar(time[1],0xc0+1);
        putchar(':',0xc0+2);
        putchar(time[2],0xc0+3);
        putchar(time[3],0xc0+4);
        putchar(':',0xc0+5);
        putchar(time[4],0xc0+6);
        putchar(time[5],0xc0+7);
    }
    
}

static void read_time(void)
{
    if(temp_ch==0)//RTC
    {
        reg[0]=read_rtc(HR_ADR);
        reg[1]=read_rtc(MIN_ADR);
        reg[2]=read_rtc(SEC_ADR);
    }
    else //TMR1
    {
        time[0]=hr/10+'0';
        time[1]=hr%10+'0';
        time[2]=min/10+'0';
        time[3]=min%10+'0';
        time[4]=sec/10+'0';
        time[5]=sec%10+'0';
        time[6]='\0';
    }
    
}

void disp_dashboard(char event[],unsigned char speed)
{
    read_time();
    disp_time();
    putstr(event,0xc0+10);
    putchar((speed/10)+'0',0xc0+14);
    putchar((speed%10)+'0',0xc0+15);
}

void log(char event[],unsigned char speed)
{
    if(mask) 
        mask=0; //Mask is cleared after the first log
    static unsigned char add;
    add=pos*10;
    read_time();
    strncpy(loga,time,6);
    strncpy(loga+6,event,2);
    loga[8]=speed/10+'0';
    loga[9]=speed%10+'0';
    loga[10]='\0';
    
    write_str(loga,add);
    
    if(tot<10)
        tot++; 
    
    if(++pos==10)
        pos=0;
    
    if(tot==10)
        marker=pos; //After 10th entry marker follows the position which is used for view index
}
unsigned char check_pwd(unsigned char key,unsigned char reset_flag)
{
   static char user_p[4],i,a;
    
    if(reset_flag==RESET_PASSWORD)
    {
        a=3;
        i=0;
        s=0;
        key=0;
    }
    
    if(key==sw4 && i<4)
    {
        user_p[i]='0';
        putchar('*',0xc0+4+i);
        i++;
        s=0;
    }
    else if(key==sw5 && i<4)
    {
        user_p[i]='1';
        putchar('*',0xc0+4+i);
        i++;
        s=0;
    }
   
    if(s>=4)
        return RET_DASH;
    
    if(i==4)
    {
        if(strncmp(user_p,save_p,4)==0)
        {
            clear_screen();
            clcd_write(0x0c,0); 
            putstr("LOGIN SUCCESS",0x80);
            TMR2ON=0;
            __delay_ms(1500);
            return RET_MENU;
        }
        else
        {
            a--;
            if(a==0)
            {
                clear_screen();
                clcd_write(0x0c,0);
                putstr("You are blocked",0x80);
                putstr("Wait for ",0xc0); 
                ps=60;
                putchar('s',0xc0+12);
                while(ps!=0)
                {
                    putchar(ps/10+'0',0xc0+9);
                    putchar(ps%10+'0',0xc0+10);
                }
                a=3;
            }
            else
            {
                clear_screen();
                clcd_write(0x0c,0);
                putstr("Wrong Password",0x80); 
                putstr("Attempt left: ",0xc0);
                putchar(a+'0',0xc0+15);
                __delay_ms(1500);
            }
        }
        clear_screen();
        putstr("Enter password: ",0x80);
        clcd_write(0x0f,0);
        i=0;
        s=0;
    }
   return 0;
}

unsigned char menu_screen(unsigned char reset_flag,unsigned char key)
{
   static unsigned char ret_pos,set_pos=1;
   
   if(reset_flag==RESET_MENU)
   {
       set_pos=1;
       ret_pos=0;
       clear_screen();
       TMR2ON=1;
       s=0;
   }
   
   if(key==sw4 && ret_pos<4)
   {
       ret_pos++;
       if(set_pos)
           set_pos=0;
       clear_screen();
       s=0;
   }
   else if(key==sw5 && ret_pos>0)
   {
       ret_pos--;
       if(set_pos==0)
           set_pos=1;
       clear_screen();
       s=0;
   }
   
   if(s>=4)
       return RET_DASH;
   
   if(set_pos)
   {
       putchar('*',0x80);
       putstr(menu[ret_pos],0x80+1);
       putchar(' ',0xc0);
       putstr(menu[ret_pos+1],0xc0+1);
   }
   else
   {
       putchar('*',0xc0);
       putchar(' ',0x80);
       putstr(menu[ret_pos-1],0x80+1);
       putstr(menu[ret_pos],0xc0+1);
   }
   return ret_pos;
}

void viewlog(unsigned char reset_flag,unsigned char key)
{
    static unsigned char ind=0,sl,add;
    static char arr[11];
    arr[10]='\0';
    
    if(mask)
    {
        if(reset_flag==RESET_VIEW)
        {
            clear_screen();
            putstr("No logs available",0x80);
        }
        return;
    }
    
    if(reset_flag==RESET_VIEW)
    {
        clear_screen();
        putstr("# TIME     EV SP",0x80);
        ind=0;
    }
    
    if(key==sw4 && ind>0)
        ind--;
    else if(key==sw5 && ind<(tot-1))
        ind++;
    
    sl=(marker+ind)%10; //This it to correctly have the view index
    add=sl*10;
    
    for(unsigned char j=0;j<10;j++)
        arr[j]=read_eeprom(add+j);
    
    
   putchar(ind+'0',0xc0);
   putchar(arr[0],0xc0+2);
   putchar(arr[1],0xc0+3);
   putchar(':',0xc0+4);
   putchar(arr[2],0xc0+5);
   putchar(arr[3],0xc0+6);
   putchar(':',0xc0+7);
   putchar(arr[4],0xc0+8);
   putchar(arr[5],0xc0+9);
   putchar(arr[6],0xc0+11);
   putchar(arr[7],0xc0+12);
   putchar(arr[8],0xc0+14);
   putchar(arr[9],0xc0+15);  
}

void clear_log(unsigned char reset_flag)
{
    if(reset_flag==RESET_CLEAR)
    {
        clear_screen();
        putstr("Logs Cleared    ",0x80);
        putstr("  Successfully  ",0xc0);
    }
    mask=1;
    tot=0;
    marker=0;
    pos=0;
}

void download_log(unsigned char reset_flag)
{
    unsigned char sl,add;
    char arr[11];
    arr[10]='\0';
    if(reset_flag==RESET_DOWN)
    {
        clear_screen();
        putstr("DOWNLOADING.....",0x80);
    
        if(mask)
        {
             __delay_ms(1500);
            clear_screen();
            puts("No logs found\n\r");
            putstr("NO logs Found!",0x80);
            return;
        }
        
        puts("i,TIME    ,EV,SP\r\n");
        
        for(unsigned char j=0;j<tot;j++)
        {
            sl=(marker+j)%10;
            add=sl*10;
            
            for(unsigned char k=0;k<10;k++)
                arr[k]=read_eeprom(add+k);
            
            put_char(j+'0');
            put_char(',');
            put_char(arr[0]);
            put_char(arr[1]);
            put_char(':');
            put_char(arr[2]);
            put_char(arr[3]);
            put_char(':');
            put_char(arr[4]);
            put_char(arr[5]);
            put_char(',');
            put_char(arr[6]);
            put_char(arr[7]);
            put_char(',');
            put_char(arr[8]);
            put_char(arr[9]);
            put_char('\r');
            put_char('\n');
            
        }
        __delay_ms(1500);
        clear_screen();
        putstr("Download done!",0x80);
    }   
}

void set_time(unsigned char reset_flag,unsigned char key)
{
    static unsigned char f; 
    if(reset_flag==RESET_SET)
    {
        f=0;
        clear_screen();
        putstr("Set time mode",0x80);
        read_time();
        if(temp_ch==0) //Only read when it is in rtc mode
        {
            sec=((reg[2]>>4)&0x07)*10+(reg[2]&0x0f);
            min=((reg[1]>>4)&0x07)*10+(reg[1]&0x0f);
            hr=((reg[0]>>4)&0x03)*10+(reg[0]&0x0f);
        }
        TMR1ON=1;
    }
    
    if(key==sw5)
    {
        f=(f+1)%3;
        hs=0;
    }
    
    if(f==0)
    {
        if(key==sw4)
            sec=(sec+1)%60;
        
        putchar(hr/10+'0',0xc0);
        putchar(hr%10+'0',0xc1); 
        putchar(':',0xc2); 
        putchar(min/10+'0',0xc3); 
        putchar(min%10+'0',0xc4); 
        putchar(':',0xc5); 
        if(hs)
        {
            putchar(sec/10+'0',0xc6); 
            putchar(sec%10+'0',0xc7);
        }
        else
        {
            putchar(' ',0xc6); 
            putchar(' ',0xc7);
        }
    }
    else if(f==1)
    {
        if(key==sw4)
            min=(min+1)%60;
        
        putchar(hr/10+'0',0xc0);
        putchar(hr%10+'0',0xc1); 
        putchar(':',0xc2); 
        if(hs)
        {
            putchar(min/10+'0',0xc3); 
            putchar(min%10+'0',0xc4);
        }
        else
        {
            putchar(' ',0xc3); 
            putchar(' ',0xc4);
        }
        putchar(':',0xc5); 
        putchar(sec/10+'0',0xc6); 
        putchar(sec%10+'0',0xc7); 
           
    }
    else if(f==2)
    {
        if(key==sw4)
            hr=(hr+1)%24;
        if(hs) 
        {
            putchar(hr/10+'0',0xc0); 
            putchar(hr%10+'0',0xc1);
        }
        else
        {
            putchar(' ',0xc0); 
            putchar(' ',0xc1);
        }
        putchar(':',0xc2);
        putchar(min/10+'0',0xc3);
        putchar(min%10+'0',0xc4); 
        putchar(':',0xc5); 
        putchar(sec/10+'0',0xc6); 
        putchar(sec%10+'0',0xc7); 
    }
}

unsigned char change_pwd(unsigned char reset_flag,unsigned char key)
{
    static char newa[4],arr[4],ind,stg;
    if(reset_flag==RESET_CHANGE)
    {
        clear_screen();
        putstr("Enter new pwd",0x80);
        clcd_write(0x0f,0);
        ind=0;
        stg=0;
    }
    
    if(key==sw4 && ind<4)
    {
        arr[ind]='0';
        putchar('*',0xc0+4+ind);
        ind++;
    }
    else if(key==sw5 && ind<4)
    {
        arr[ind]='1';
        putchar('*',0xc0+4+ind);
        ind++;
    }
    
    if(ind==4)
    {
        if(stg==0)
        {
            if(strncmp(arr,save_p,4)==0)
            {
                clear_screen();
                clcd_write(0x0c,0);
                putstr("Same as old pwd",0x80);
                putstr("Choose diffrent",0xc0);
                __delay_ms(1500);
                clear_screen();
                putstr("Renter new pwd",0x80);
                clcd_write(0x0f,0);
                ind=0;
                stg=0;
                return CHP_SC;
            }
            strncpy(newa,arr,4);
            stg=1;
            ind=0;
            clear_screen();
            putstr("Confirm new pwd",0x80);
            clcd_write(0x0f,0);
            return CHP_SC;
        }
        else
        {
            if(strncmp(arr,newa,4)==0)
            {
                strncpy(save_p,newa,4);
                eeprom_write(0x10,0xAB);
                eeprom_write(0x11,save_p[0]);
                eeprom_write(0x12,save_p[1]);
                eeprom_write(0x13,save_p[2]);
                eeprom_write(0x14,save_p[3]);
                clear_screen();
                clcd_write(0x0c,0);
                putstr("Password Changed",0x80);
                putstr("  Successfully  ",0xc0);
                __delay_ms(1500);
                return MENU_SC;
            }
            else
            {
                clear_screen();
                clcd_write(0x0c,0);
                putstr("Enter again",0x80);
                clcd_write(0x0f,0);
                ind=0;
                stg=0;
                return CHP_SC;
            }
        }
    }
    return 0;
}