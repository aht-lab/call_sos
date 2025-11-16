#include <Arduino.h>
#include "Esp32_define.h"
#include "Esp32_ftcEeprom.h"

#include <Update.h>

#include "Esp32_AT_Hal.h"
#include "Esp32_AT_Common.h"
#include "Esp32_AT_sms_call.h"
TaskHandle_t Task1;
const int wdtTimeout = 90000;  //time in ms to trigger the watchdog
hw_timer_t *timer = NULL;
int i_c = 0;
void IRAM_ATTR resetModule() {
  ets_printf("-----timer reboot------\n");
  esp_restart();
}

void Watchdog_start(void)
{
  
  timer = timerBegin(0, 80, true);                  //timer 0, div 80
  timerAttachInterrupt(timer, &resetModule, true);  //attach callback
  timerAlarmWrite(timer, wdtTimeout * 1000, false); //set time in us
  timerAlarmEnable(timer);   
  timerWrite(timer, 0);  
}

int Arr_phone_to_num();
void Module_detect(void){
  Module_type = TYPE_NULL;
  int cnt =3;
  while(cnt --)
  {
    if(AT_GetInfo(ModuleInfo))
    {
      if(strstr(ModuleInfo,"SIM800")) //SIM800
      {
        Module_type = TYPE_SIM800L;
        sprintf(Moduletype,"ESP32SIM800A"); 
        Debug.println("Detechted ESP32SIM800A");
        break;
      }
      else if(strstr(ModuleInfo,"UC15"))
      {
        Module_type = TYPE_UC15;
        sprintf(Moduletype,"ESP32UC15");
        Debug.println("Detechted ESP32UC15");
        break;
      }
      else if(strstr(ModuleInfo,"SIM5320"))
      {
        Module_type = TYPE_SIM5300E;
        sprintf(Moduletype,"ESP32SIM5300E");
        Debug.println("Detechted ESP32SIM5300E");
        break;
      }
      else if(strstr(ModuleInfo,"SIM7600"))
      {
        Module_type = TYPE_SIM7600E;
        sprintf(Moduletype,"ESP32SIM7600CE");
        Debug.println("Detechted ESP32SIM7600CE");
        break;
      }
      else if(strstr(ModuleInfo,"A7600C"))
      {
        Module_type = TYPE_SIM7600E;
        sprintf(Moduletype,"ESP32SIM7600CE");
        Debug.println("Detechted ESP32SIM7600CE");
        break;
      }
      else
      {
        Debug.printf("Cant't not detect : %s\n",Moduletype);
      }
    }
    delay(3000);
  }
  if(Module_type == TYPE_NULL)
    ESP.restart();
}


extern SemaphoreHandle_t  xMutex;

static void Btn_task( void * pvParameters ){
  pinMode(inPin, INPUT_PULLUP);
  pinMode(LED,OUTPUT);
  pinMode(SPK,OUTPUT);
  uint32_t btn_cnt_tmp =0;
 for(;;)
  {
    if(Btn_scan())
    {
      xSemaphoreTake(xMutex, portMAX_DELAY);
       btn_cnt_tmp = btn_cnt; // cap nhat trang thai hien tai do co thể đã bị thay đổi khi gọi thành công
      xSemaphoreGive(xMutex); // release mutex
      btn_cnt_tmp++;
      LED_OFF;
      delay(100);
      LED_ON;
      delay(100);
      LED_OFF;
      if(btn_cnt_tmp %2)
      {     
             //Serial2.println("ATH");delay(500);
            Debug.printf("call call \n");
             LED_ON;
             SPK_ON;
              delay(300);
             SPK_OFF;
             Serial2.println("AT+CCMXPLAY=\"C:/sos.wav\",0,0");
             delay(5000);
             
            Phonenum_index = 0;
            
      }   
      else
      {
            delay(100);
            LED_ON;
            delay(100);
            LED_OFF;
            SPK_ON;delay(300);
            SPK_OFF;
            Debug.printf("end call aaa \n");
            Serial2.println("AT+CHUP");
            delay(100);
            Phonenum_index = 0;
            //At_Command((char *)"ATH",(char *)"OK",1000);
            Serial2.println("AT+CHUP");
            delay(100);
            LED_ON;
            delay(100);
            LED_OFF;
            delay(100);
            LED_ON;
            delay(100);
            LED_OFF;
            delay(100);
            LED_ON;
            delay(100);
            LED_OFF;
            delay(100);
            LED_ON;
            delay(100);
            LED_OFF;
            delay(500);
            LED_ON;
            Phonenum_index = 0;
           // ESP.restart();
      }
      xSemaphoreTake(xMutex, portMAX_DELAY);
       btn_cnt = btn_cnt_tmp;
      xSemaphoreGive(xMutex); // release mutex
      
    }
    delay(1);
  }
  
}

