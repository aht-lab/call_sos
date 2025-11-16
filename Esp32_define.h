#ifndef __DEFINE_H
#define __DEFINE_H

#include "stdint.h"

#define SEND_REPORT_HTTP 0
#define RST_AF_HTTP_ERR  10

#define ESP32 1
#define AT_DEBUG 1
#define FTP_DEGUB 1

#define Reset_Pin 18
#define TYPE_NULL       0
#define TYPE_SIM800L    1
#define TYPE_SIM5300E   2
#define TYPE_UC15       3
#define TYPE_SIM7600E   4

#define LED 2
#define LED_HIGH digitalWrite(LED,1)
#define LED_LOW digitalWrite(LED,0)

#define LED_ON digitalWrite(LED,1)
#define LED_OFF digitalWrite(LED,0)

#define SPK 13
#define SPK_ON digitalWrite(SPK,1)
#define SPK_OFF digitalWrite(SPK,0)

#define INIT_VALUE "2025"
#define IS_INIT_SIZE strlen(INIT_VALUE)
#define ID_DEFAULT 3
#define STATUS_WIFI_DEFALUT 1

#define SSID_DEFAULT "Ahtlab"
#define PASS_DEFAULT "0941732379"
#define URL_DEFAULT "Tru so chinh<->: "
#define PHONE_DEFAULT "0946093524"
#define CALL_DEFAULT "sc:0946093524;st:0;se:0;mode:0;"
//#define ARRAY_PHONE  "PHONE: 0909885308,0779181136"
#define ARRAY_PHONE  "PHONE: 0946093524,0946093524"
#define VERSION "A7600C-20231215"

#define TIME_CONNECT 12000

#define Debug Serial

#define CALLING             1
#define LISTENING           2
#define IDLE                3

extern uint8_t call_incoming;
extern int Module_type;
extern char AT_Buff[1024];
extern int Sms_Process(char *info,char *content);

extern int answer;
extern char Http_res[256];
extern char URL_REQUEST[256];
extern char SimImei[20] ;// {0};
extern char ModuleImei[20] ;// {0};

extern char PhoneNum_Report[15];


extern int IsSendreport ;// 0;
extern int IsSendrequest ;//0;

extern uint8_t Http_err_cnt ;//0;
extern uint8_t wifi_err_cnt ;//0;
extern int Module_type ;// TYPE_NULL;

extern int statuscode;
extern int contentlength;

extern int ID_partner;
extern char Url[33];

extern int inPin;
extern int DtPw;

extern int   Callrequest;
extern char  CallPhone[20];
extern int   Calltime;
extern int   Delaytime ;

extern char Moduletype[20];
extern char ModuleInfo[100];
extern char Gen_th[5];

extern uint32_t tot_listen_time;
extern uint32_t tot_call_time;
extern uint32_t tot_call_cnt;
extern uint32_t tot_listen_cnt;

extern char sms_phone_call[15];
extern uint8_t st;
extern uint8_t se;
extern uint32_t System_Mode;
extern uint32_t Http_Delay_time;
extern uint32_t Sms_delay_time;
extern uint32_t system_delay_time;
extern uint32_t Start_time_t;
extern uint8_t Cpinready;

extern hw_timer_t *timer;

extern uint8_t Status_Reg ;
extern uint8_t Status_Next;
extern uint8_t IsLedon ;
extern uint8_t sLed_cnt;
extern uint32_t Led_Time;

extern uint32_t tot_call_default_time;
extern uint32_t tot_call_default_cnt ;

extern char call_str[50];


extern char Arr_phone[100];
extern char Arr_phone_parse[5][15];
extern int  Arr_phone_cnt;

extern volatile uint32_t btn_cnt;
extern uint8_t Phonenum_index ;


int Btn_scan(void);
/*-------------------user function-------------------------*/

void Button_task_start(void);
void Module_detect(void);
void Get_info_module(void);
int AT_Get_Phone_Activity_Status(void);
int Sms_Process(char *info,char *content);
int Get_value(char *des,char *scr,char *key);
void EEPROM_Process(void);
void Check_sim_ready(void);
void Watchdog_start(void);
void Send_report(char *sdt);
void Process_call(void);
int Sms_Send_result_call_default(char *sdt);

#endif
