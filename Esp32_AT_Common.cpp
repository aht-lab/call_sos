#include "Esp32_AT_Hal.h"
#include "Arduino.h"
#include "Esp32_AT_Common.h"
#include "Esp32_define.h"

uint8_t AT_Done =0;
uint8_t Cpinready =0;
/*specific type_of_moudle */

void __reset()
{
  pinMode(Reset_Pin,OUTPUT);
  digitalWrite(Reset_Pin,HIGH);
  delay(100);
  digitalWrite(Reset_Pin,LOW);
  delay(5000);
}

static void __disconnet()
{
  uint8_t i=0;
  for( i=0;i<10;i++)
  {
    if(At_Command((char *)"AT",(char *)"OK\r\n",5000)>0)
      return;
    delay(100);
  }

  AT_Write((uint8_t *)"+++",3);
  int n = 0,res=0;
	res = At_Command((char *)"ATH",(char *)"NO CARRIER",3000);
	while (res == 0) {
		n++;
		if (n > 5) {
      if(n>15)
			  ESP.restart();
			delay(1000);
			AT_Write((uint8_t *)"+++",3);
			delay(1000);
		}
		delay(1000);
		res = At_Command((char *)"ATH",(char *)"NO CARRIER",3000);
	}
}
/*
    khoi tao cac ham co ban cho sim 8000
*/
int AT_Device_Init(int baud)
{
  #if AT_DEBUG
    Debug.println("AT_Device_Init");
  #endif  
    AT_Port_Init(baud);
    int answer;
    uint8_t i=0;
    // for( i=0;i<10;i++)
    // {
    //   if(At_Command((char *)"AT",(char *)"OK\r\n",5000)>0)
    //     break;
    //   delay(20);
    // }
    __reset();
    __disconnet();
    for( i=0;i<10;i++)
    {
      if(At_Command((char *)"ATH",(char *)"OK\r\n",5000)>0)
        break;
      delay(20);
    }
    for(uint8_t i=0;i<10;i++)
    {
      if(At_Command((char *)"ATE0",(char *)"OK\r\n",5000)>0)
        break;
      delay(20);
    }
    for(uint8_t i=0;i<10;i++)
    {
      if(At_Command((char *)"AT+CSCS=\"GSM\"", (char *)"OK\r\n", 5000)>0)
        break;
      delay(20);
    }
    uint32_t st =  millis()+60000;
    while(millis() <st)
    {
        if(At_Command((char *)"AT+CREG=2",(char *)"OK\r\n",5000)> 0)
        break;
        delay(20);
    }

    do { 
      answer = At_Command((char *)"AT+CMGF=1", (char *)"OK\r\n",1000);
    } while(answer==0);          // Set SMS into text mode

    do { 
      answer = At_Command((char *)"AT+CNMI=2,0,2,0,0", (char *)"OK\r\n",1000);
    } while(answer==0);  // Set Message mode when receive new SMS
    return 1;
}

int AT_Get_Sim_IMEI(char *Imei) 
{
  AT_Send((char *)"AT+CIMI");
  uint8_t des[1024] = {0};
  if(AT_read_until(des,(char *)"OK\r\n",100,2000)>10)
  {
    if(strstr((char *)des,"OK"))
    {
      char *sub = strstr((char *)des+2,"\r\n");
      uint8_t len = strlen((char *)des+2)-strlen(sub);
      if((len <=0)|| (len >20))
        return -1;
      memcpy(Imei,des+2,len);
      uint8_t s;
      for(uint8_t i=0;i<len;i++)
      {
        s = Imei[i]-0x30;
        if(s>9)
          return -1;
      }
      return len;  //AT_Get_Sim_IMEI
    }
  }
  return -1;

}
int AT_Get_Module_IMEI(char *Imei) 
{
  AT_Send((char *)"AT+GSN");
  uint8_t des[1024] = {0};
  if(AT_read_until(des,(char *)"OK\r\n",100,2000)>10)
  {
    if(strstr((char *)des,"OK"))
    {
      char *sub = strstr((char *)des+2,"\r\n");
      uint8_t len = strlen((char *)des+2)-strlen(sub);
      if((len <=0)|| (len >20))
        return -1;
      memcpy(Imei,des+2,len);
      uint8_t s;
      for(uint8_t i=0;i<len;i++)
      {
        s = Imei[i]-0x30;
        if(s>9)
          return -1;
      }
      return len;
    }
  }
  return -1;
}

int AT_Get_Location(char *longitude,char *latitude)
{
  for(uint8_t i=0;i<3;i++)
  {
    if(Module_type == TYPE_SIM800L)
    {
        At_Command((char *)"AT+CGATT=1",(char *)"OK\r\n",2000);
        At_Command((char *)"AT+SAPBR=3,1,\"Contype\",\"GPRS\"",(char *)"OK",2000);
        At_Command((char *)"AT+SAPBR=3,1,\"APN\",\"www\"",(char *)"OK",5000);
        At_Command((char *)"AT+SAPBR=1,1",(char *)"OK\r\n",10000);
        At_Command((char *)"AT+SAPBR=2,1",(char *)"SAPBR: 1,1",10000);
        At_Command((char *)"AT+CLBSCFG=0,1",(char *)"OK\r\n",10000);
        int rsp =At_Command((char *)"AT+CLBS=1,1",(char *)"OK\r\n",10000);
        if(rsp >0)
        {
          AT_Getstring_index(longitude,(char *)AT_Buff,(char *)": ",1);
          if(AT_Getstring_index(latitude,(char *)AT_Buff,(char *)": ",2)>0)
            return rsp;
        }
        else
        {
          #if AT_DEBUG
          Debug.printf("AT_Getlocation fail\n");
          #endif
        }
    }
    delay(2000);
  }
  return -1;
}

int AT_Get_Cellid(char *Lac,char *Ci)
{
  if(At_Command((char *)"AT+CREG=2",(char *)"OK\r\n",5000)>0)
  {
    if(At_Command((char *)"AT+CREG?",(char *)"OK\r\n",5000))
    {
      AT_Getstring_index(Lac,AT_Buff,(char *)": ",2);
      AT_Getstring_index(Ci,AT_Buff,(char *)": ",3);
    }
    return 1;
  }
  return -1;
}