extern xTaskHandle IO_task;


void Button_task_start(void)
{
  xTaskCreate(
                    Btn_task,   /* Task function. */
                    "Btn_task",     /* name of task. */
                    4096,       /* Stack size of task */
                    NULL,        /* parameter of the task */
                    1,           /* priority of the task */
                    &IO_task);                        
}


void Get_info_module(void)
{
   pinMode(SPK,OUTPUT);
    int  cnt =3;
    while(1)
    {
        if(AT_Get_Module_IMEI(ModuleImei)>0)
        {
          Debug.println("ModuleImei: "+(String)ModuleImei);
          break;
        } 
        cnt--;
        if(cnt ==0)
          ESP.restart();
        delay(2000);
    }
    cnt =3;
    while(1)
    {
        if(AT_Get_Sim_IMEI(SimImei)>0)
        {
          Debug.println("SimImei: "+(String)SimImei);
            SPK_ON; delay(300);
          SPK_OFF;delay(300);
          SPK_ON; delay(300);
          SPK_OFF;delay(300);
          break;
        }
        cnt--;
        if(cnt ==0)
          ESP.restart();
        delay(2000);
    }
    if((strlen(ModuleImei)<9) || (strlen(SimImei)<9))
    {    
      ESP.restart();
    }
    At_Command((char *)"AT+CSQ",(char *)"OK\r\n",2000);
}
int AT_Get_Phone_Activity_Status(void)
{
  if(At_Command_nodebug((char *)"AT+CPAS",(char *)"OK\r\n",5000))
  {
    if(strstr(AT_Buff,(char *)"CPAS: 0"))
      return 0;
    else if(strstr(AT_Buff,(char *)"CPAS: 1"))
      return 1;
    else if(strstr(AT_Buff,(char *)"CPAS: 2"))
      return 2;
    else if((strstr(AT_Buff,(char *)"CPAS: 3"))|| (strstr(AT_Buff,(char *)"CPAS: 4")))   //Ringing
    {
      LED_ON;  //trong lúc nghe led sẽ sáng

      Debug.println("call detected");
      uint8_t tmp[256] = {0};
      uint8_t i =0;
      for( i=0;i<10;i++)
      {
        if(At_Command((char *)"ATA",(char *)"OK",1000) > 0)
        {
//          btn_cnt=1;
//          LED_OFF;delay(500);
//          LED_ON;
//          Phonenum_index = 0;
          break;
        }
        else
        {
          Debug.printf("ATA FAIL call: %s \n",AT_Buff);
          i_c = 1;
//           btn_cnt=1;
//          LED_OFF;delay(500);
//          LED_ON;
        }
        delay(700);
      }
      uint8_t incall =0;
      if(i>=10)
      {
        if(At_Command_nodebug((char *)"AT+CPAS",(char *)"OK\r\n",5000))
        {
          if(strstr(AT_Buff,(char *)"CPAS: 4"))
          {
            incall =1;
          }
        }
      }
      else
      {
        incall =1;
      }
      if(incall == 1)
      {
          Status_Next = LISTENING;
          Debug.println("call start");
          
          Calltime = millis();
          AT_read_until(tmp,(char *)"CARRIER",256,20*60*1000);
        //  AT_read_until(tmp,(char *)"CARRIER",256,1*60*1000);
          Calltime = millis() - Calltime;
          Calltime = Calltime/1000;
          tot_listen_time +=Calltime;
          tot_listen_cnt++;
          Debug.printf("time lissten: %d ms,%s\n",Calltime,tmp);
        
      }
      LED_OFF;  // nghe xong tắt led
      delay(500);
      LED_ON;
      return 3;
     
  
    }
//    else if(strstr(AT_Buff,(char *)"CPAS: 4")) //Call in progress
//    { 
//      Debug.printf("CPAS: 4\n");
//      uint8_t cnt =5;
//      while(cnt --)
//      {
//        if(AT_Call_Hangup()>0)
//        {
//        Debug.printf("ATA_DBG_4\n");
//          break;
//        }
//      }
//      return 4;
//    }
//    
    else
    {
     Debug.printf("ATA_DBG_5\n");
      return 5;
    }
  }
  return -1;
  
}


