
#include <xc.h>
#include "dkp.h"
#include "clcd.h"
#include "adc.h"
#include "i2c.h"
#include "helper.h"
#include "rtc.h"
#include "string.h"
#include "exteeprom.h"
#include "tim.h"
#include "uart.h"
#pragma config WDTE = OFF
extern unsigned char s;
unsigned char temp_ch,sec,hr,min,save_p[4];
char *gear[6]={
    "GR","GN","G1","G2","G3","G4"
};

void init_config() {
    init_i2c(100000);
    init_rtc();
    init_adc();
    init_dkp();
    init_clcd();
    uart_config(9600);
    init_tim();
    
//If time is modified the modified time will tick using tmr1
    
    if(eeprom_read(0x00)==0xAA) 
    {
        TMR1ON=1;
        temp_ch=1;
        hr=eeprom_read(0x01);
        min=eeprom_read(0x02);
        sec=eeprom_read(0x03);
    }
    else
    {
        temp_ch=0;
        hr=min=sec=0;
    }
 
//If password changed then it takes the changed value
    
    if(eeprom_read(0x10)==0xAB)
    {
        save_p[0]=eeprom_read(0x11);
        save_p[1]=eeprom_read(0x12);
        save_p[2]=eeprom_read(0x13);
        save_p[3]=eeprom_read(0x14);
    }
    else
    {
        for(unsigned char j=0;j<4;j++)
            save_p[j]=0+'0';
    }
    GIE=1;
    PEIE=1;
}

void main(void) {
    init_config();
    unsigned char screen_flag=DASHBOARD,key,gr=0,speed,reset_flag=RESET_NOTHING,ret_menu=0;
    char event[3]="ON";
    while (1) {
        speed=(unsigned char)(read_adc()/10);
        if(speed>99)
            speed=99;
        
        key=disp_dkp(EDGE);
        
        if(key==sw2)
        {
            strcpy(event,gear[gr]);
            log(event,speed);
            if(gr<5)
                gr++;
        }
        else if(key==sw3)
        {
            strcpy(event,gear[gr]);
            log(event,speed);
            if(gr>0)
                gr--;
        }
        else if(key==sw1)
        {
            strcpy(event,"CO");
            log(event,speed);
        }
        
        if((key==sw4||key==sw5)&&screen_flag==DASHBOARD)
        {
            screen_flag=PASSWORD;
            reset_flag=RESET_PASSWORD;
            clear_screen();
            putstr("Enter password: ",0x80);
            clcd_write(0x0f,0); //DISPLAY ON CURSOR ON BLINK ON
            TMR2ON=1;
            key=ar;
        }
      
        if((key==sw4lp||key==sw5lp)&&screen_flag==MENU) //Long press to enter the menu indivisual options
        {
            switch(ret_menu)
            {
                case 0:
                    screen_flag=VIEW_LOG;
                    reset_flag=RESET_VIEW;
                    break;
                case 1:
                    screen_flag=CLEAR_LOG;
                    reset_flag=RESET_CLEAR;
                    break;
                case 2:
                    screen_flag=DOWN_LOG;
                    reset_flag=RESET_DOWN;
                    break;
                case 3:
                    screen_flag=SET_TIME;
                    reset_flag=RESET_SET;
                    break;
                case 4:
                    screen_flag=CHANGE_PW;
                    reset_flag=RESET_CHANGE;
                    break;
            }
            key=ar;
        }
        else if((key==sw4lp||key==sw5lp)&&(screen_flag==VIEW_LOG||screen_flag==CLEAR_LOG||screen_flag==DOWN_LOG))              
        {
            screen_flag=MENU;
            reset_flag=RESET_MENU;
            s=0;
            key=ar;
        }
        else if((key==sw4lp||key==sw5lp)&&screen_flag==SET_TIME)
        {
            eeprom_write(0x00,0xAA);
            eeprom_write(0x01,hr);
            eeprom_write(0x02,min);
            eeprom_write(0x03,sec);
            temp_ch=1;
            screen_flag=MENU;
            reset_flag=RESET_MENU;
            clear_screen();
            putstr("   Set time     ",0x80);
            putstr("  Successfull   ",0xc0);
            __delay_ms(1500);
            key=ar;
        }
        
        switch(screen_flag)
        {
            case DASHBOARD:
                putstr("TIME      E   S",0x80);
                disp_dashboard(event,speed);
                break;
            
            case PASSWORD:
                switch(check_pwd(key,reset_flag))
                {
                    case RET_DASH:
                        screen_flag=DASHBOARD;
                        clear_screen();
                        clcd_write(0x0c,0); //CURSOR AND BLINK OFF
                        TMR2ON=0;
                        break;
                    
                    case RET_MENU:
                        screen_flag=MENU;
                        reset_flag=RESET_MENU;
                        clear_screen();
                        clcd_write(0x0c,0);
                        TMR2ON=0;
                        s=0;
                        TMR2ON=1;
                        break;
                }
                break;
            
            case MENU:
                ret_menu=menu_screen(reset_flag,key);
                if(ret_menu==RET_DASH)
                {
                    screen_flag=DASHBOARD;
                    clear_screen();
                    TMR2ON=0;
                }
                break;
            
            case VIEW_LOG:
                s=0;
                viewlog(reset_flag,key);
                break;
            
            case CLEAR_LOG:
                s=0;
                clear_log(reset_flag);
                break;
            
            case DOWN_LOG:
                s=0;
                download_log(reset_flag);
                break;
            
            case SET_TIME:
                s=0;
                set_time(reset_flag,key);
                break;
            
            case CHANGE_PW:
                s=0;
                switch(change_pwd(reset_flag,key))
                {
                    case CHP_SC:
                        break;
                    case MENU_SC:
                        screen_flag=MENU;
                        clear_screen();
                        clcd_write(0x0c,0);
                        break;
                }
                break;
        }
        
        reset_flag=RESET_NOTHING;
    }
}
