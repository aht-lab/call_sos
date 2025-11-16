#include <Arduino.h>
#include "Esp32_define.h"
#include "Esp32_ftcEeprom.h"
#include <Update.h>

#include "Esp32_AT_Hal.h"
#include "Esp32_AT_Common.h"
#include "Esp32_AT_sms_call.h"
int answer;
uint8_t call_incoming =0;
char SimImei[20] = {0};
char ModuleImei[20] = {0};
char PhoneNum_Report[15];
int IsSendreport = 0;
int IsSendrequest =0;
int Module_type = TYPE_NULL;
int statuscode;
int contentlength;
int ID_partner =0;

char sms_phone_call[15];
uint8_t st=0;
uint8_t se=0;

char Url[33];
int inPin = 4;
int DtPw = 14;
int flg_dtpw = 0;
 
int   Callrequest =0;
char  CallPhone[20] = {0};
int   Calltime = 0;
int   Delaytime = 10000;

uint8_t Status_Reg  = IDLE;
uint8_t Status_Next = IDLE;
uint8_t IsLedon =0;
uint8_t sLed_cnt =0;
uint32_t Led_Time=0;

uint32_t Http_Delay_time = 0;
uint32_t System_Mode =0;
uint32_t Sms_delay_time =0;
uint32_t system_delay_time=0;
uint32_t Start_time_t =0;
uint32_t Send_report_time =0;

uint32_t tot_listen_time=0;
uint32_t tot_call_time=0;
uint32_t tot_call_cnt =0;
uint32_t tot_listen_cnt=0;

uint32_t tot_call_default_time=0;
uint32_t tot_call_default_cnt =0;

char Moduletype[20];
char ModuleInfo[100];
char Gen_th[5];
char PhoneNum_Report_t[20];

char call_str[50];

char Arr_phone[100] = {0};
char Arr_phone_parse[5][15] = {0};
int  Arr_phone_cnt = 0;
volatile  uint32_t btn_cnt =0;
uint8_t Phonenum_index = 0;
uint32_t Call_result;
int flag_sms_50d = 0;

xTaskHandle IO_task;
SemaphoreHandle_t  xMutex;