int Get_value(char *des,char *scr,char *key)
{
  char *start = strstr(scr,key);
  if(start == NULL)
    return -1;
  char *end  = strstr(start,";");
  if(end == NULL)
    return -1;
  int size = (int)end -(int)start-strlen(key); 
  if (size >0)
    memcpy(des,start+strlen(key),size);
  else
    return -2;
  des[size]=0;
  return size;
}

void Send_report(char *sdt)
{
  char tmp[256];
  //char call_default[50]={0};
  // Eeprom_Get_call_default(call_default);
  // AT_Get_Location(longitude,latitude);
  // AT_Get_Cellid(Lac,Ci);
  int s = sprintf(tmp,"1: %s,2: %s,3: %s,4: %s,5: %s",Arr_phone_parse[0],Arr_phone_parse[1],Arr_phone_parse[2],Arr_phone_parse[3],Arr_phone_parse[4]);
 
  //int s = sprintf(tmp,"Thang may gap su co, vui long kiem tra xu ly",Arr_phone_parse[0],Arr_phone_parse[1],Arr_phone_parse[2],Arr_phone_parse[3],Arr_phone_parse[4]);
  Debug.printf("send %d byte: %s TO %s:",s,tmp,sdt);
  // tot_call_default_cnt =0;
  // tot_call_default_time =0;
  AT_Sms_Send(sdt,tmp);
}

void Send_report2(char *sdt)
{
  char tmp[256];
  int s = sprintf(tmp,"%s: Da cap nhat dia chi",Url);
  Debug.printf("%s: Da cap nhat dia chi",Url);
  AT_Sms_Send(sdt,tmp);
}


