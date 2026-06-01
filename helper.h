#ifndef HELPER_H
#define HELPER_H
#define _XTAL_FREQ 20000000

//SCREEN FLAGS
#define DASHBOARD       0x00
#define PASSWORD        0x01
#define MENU            0x02
#define VIEW_LOG        0x03
#define CLEAR_LOG       0x04
#define DOWN_LOG        0x05
#define SET_TIME        0x06
#define CHANGE_PW       0x07

//RESET FLAGS
#define RESET_NOTHING   0x08
#define RESET_PASSWORD  0x09
#define RESET_MENU      0X10
#define RESET_VIEW      0x11
#define RESET_CLEAR     0x12
#define RESET_DOWN      0x13
#define RESET_SET       0x14
#define RESET_CHANGE    0x15

#define RET_MENU        0x16
#define RET_DASH        0x17

#define CHP_SC          0x18
#define MENU_SC         0X19


void disp_dashboard(char event[],unsigned char speed);
void log(char event[],unsigned char speed);
unsigned char check_pwd(unsigned char key,unsigned char reset_flag);
unsigned char menu_screen(unsigned char reset_flag,unsigned char key);
void viewlog(unsigned char reset_flag,unsigned char key);
void clear_log(unsigned char reset_flag);
void download_log(unsigned char reset_flag);
void set_time(unsigned char reset_flag,unsigned char key);
unsigned char change_pwd(unsigned char reset_flag,unsigned char key);
#endif