int Btn_scan(void)
{
    if(!digitalRead(inPin))
    {
      delay(30);
      if(!digitalRead(inPin))
      {
        while (!digitalRead(inPin));
        {
          timerWrite(timer,0);
          delay(1);
        }
        return 1;
      }
    }
    return 0;
}
void setup() {
  // put your setup code here, to run once:
  setCpuFrequencyMhz(80);
  
  Watchdog_start();
  xMutex = xSemaphoreCreateMutex();
  Debug.begin(115200);
  Debug.printf("------vesion: %s---clock: %d ,APB: %d --times compile: '%s'------\n",VERSION,getCpuFrequencyMhz(),getApbFrequency(), __TIME__);
  delay(1000);
  EEPROM_Process();
  //User_wifi_start();
  AT_Device_Init(115200);
 
  delay(1000);
  Module_detect();
  delay(500);
  Check_sim_ready();
  delay(500);
  delay(500);
  Get_info_module();
  delay(500); 
 
  
  Button_task_start(); /* task nut nhan*/
  delay(500); 
  sprintf(PhoneNum_Report_t,"\"%s\"",PhoneNum_Report);
  //FTP_Set_data_socket();
     pinMode(DtPw, INPUT_PULLUP);
     //pinMode(13,OUTPUT); //moi
     delay(100);
      LED_OFF;
      delay(100);
      LED_ON;
      delay(100);
      LED_OFF;
      delay(100);
      LED_ON;

}
uint8_t btn_cnt_tmp= 0;
void loop() {
  Status_Next = IDLE;
  detect_extpw();
  AT_Get_Phone_Activity_Status(); // nghe nếu có cuộc gọi tới
  delay(1);
  xSemaphoreTake(xMutex, portMAX_DELAY);
  btn_cnt_tmp = btn_cnt;
  xSemaphoreGive(xMutex); // release mutex
  if(btn_cnt_tmp %2)
  {
   
    LED_ON;
    delay(200);
    LED_OFF;
    delay(500);
    LED_ON;
    Debug.printf("start to number %d  \n",Phonenum_index);
    Callrequest = 2; // call to eeprom number
    sprintf(CallPhone,"%s",Arr_phone_parse[Phonenum_index]);
    Calltime = 3000;  // call 10s
    Process_call();
    delay(1000);
    if(Calltime > 0) // goi thanh cong
    {
        xSemaphoreTake(xMutex, portMAX_DELAY);
        btn_cnt = 2;    //end call
        xSemaphoreGive(xMutex); // release mutex
      
      LED_ON;
      delay(200);
      LED_OFF;
      delay(200);
      LED_ON;
      delay(200);
      LED_OFF;
      delay(200);
      LED_ON;
      Phonenum_index = 0;
    }
    else        //send sms
    {
      LED_ON;
      delay(500);
      LED_OFF;
      delay(500);
      LED_ON;
      delay(500);
      LED_OFF;
      delay(500);
      LED_ON;
      delay(500);
      LED_OFF;
      delay(500);
      LED_ON;
      char Phone_active[20];
      sprintf(Phone_active,"\"%s\"",Arr_phone_parse[Phonenum_index]);
     // Send_report(Phone_active);  // de lai tin nhan va goi toi so tiep theo
     char tmp_str[70];
     sprintf(tmp_str,"%sThang may gap su co, vui long kiem tra xu ly",Url);
     delay(100);
     Debug.printf("tmp_str: ");
     Debug.printf(tmp_str);
     
      AT_Sms_Send(Phone_active,tmp_str);
      Phonenum_index ++;
      if(Phonenum_index == Arr_phone_cnt)
      {
        Phonenum_index = 0;
      }
      
    }
  }
  {
    Callrequest = 0;
  }

  
  if(millis() > Sms_delay_time)
  {
    Start_time_t = millis();
    Debug.println("---------start process sms  ---------");
    int a = AT_Sms_Getlist();     //doc toan bo tin nhan va xu ly
    Debug.printf("has processed %d messages\n",a);
    Sms_delay_time = millis() + 30000; //delay 15s
    Debug.printf("-----------end process sms :%lu ----------\n",millis() -Start_time_t);
  }
  if(millis() > system_delay_time)  //hien thi thong tin he thong 
  {
    Debug.println("------------begin infor system  -------------");
    Debug.printf("[%lu][%d]: Call cnt: %d,call time: %d,lis_cnt: %d ,lis time: %d\n",millis(),ESP.getFreeHeap(),tot_call_cnt,tot_call_time,tot_listen_cnt,tot_listen_time);
    Debug.printf("tot_call_default_cnt: %d;tot_call_default_time: %d\n",tot_call_default_cnt,tot_call_default_time);
    system_delay_time = millis() + 60000; //delay 20s
    Debug.println("-----------end infor system  -----------------");

    Debug.println("-----------CAU HINH DIA CHI -----------------");
    Debug.printf("Dia chi: %s\n",Url);
  
  }

  if((millis() > 4250000000)&&(flag_sms_50d==0))
  {
    Debug.println("---------Gui SMS gia han SIM---------");
    flag_sms_50d = 1;
    char tmp_str[70];
    char Phone_main[20];
    sprintf(Phone_main,"\"%s\"",Arr_phone_parse[0]);
    sprintf(tmp_str,"%sTin nhan gia han SIM tu dong.",Url);
    AT_Sms_Send(Phone_main,tmp_str);

  }
  if(millis()<10000)
  {
    flag_sms_50d = 0;
  }

  if(IsSendreport >0)
  {
    Send_report(PhoneNum_Report_t);
    IsSendreport =0;
  }

}

void detect_extpw()
{
 pinMode(21,OUTPUT);
 
 if(digitalRead(DtPw)==LOW)
 {
  delay(10);
  if(flg_dtpw==0)
  {
    char tmp_str[70];
    flg_dtpw = 1;
    Serial.println("Mat dien");
     digitalWrite(21,HIGH);
    char Phone_main[20];
    sprintf(Phone_main,"\"%s\"",Arr_phone_parse[0]);
    
    sprintf(tmp_str,"%sHe thong mat dien",Url);
    //Debug.printf(tmp_str);
    
    AT_Sms_Send(Phone_main,tmp_str);
  } 
  
 }
 else
 {
  flg_dtpw = 0;
  digitalWrite(21,LOW);
 }
}