int Sms_Send_result_call_default(char *sdt)
{
  char tmp[256];
  Eeprom_Get_call_default(call_str);
  int s = sprintf(tmp,"[%lu]: %s %d; %d;",millis(),call_str,tot_call_default_cnt,tot_call_default_time);
  Debug.printf("send %d byte: %s TO %s:",s,tmp,sdt);
  return AT_Sms_Send(sdt,tmp);
}
int Sms_Process(char *info,char *content)
{
  char valtmp[50];
  char number[30];
  int Num_ready =0;
  int send_report_sms =0;
  if(AT_Getstring_index(number,info,(char *)": ",2)>0)
  {
    Num_ready =1;
  }
  AT_Getstring_index(valtmp,info,(char *)": ",0); // sms index
  int index = atoi(valtmp);
  Debug.printf("AT_delete_Sms: %d\n",index);
  AT_Sms_Delele(index,0);
  if(strstr(content,"status?"))
  {
      //Send_report(number);
      send_report_sms =1;
  }
  else if(strstr(content,"PHONE: "))
  {
    Eeprom_Set_string_multi_phoneNum(content);
    Eeprom_Get_string_multi_phoneNum(Arr_phone);
    Debug.printf("Arr_phone: %s\n",Arr_phone);
    Arr_phone_cnt  = Arr_phone_to_num();
    send_report_sms = 1;
    //EEPROM_Process();
  }
  else if(strstr(content,"DIACHI: "))
  {
    int length_add = strlen(content);
   // Debug.print(length_add);
    char target[length_add-12]; 
    strncpy(target, content + 8, length_add-4);
     int lght_tg = strlen(target);
     target[lght_tg] = ' ';
     target[lght_tg-1] = '>';
     target[lght_tg-2] = '-';
     target[lght_tg-3] = '<';
//       for(int i=lght_tg;i>=lght_tg-4;i--)
//        {
//          target[i] = ' ';
//        }
    Debug.printf("Dia chi: %s\n",target);
   
    send_report_sms = 2;
    Eeprom_Set_Url(target);
    Eeprom_Get_Url(Url);
  }
  
//   else if(Get_value(valtmp,content,(char *)"server:")>0)
//   {
//     sprintf(Url,"%s",valtmp);
//     Debug.printf("Url new: %s\n",Url);
//     Eeprom_Set_Url(Url);
//       send_report_sms =1;
//   }
  // else if(Get_value(valtmp,content,(char *)"reset")>0)
  // {
  //     send_report_sms =1;
  //     ESP.restart();
  // }
  // else if(Get_value(valtmp,content,(char *)"p:")>0)
  // {
  //   ID_partner = atoi(valtmp);
  //   Eeprom_Set_IDpartner(ID_partner);
  //   Debug.printf("ID_partner new: %d\n",Eeprom_Get_IDpartner());
  //     //sprintf(tmp,"Id: %d ;Url: %s;Wifi : %d,%s,%s",ID_partner,Url,Wifi_status,Wifi_Ssid,Wifi_Pass);
  //     send_report_sms =1;
  //   //return 1;
  // }
  // else if(Get_value(valtmp,content,(char *)"wifi:")>0)
  // {
  //   char ssid_new[33];
  //   char pass_new[65];
  //   if(Get_value(ssid_new,content,(char *)"ssid:")>0)
  //     if(Get_value(pass_new,content,(char *)"pass:")>0)
  //     {
  //       sprintf(Wifi_Ssid,"%s",ssid_new);
  //       sprintf(Wifi_Pass,"%s",pass_new);
  //       Eeprom_Set_Ssid_Pass(Wifi_Ssid,Wifi_Pass);
  //       send_report_sms =1;
  //       if(strstr(valtmp,"on"))
  //       {
  //         Wifi_status =1;
  //         Eeprom_Set_Wifi_status(Wifi_status);
  //         Debug.printf("turn on Wifi: %s,%s\n",Wifi_Ssid,Wifi_Pass);
  //         WiFi.begin(Wifi_Ssid, Wifi_Pass);
  //       }
  //       else if(strstr(valtmp,"off"))
  //       {
  //         Wifi_status =0;
  //         Eeprom_Set_Wifi_status(0);
  //         Debug.printf("turn off Wifi new: %s,%s\n",Wifi_Ssid,Wifi_Pass);
  //         WiFi.disconnect();
  //       }
  //       else
  //         Debug.printf("sms set wifi error\n");
        
  //     }
  // }
  // else if(Get_value(valtmp,content,(char *)"sdt:")>0)
  // {
  //   char pre[15];
  //   if(strlen(valtmp)<12)
  //   {
  //     sprintf(pre,"%s",PhoneNum_Report);
  //     sprintf(PhoneNum_Report,"%s",valtmp);
  //     Eeprom_Set_phoneNum(PhoneNum_Report);
  //     send_report_sms =1;
  //     Debug.printf("change phone from %s to %s",pre,PhoneNum_Report);
  //   }
  //   else
  //   {
  //      Debug.printf("change phone err: %s\n",valtmp);
  //   }
  // }
  // else if(Get_value(valtmp,content,(char *)"sc:")>0)
  // {
  //   sprintf(sms_phone_call,"%s",valtmp);
  //   if(Get_value(valtmp,content,(char *)"st:")>0)
  //   {
  //     st = atoi(valtmp);
  //     if(Get_value(valtmp,content,(char *)"se:")>0)
  //     {
  //       se = atoi(valtmp);
  //     }
  //   }
    
  //   sprintf(call_str,"%smode:%d;",content,System_Mode);
  //   Eeprom_Set_call_default(call_str);
  //   Debug.printf("set Num_Phone: %s,st: %d,se: %d\n",sms_phone_call,st,se);
  //   send_report_sms =1;
  // }
  // else  if(Get_value(valtmp,content,(char *)"mode:")>0)
  // {
  //   System_Mode = atoi(valtmp);
  //   sprintf(call_str,"sc:%s;st:%d;se:%d;mode:%d;",sms_phone_call,st,se,System_Mode);
  //   Eeprom_Set_call_default(call_str);
  //   send_report_sms =1;
  // }
  else
  {
    Debug.printf("The message %d is invalid\n",index);
  }
  if((send_report_sms == 1)&&(Num_ready>0) )
  {
    Send_report(number);
  }
  if((send_report_sms == 2)&&(Num_ready>0) )
  {
    Send_report2(number);
  }
  return -1;
}

//-------



int Arr_phone_to_num()
{
  uint8_t i=0;
  Arr_phone_parse[0][0] = 0;
  Arr_phone_parse[1][0] = 0;
  Arr_phone_parse[2][0] = 0;
  Arr_phone_parse[3][0] = 0;
  Arr_phone_parse[4][0] = 0;
  for(i=0;i<5;i++)
  {
    if( AT_Getstring_index(Arr_phone_parse[i],Arr_phone,(char *)": ",i) == 1)
    {
      Debug.printf("phone %i: %s\n",i,Arr_phone_parse[i]);
    }
    else
    {
      break;
    }
  }
  return i;
}

void EEPROM_Process(void)
{
    Eeprom_Init();  
    if(!Eeprom_Is_Init_Value())
    {
      Debug.printf("set default all\n");
       Eeprom_Set_Ssid_Pass((char *)SSID_DEFAULT,(char *)PASS_DEFAULT);      //defaule wifi
       Eeprom_Set_string_multi_phoneNum((char *)ARRAY_PHONE);
      // Eeprom_Set_IDpartner(ID_DEFAULT);
       Eeprom_Set_Url((char *)URL_DEFAULT);    
      // Eeprom_Set_phoneNum((char *)PHONE_DEFAULT); 
      // Eeprom_Set_Wifi_status(STATUS_WIFI_DEFALUT);
      // Eeprom_Set_call_default((char *)CALL_DEFAULT);
      // Eeprom_Set_result_call(0,0);
      Set_Eeprom_Is_Init_Value();
    }
    else
    {
       Debug.printf("eeprom was setup\n");
    }
    
    Eeprom_Get_string_multi_phoneNum(Arr_phone);
   
    Arr_phone_cnt  = Arr_phone_to_num();
     Debug.printf("Arr_phone_cnt: %d, Arr_phone: %s\n",Arr_phone_cnt,Arr_phone);
    // char valtmp[50];
    // Eeprom_Get_call_default(call_str);
    // if(Get_value(valtmp,call_str,(char *)"sc:")>0)
    // {
    //   sprintf(sms_phone_call,"%s",valtmp);
    //   if(Get_value(valtmp,call_str,(char *)"st:")>0)
    //   {
    //     st = atoi(valtmp);
    //     if(Get_value(valtmp,call_str,(char *)"se:")>0)
    //     {
    //       se = atoi(valtmp);
    //     }
    //     if(Get_value(valtmp,call_str,(char *)"mode:")>0)
    //     {
    //       System_Mode = atoi(valtmp);
    //     }
    //   }
    // }
    // Eeprom_Get_result_call(&tot_call_default_cnt,&tot_call_default_time);
    // Debug.printf("sms_phone_call: %s,st: %d,se: %d;System_Mode: %d;cnt: %d,tim: %d\n",sms_phone_call,st,se,System_Mode,tot_call_default_cnt,tot_call_default_time);
    // Eeprom_Get_phoneNum(PhoneNum_Report);
    // Debug.printf("PhoneNum_Report: %s\n",PhoneNum_Report);
    // ID_partner = Eeprom_Get_IDpartner();
    // Wifi_status = Eeprom_Get_Wifi_status();
    // Eeprom_Get_Ssid(Wifi_Ssid);
    // Eeprom_Get_Password(Wifi_Pass);
     Eeprom_Get_Url(Url);

    // if((strlen(Wifi_Ssid) == 0) ||(strlen(Wifi_Pass) == 0))
    // {
    //     sprintf(Wifi_Ssid,SSID_DEFAULT);
    //     sprintf(Wifi_Pass,PASS_DEFAULT);
    //     Eeprom_Set_Ssid_Pass(Wifi_Ssid,Wifi_Pass); 
    // }
}

void Process_call(void)
{

  
  if(Callrequest > 0)
  {
      if(Callrequest == 1)
      {
        Debug.printf("Call from http request\n");
      }
      else if(Callrequest == 2)
      {
        Debug.printf("Call from eeprom request\n");
      }
      Debug.printf("start call: %s in %d s\n",CallPhone,Calltime);
      int ctry = 3;
      while(ctry --)
      {
        if(AT_Call_To(CallPhone) >0)   //thuc hien cuoc goi
            break;
        delay(100);
      }
      if(!ctry) 
      {
        Debug.printf("call : %s fail \n",CallPhone);  // khong the thuc hien cuoc goi
        Check_sim_ready();
      }
      else  //call ok
      {
          Status_Next = CALLING;
          int res;
          if(Module_type == TYPE_SIM7600E)
          {
            res = AT_SIM7600_call_Waitresult(Calltime);
          }
          else{
            Debug.printf("delay for connect: %d ",TIME_CONNECT);
            delay(TIME_CONNECT);  // delay for connect
            res = AT_call_Waitresult(Calltime);
            
          }
          if(res >0)
          {
              Calltime = res/1000;
              Debug.printf("Call ok:%d s\n",Calltime);
              if(Callrequest == 1)
              {
                tot_call_time +=Calltime;
                tot_call_cnt++;
              }
              else if(Callrequest == 2)
              {
                tot_call_default_time +=Calltime;
                tot_call_default_cnt++;
                Eeprom_Set_result_call(tot_call_default_cnt,tot_call_default_time);
              }
          }
          else
          {
              Calltime= 0;
          }
      }
      Callrequest =0;
  }
}




void Check_sim_ready(void)
{
  if(At_Command((char *)"AT+CPIN?",(char *)"+CPIN: READY\r\n",5000)> 0)
  {
    Cpinready =1;
    return ;
  } 
  else
  {
    if(Module_type == TYPE_UC15)
      At_Command((char *)"AT+QPOWD",(char *)"OK\r\n",5000);// < 0) // quectel
    else  if(Module_type == TYPE_SIM7600E)
      At_Command((char *)"AT+CFUN=6",(char *)"OK\r\n",5000);// < 0) // sim7600
    else
      At_Command((char *)"AT+CPOWD=1",(char *)"POWER DOWN",5000);       // simcom
    for(uint8_t i=30;i>0;i--)
    {
      Debug.printf("Esp will be reset affter %d s\n",i);
      if(At_Command((char *)"AT",(char *)"OK\r\n",1000)>0)
        break;
    }
    ESP.restart();
  }
}
