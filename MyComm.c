
#include <MyComm.h>
#include <sim_800_gprs.c>
#include <I2CROM.c>
#include <String.h>

unsigned int8 count = 0;
/*----------------------------------------------------------------------------*/
void Send_address_power_meter (unsigned int32 time)
{
   unsigned int32 time_send;
   time_send = Time_stick();
   /* Doc du lieu tu cac thanh ghi Modbus doi voi loai cong to 1 & 3 pha: Modbus add: 0x01. Funtion: 04, Baudrate: 9600 */
   if((time_send > 0)&&(count == 0)){
      send_data_test(DATS,sprintf(DATS,"WAIT FOR READ: VOLT!"));
      send_data_modbus_F04(0x01,0x00,Volts_L,0x02);Read_data_power_meter(Volts_L);count = 1;
      MyCSQ = AT_CSQ();if(MyCSQ <= 31)Check_CSQ(MyCSQ);}
   if((time_send > time)&&(count == 1)){
      send_data_test(DATS,sprintf(DATS,"WAIT FOR READ: AMPS!"));
      send_data_modbus_F04(0x01,0x00,Amps_L,0x02);Read_data_power_meter(Amps_L);count = 2;
      MyCSQ = AT_CSQ();if(MyCSQ <= 31)Check_CSQ(MyCSQ);}
   if((time_send > 2*time)&&(count == 2)){
      send_data_test(DATS,sprintf(DATS,"WAIT FOR READ: WATT!"));
      send_data_modbus_F04(0x01,0x00,Watts_L,0x02);Read_data_power_meter(Watts_L);count = 3;
      MyCSQ = AT_CSQ();if(MyCSQ <= 31)Check_CSQ(MyCSQ);}
   if((time_send > 3*time)&&(count == 3)){
      send_data_test(DATS,sprintf(DATS,"WAIT FOR READ: VAR!"));
      send_data_modbus_F04(0x01,0x00,VAr_L,0x02);Read_data_power_meter(VAr_L);count = 4;
      MyCSQ = AT_CSQ();if(MyCSQ <= 31)Check_CSQ(MyCSQ);}
   if((time_send > 4*time)&&(count == 4)){
      send_data_test(DATS,sprintf(DATS,"WAIT FOR READ: KWH!"));
      send_data_modbus_F04(0x01,KWH_H,KWH_L,0x02);Read_data_power_meter(KWH_L);count = 5;
      MyCSQ = AT_CSQ();if(MyCSQ <= 31)Check_CSQ(MyCSQ);}
   if((time_send > 5*time)&&(count == 5)){
      send_data_test(DATS,sprintf(DATS,"WAIT FOR READ: KVARH!"));
      send_data_modbus_F04(0x01,KVARH_H,KVARH_L,0x02);Read_data_power_meter(KVARH_L);count = 6;
      MyCSQ = AT_CSQ();if(MyCSQ <= 31)Check_CSQ(MyCSQ);}
   if((time_send > 6*time)&&(count == 6))
   {
      MyCSQ = AT_CSQ();if(MyCSQ <= 31)Check_CSQ(MyCSQ);
      Volt_meter = convert_read_powermeter_to_dec(Sign,Buffer_Volts[4],Buffer_Volts[5],Buffer_Volts[6],Buffer_Volts[7]);
      send_data_test(DATS, sprintf(DATS,"Reg Vol %X.%X.%X.%X",Buffer_Volts[4],Buffer_Volts[5],Buffer_Volts[6],Buffer_Volts[7]));
      
      Current_meter = convert_read_powermeter_to_dec(Sign,Buffer_Amps[4],Buffer_Amps[5],Buffer_Amps[6],Buffer_Amps[7]);
      send_data_test(DATS, sprintf(DATS,"Reg Cur %X.%X.%X.%X",Buffer_Amps[4],Buffer_Amps[5],Buffer_Amps[6],Buffer_Amps[7]));
      
      Power_meter = convert_read_powermeter_to_dec(Sign,Buffer_Watts[4],Buffer_Watts[5],Buffer_Watts[6],Buffer_Watts[7]);
      
      Energy_meter = convert_read_powermeter_to_dec(Sign,Buffer_KWH[4],Buffer_KWH[5],Buffer_KWH[6],Buffer_KWH[7]);
      send_data_test(DATS, sprintf(DATS,"Reg ener %X.%X.%X.%X",Buffer_KWH[4],Buffer_KWH[5],Buffer_KWH[6],Buffer_KWH[7]));
      
      count1 = Volt_meter/1000;
      count2 = (Volt_meter%1000)/100;
      count3 = ((Volt_meter%1000)%100)/10;
      count4 = ((Volt_meter%1000)%100)%10;
      
      count5 = Current_meter/1000;
      count6 = (Current_meter%1000)/100;
      count7 = ((Current_meter%1000)%100)/10;
      count8 = ((Current_meter%1000)%100)%10;
      
      count9 = Power_meter/1000;
      count10 = (Power_meter%1000)/100;
      count11 = ((Power_meter%1000)%100)/10;
      count12 = ((Power_meter%1000)%100)%10;
      
      count13 = Energy_meter/1000;
      count14 = (Energy_meter%1000)/100;
      count15 = ((Energy_meter%1000)%100)/10;
      count16 = ((Energy_meter%1000)%100)%10;
      
      send_data_test(DATS, sprintf(DATS,"Power meter V:%d%d%d.%d(V) I:%d%d%d.%d(A) P:%d%d%d.%d(W) E:%d%d%d.%d (Wh)",count1,count2,count3,count4,count5,count6,count7,count8,count9,count10,count11,count12,count13,count14,count15,count16));
      count = 7;
      
      send_data_test(DATS, sprintf(DATS,"CSQ: %2d",MyCSQ));
   }
   if((time_send > 7*time)&&(count == 7)){set_timer45(0);count = 0;TimeSendDataServer++;}
   if(TimeSendDataServer > 1)
   {
      send_data_test(DATS,sprintf(DATS,"START SEND DATA TO SERVER!"));
      send_automatic_powermeter();
      TimeSendDataServer = 0;
   }
}
/*----------------------------------------------------------------------------*/
void Check_CSQ (unsigned char data_CSQ)
{
   if(data_CSQ <= 31)
   {
      if(data_CSQ == 0)
      {
         output_low(LED1);
         output_low(LED2);
         output_low(LED3);
         output_low(LED4);
      }
      if(data_CSQ > 0&&data_CSQ <= 8)
      {
         output_low(LED1);
         output_low(LED2);
         output_low(LED3);
         output_high(LED4);
      }
      if(data_CSQ > 8&&data_CSQ <= 16)
      {
         output_low(LED1);
         output_low(LED2);
         output_high(LED3);
         output_high(LED4);
      }
      if(data_CSQ > 16&&data_CSQ <= 24)
      {
         output_low(LED1);
         output_high(LED2);
         output_high(LED3);
         output_high(LED4);
      }
      if(data_CSQ > 24&&data_CSQ <= 31)
      {
         output_high(LED1);
         output_high(LED2);
         output_high(LED3);
         output_high(LED4);
      }
      
      if(data_CSQ > 40) reset_cpu();
   }
}
/*----------------------------------------------------------------------------*/
void Read_data_power_meter (unsigned char type)
{
   unsigned char num;
   output_low(RS485_DTE); 
   while(kbhit(COM_A))
   {
      for(num = 0;num < 10;num ++)
      {
         if(type == Volts_L)Buffer_Volts[num] = getchar(COM_A);
         if(type == Amps_L)Buffer_Amps[num] = getchar(COM_A);
         if(type == Watts_L)Buffer_Watts[num] = getchar(COM_A);
         if(type == VAr_L)Buffer_VAr[num] = getchar(COM_A);
         if(type == KWH_L)Buffer_KWH[num] = getchar(COM_A);
         if(type == KVARH_L)Buffer_KVARH[num] = getchar(COM_A);
      }
   }
}
/*----------------------------------------------------------------------------*/
void send_data_modbus_F04(int8 slave, int8 First_regis, int8 Second_regis,int8 leght)
{
   unsigned int16 crc_send;;
   unsigned int8 num;
   Tx_buffer[0] = slave;
   Tx_buffer[1] = 0x04;
   Tx_buffer[2] = First_regis;
   Tx_buffer[3] = Second_regis;
   Tx_buffer[4] = 0x00;
   Tx_buffer[5] = leght;
   crc_send = check_crc_data(Tx_Buffer,6);
   Tx_buffer[6] = (unsigned int8)((crc_send >> 8)&0x00ff);
   Tx_buffer[7] = (unsigned int8)(crc_send&0x00ff);
   output_high(RS485_DTE);
   for(num = 0; num < 8; num++)
   {
      putchar(Tx_Buffer[num],COM_A);
   }
   delay_us(6666);
   output_low(RS485_DTE); 
}
/*----------------------------------------------------------------------------*/
unsigned int32 Time_stick (void)
{
   unsigned int32 data;
   data = get_timer45();
   data = data*1.6;
   return(data); 
   
}
/*----------------------------------------------------------------------------*/
void Init_timer45 (unsigned char time)
{
   setup_timer4(TMR_INTERNAL|TMR_DIV_BY_8|TMR_32_BIT );
   setup_timer5(TMR_INTERNAL|TMR_DIV_BY_8);
   set_timer45(time);
}
/*----------------------------------------------------------------------------*/
typedef union {
   unsigned int32 data_int;
   float data_float;
}ieee_t;

unsigned int32 convert_read_powermeter_to_dec (char dot, int32 dat1,int32 dat2,int32 dat3,int32 dat4)
{
   ieee_t data;
   data.data_int = dat1 << 24 | dat2 << 16 | dat3 << 8 | dat4;
   send_data_test(DATS, sprintf(DATS,"value convert is %.3f", data.data_float));
   return (unsigned int32) (data.data_float*10);
}
/*----------------------------------------------------------------------------*/
void send_data_test (unsigned char *data, unsigned char lengt)
{
   unsigned char num;
   for(num = 0;num < lengt;num ++)
   {
      putchar(data[num],COM_C);
   }
   putchar(0x0D,COM_C);
}
/*----------------------------------------------------------------------------*/
void convert_dec_to_string (char type,unsigned int16 dat)
{
   char DATC1[2];
   char DATC2[2];
   char DATC3[2];
   char DATC4[2];
   unsigned char DatH,DatL,DatH_H,DatH_L,DatL_H,DatL_L;
   DatH = (dat>>8)&0x00ff;
   DatL = dat&0x00ff;
   
   DatH_H = (DatH>>4)&0x0F;
   DatH_L = DatH&0x0F;
   
   DatL_H = (DatL>>4)&0x0F;
   DatL_L = DatL&0x0F;  
   
   switch (DatH_H)
   {
      case 0:{DATC1 = "0";break;}
      case 1:{DATC1 = "1";break;}
      case 2:{DATC1 = "2";break;}
      case 3:{DATC1 = "3";break;}
      case 4:{DATC1 = "4";break;}
      case 5:{DATC1 = "5";break;}
      case 6:{DATC1 = "6";break;}
      case 7:{DATC1 = "7";break;}
      case 8:{DATC1 = "8";break;}
      case 9:{DATC1 = "9";break;}
      case 10:{DATC1 = "A";break;}
      case 11:{DATC1 = "B";break;}
      case 12:{DATC1 = "C";break;}
      case 13:{DATC1 = "D";break;}
      case 14:{DATC1 = "E";break;}
      case 15:{DATC1 = "F";break;}
   }
   switch (DatH_L)
   {
      case 0:{DATC2 = "0";break;}
      case 1:{DATC2 = "1";break;}
      case 2:{DATC2 = "2";break;}
      case 3:{DATC2 = "3";break;}
      case 4:{DATC2 = "4";break;}
      case 5:{DATC2 = "5";break;}
      case 6:{DATC2 = "6";break;}
      case 7:{DATC2 = "7";break;}
      case 8:{DATC2 = "8";break;}
      case 9:{DATC2 = "9";break;}
      case 10:{DATC2 = "A";break;}
      case 11:{DATC2 = "B";break;}
      case 12:{DATC2 = "C";break;}
      case 13:{DATC2 = "D";break;}
      case 14:{DATC2 = "E";break;}
      case 15:{DATC2 = "F";break;}
   }
   switch (DatL_H)
   {
      case 0:{DATC3 = "0";break;}
      case 1:{DATC3 = "1";break;}
      case 2:{DATC3 = "2";break;}
      case 3:{DATC3 = "3";break;}
      case 4:{DATC3 = "4";break;}
      case 5:{DATC3 = "5";break;}
      case 6:{DATC3 = "6";break;}
      case 7:{DATC3 = "7";break;}
      case 8:{DATC3 = "8";break;}
      case 9:{DATC3 = "9";break;}
      case 10:{DATC3 = "A";break;}
      case 11:{DATC3 = "B";break;}
      case 12:{DATC3 = "C";break;}
      case 13:{DATC3 = "D";break;}
      case 14:{DATC3 = "E";break;}
      case 15:{DATC3 = "F";break;}
   }
   switch (DatL_L)
   {
      case 0:{DATC4 = "0";break;}
      case 1:{DATC4 = "1";break;}
      case 2:{DATC4 = "2";break;}
      case 3:{DATC4 = "3";break;}
      case 4:{DATC4 = "4";break;}
      case 5:{DATC4 = "5";break;}
      case 6:{DATC4 = "6";break;}
      case 7:{DATC4 = "7";break;}
      case 8:{DATC4 = "8";break;}
      case 9:{DATC4 = "9";break;}
      case 10:{DATC4 = "A";break;}
      case 11:{DATC4 = "B";break;}
      case 12:{DATC4 = "C";break;}
      case 13:{DATC4 = "D";break;}
      case 14:{DATC4 = "E";break;}
      case 15:{DATC4 = "F";break;}
   }
   if(type == 2)sprintf(DATC,"%s%s",&DATC3,&DATC4);
   if(type == 3)sprintf(DATC,"%s%s%s",&DATC2,&DATC3,&DATC4);
   if(type == 4)sprintf(DATC,"%s%s%s%s",&DATC1,&DATC2,&DATC3,&DATC4);
}
/*----------------------------------------------------------------------------*/
void write_data_to_string (int16 voltc, int16 currc, int16 powerc, int32 energy)
{
   unsigned int16 ener_H,ener_L;
   ener_H = (energy>>16)&0x0000ffff;
   ener_L = energy&0x0000ffff;
   convert_dec_to_string(3,voltc);   sprintf(VOLT,"%s",&DATC);
   convert_dec_to_string(3,currc);   sprintf(AMPE,"%s",&DATC);
   convert_dec_to_string(4,powerc);  sprintf(POWER,"%s",&DATC);
   convert_dec_to_string(4,ener_H);  sprintf(ENERGY_H,"%s",&DATC);
   convert_dec_to_string(4,ener_L);  sprintf(ENERGY_L,"%s",&DATC);
   convert_dec_to_string(2,hours);   sprintf(STR_HOURS,"%s",&DATC);
   convert_dec_to_string(2,minute);  sprintf(STR_MINUTES,"%s",&DATC);
   convert_dec_to_string(2,seconds); sprintf(STR_SECONDS,"%s",&DATC);
   convert_dec_to_string(2,days);    sprintf(STR_DAYS,"%s",&DATC);
   convert_dec_to_string(2,months);  sprintf(STR_MONTHS,"%s",&DATC);
   convert_dec_to_string(2,years);   sprintf(STR_YEARS,"%s",&DATC);
}
/*----------------------------------------------------------------------------*/
void read_time_for_send_server (void)
{
   hours = DS1307_Read(0x02);
   if(hours > 23)hours = 0;
   delay_ms(1);
   minute = DS1307_Read(0x01);
   if(minute > 59)minute = 0;
   delay_ms(1);
   seconds = DS1307_Read(0x00);
   if(seconds > 59)seconds = 0;
   delay_ms(1);
   days = DS1307_Read(0x04);
   if(days > 31)days = 1;
   delay_ms(1);
   months = DS1307_Read(0x05);
   if(months > 12)months = 1;
   delay_ms(1);
   years = DS1307_Read(0x06);
   if(years > 30)years = 30;
   delay_ms(1); 
}
/*----------------------------------------------------------------------------*/
void send_automatic_powermeter (void)
{
   read_time_for_send_server();
   write_data_to_string(Volt_meter,Current_meter,Power_meter,Energy_meter);

   if(stage_RL1 == 0)string_RL1 = "Y";
   else string_RL1 = "N";
   if(stage_RL2 == 0)string_RL2 = "Y";
   else string_RL2 = "N";
   if(stage_SYS == 0)string_SYS = "N";
   else string_SYS = "Y";
   /*------------------------------------------------------------------------*/
   if(AT_CIPSTATUS() == true)
   {
      output_low(LED_DISCONNECT);
      output_high(LED_CONNECT); 
      sprintf(DATS,"{%s.E0.FF.%s.%s.%s.%s%s.%s.%s.%s.%s.%s.%s.%s.%s.%s}"
      ,&_ID,&VOLT,&AMPE,&POWER,&ENERGY_H,&ENERGY_L,&string_RL1,&string_RL2,&STR_HOURS,
      &STR_MINUTES,&STR_SECONDS,&STR_YEARS,&STR_MONTHS,&STR_DAYS,&string_SYS);
      if(Send_data(&DATS) == 1)
      {
         send_data_test(DATS,sprintf(DATS,"Data to Sever OK: %s.E0.FF.%s.%s.%s.%s%s.%s.%s.%s.%s.%s.%s.%s.%s.%s  ",
         &_ID,&VOLT,&AMPE,&POWER,&ENERGY_H,&ENERGY_L,&string_RL1,&string_RL2,&STR_HOURS,
         &STR_MINUTES,&STR_SECONDS,&STR_YEARS,&STR_MONTHS,&STR_DAYS,&string_SYS));
         delay_ms(100);
         send_data_test(DATS,sprintf(DATS,"Time to Server -> Time: %2d : %2d : %2d - Date: %2d : %2d : %2d",hours,minute,seconds,days,months,years));
      }
      else
      {
         send_data_test(DATS,sprintf(DATS,"Data to Sever Error!"));
      }
      remem_hours = hours;
      remem_minuts = minute;
      remem_seconds = seconds;
   }
   else 
   {
      TimeOutToServer++;
      if(TimeOutToServer < 20)
      {
         send_data_test(DATS,sprintf(DATS,"Connect to Server Error! Soft reset and try again ..."));
         output_high(LED_DISCONNECT);
         output_low(LED_CONNECT);
         AT_NETCLOSE();
         AT_CRESET();
         delay_ms(1000);
         if(Init_TCP_client(&_server,&_port) == 1)
         {
            TimeOutToServer = 0;
            sprintf(DATS,"{%s:CONNECTED}",&_ID);
            Send_data(&DATS);
            output_low(LED_DISCONNECT);
            output_high(LED_CONNECT); 
         } 
      }
      else
      {
         send_data_test(DATS,sprintf(DATS,"Connect to Server Error! Reset Power SIM ..."));
         TimeOutToServer = 0;
         output_low(POWER_SIM800);
         delay_ms(1000);
         output_high(POWER_SIM800);
         delay_ms(15000);
         if(Init_TCP_client(&_server,&_port) == 1)
         {
            TimeOutToServer = 0;
            sprintf(DATS,"{%s:CONNECTED}",&_ID);
            Send_data(&DATS);
            output_low(LED_DISCONNECT);
            output_high(LED_CONNECT); 
         }
      }
   }
}
/*----------------------------------------------------------------------------*/
void control_button (void)
{
   if((input(BT1) == 0)&&(stage_RL1 == 0)){count_bt1++;count_bt2 = 0;if(count_bt1 >= 4){count_bt1 = 5;stage_RL1 = 1;}}
   if((input(BT1) == 0)&&(stage_RL1 == 1)){count_bt2++;count_bt1 = 0;if(count_bt2 >= 4){count_bt2 = 5;stage_RL1 = 0;}}
   if(stage_RL1 == 1){output_low(Relay1);output_high(L_Relay1);}
   if(stage_RL1 == 0){output_high(Relay1);output_low(L_Relay1);}
   if((input(BT2) == 0)&&(stage_RL2 == 0)){count_bt3++;count_bt4 = 0;if(count_bt3 >= 4){count_bt3 = 5;stage_RL2 = 1;}}
   if((input(BT2) == 0)&&(stage_RL2 == 1)){count_bt4++;count_bt3 = 0;if(count_bt4 >= 4){count_bt4 = 5;stage_RL2 = 0;}}
   if(stage_RL2 == 1){output_low(Relay2);output_high(L_Relay2);}
   if(stage_RL2 == 0){output_high(Relay2);output_low(L_Relay2);}
}


/*----------------------------------------------------------------------------*/
void control_wakeup_simcom(void)
{
//!   output_high(POWER_SIM800);
//!   delay_ms(1000);
//!   output_high(RESET_SIM800);
//!   output_low(DTR_SIM800);
//!   output_low(POWER_SIM800);
   output_high(POWER_SIM800);
   output_high(RESET_SIM800);
   output_low(DTR_SIM800);
   delay_ms(19000);
   send_data_test(DATS, sprintf(DATS,"Wake up SIM800"));
   if(Init_TCP_client(&_server,&_port) == 1)
   {
      sprintf(DATS,"{%s:CONNECTED}",&_ID);
      Send_data(&DATS);
      output_low(LED_DISCONNECT);
      output_high(LED_CONNECT);
      
   }
   send_data_test(DATS, sprintf(DATS,"Wake up SIM800 Success"));
}

void control_sleep_simcom (void)
{
   // gui ban tin disconnect
   if(AT_CIPSTATUS() == true)
   {
      sprintf(DATS,"{%s.DISCONNECT}",&_ID);
      Send_data(DATS);
   }
   
//!   output_high(POWER_SIM800);
   output_high(DTR_SIM800); //can check mode sleep da enable chua
   
   // tat tat ca led
   output_low(LED_DISCONNECT);
   output_low(LED_CONNECT);
   output_low(LED1);
   output_low(LED2);
   output_low(LED3);
   output_low(LED4);
   output_low(L_Relay1);
   output_low(L_Relay2);
   send_data_test(DATS, sprintf(DATS,"GO TO SLEEP SIM800"));
}

char sendOff1 = 0,  sendOff2 = 0, sendAlarm1 = 0, sendAlarm2 = 0;
void check_current(void)
{
   if((relayOff1 > 0) && (Current_meter > relayOff1) && (sendOff1 == 0))
   {
      stage_RL1 = 0;
      if(AT_CIPSTATUS() == true)
      {
         sprintf(DATS,"{%s.E1.01.%c.%c.%2X.%2d.%2d.%2d}",&_ID, stage_RL1 ? 'N': 'Y', stage_RL2 ? 'N': 'Y',Current_meter*10, hours, minute, seconds);
         Send_data(DATS);
         send_data_test(DATS, 27);
         sendOff1 = 1;
      }
   }
   else if((relayOff1 == 0) && (Current_meter < relayOff1))
   {
      sendOff1 = 0;
   }
   
   if((relayOff2 > 0) && (Current_meter > relayOff2) && (sendOff2 == 0))
   {
      stage_RL2 = 0;
      if(AT_CIPSTATUS() == true)
      {
         sprintf(DATS,"{%s.E1.02.%c.%c.%2X.%2d.%2d.%2d}",&_ID, stage_RL1 ? 'N': 'Y', stage_RL2 ? 'N': 'Y', Current_meter*10, hours, minute, seconds);
         Send_data(DATS);
         send_data_test(DATS, 27);
         sendOff2 = 1;
      }
   }
   else if((relayOff2 == 0) && (Current_meter < relayOff2) )
   {
      sendOff2 = 0;
   }
   
   if((relayAlarm1 > 0) && (Current_meter > relayAlarm1) && (sendAlarm1 == 0))
   {
      if(AT_CIPSTATUS() == true)
      {
         sprintf(DATS,"{%s.E1.03.%c.%c.%2X.%2d.%2d.%2d}",&_ID, stage_RL1 ? 'N': 'Y', stage_RL2 ? 'N': 'Y', Current_meter*10, hours, minute, seconds);
         Send_data(DATS);
         send_data_test(DATS, 27);
         sendAlarm1 = 1;
      }
   }
   else if ((relayAlarm1 == 0) && (Current_meter < relayAlarm1))
   {
      sendAlarm1 = 0;
   }
   
   if((relayAlarm2 > 0) && (Current_meter > relayAlarm2) && (sendAlarm2 == 0))
   {
      if(AT_CIPSTATUS() == true)
      {
         sprintf(DATS,"{%s.E1.04.%c.%c.%2X.%2d.%2d.%2d}",&_ID, stage_RL1 ? 'N': 'Y', stage_RL2 ? 'N': 'Y', Current_meter*10, hours, minute, seconds);
         Send_data(DATS);
         send_data_test(DATS, 27);
         sendAlarm2 = 1;
      }
   }
   else if((relayAlarm2 == 0) && (Current_meter < relayAlarm2))
   {
      sendAlarm2 = 0;
   }
   
}

unsigned int checkRequest(char* source, unsigned int lengthsource, unsigned char* bufCheck, unsigned int lengthcheck)
{
   unsigned int index, count;
   bool findFlag = false;
   for(index = 0; index < lengthsource; index++)
   {
      if(source[index] == bufCheck[0])
      {
         findFlag = true;
         for(count = 0; count < lengthcheck; count++)
         {
            if (source[index + count] != bufCheck[count])
            {
               findFlag = false;
            }
         }
      }
      
      if(findFlag == true) return index;
   }
   return 0;
}
/*----------------------------------------------------------------------------*/
void Read_server_respond(void)
{
      int16 lengthRequest = 0;
      int16 indexRequest = 0;
      Receive_AT_respond(_buffer, 1000000);
      lengthRequest = strlen(Request_buff);
      if(lengthRequest != 0)
      {
         HANDLER_REQUEST:
            indexRequest = checkRequest(&Request_buff[indexRequest], 50, _ID, 4);
            if(indexRequest != 0)
            {
               if(Request_buff[indexRequest + 9]  == '2' && Request_buff[indexRequest + 10] == '1')
               {
                  if(Request_buff[indexRequest + 12] == 'N')
                  {
                     stage_RL1 = 1;
                     sprintf(DATS,"{%s.21.N}",&_ID);
                     Send_data(DATS);
                     send_data_test(DATS, 11);
                  }
                  
                  if(Request_buff[indexRequest + 12] == 'Y')
                  {
                     stage_RL1 = 0;
                     sprintf(DATS,"{%s.21.Y}",&_ID);
                     Send_data(DATS);
                     send_data_test(DATS, 11);
                  }
               }
               
               if(Request_buff[indexRequest + 9]  == '2' && Request_buff[indexRequest + 10] == '2')
               {
                  if(Request_buff[indexRequest + 12] == 'N')
                  {
                     stage_RL2 = 1;
                     sprintf(DATS,"{%s.22.N}",&_ID);
                     Send_data(DATS);
                     send_data_test(DATS, 11);
                  }
                  
                  if(Request_buff[indexRequest + 12] == 'Y')
                  {
                     stage_RL2 = 0;
                     sprintf(DATS,"{%s.22.Y}",&_ID);
                     Send_data(DATS);
                     send_data_test(DATS, 11);
                  }
               }
               
               // tat relay
               if(Request_buff[indexRequest + 9]  == '2' && Request_buff[indexRequest + 10] == '3')
               {
                  relayOff1 = (Request_buff[indexRequest + 12] - 0x30)*10 + (Request_buff[indexRequest + 13] - 0x30);
                  sprintf(DATS,"{%s.23.%d}",&_ID,relayOff1);
                  Send_data(DATS);
                  send_data_test(DATS, 12);
               }
               
               if(Request_buff[indexRequest + 9]  == '2' && Request_buff[indexRequest + 10] == '4')
               {
                  relayOff2 = (Request_buff[indexRequest + 12] - 0x30)*10 + (Request_buff[indexRequest + 13] - 0x30);
                  sprintf(DATS,"{%s.24.%d}",&_ID,relayOff2);
                  Send_data(DATS);
                  send_data_test(DATS, 12);
               }
               
               // canh bao relay
               if(Request_buff[indexRequest + 9]  == '2' && Request_buff[indexRequest + 10] == '5')
               {
                  relayAlarm1 = (Request_buff[indexRequest + 12] - 0x30)*10 + (Request_buff[indexRequest + 13] - 0x30);
                  sprintf(DATS,"{%s.25.%d}",&_ID,relayAlarm1);
                  Send_data(DATS);
                  send_data_test(DATS, 12);
               }
               
               if(Request_buff[indexRequest + 9]  == '2' && Request_buff[indexRequest + 10] == '6')
               {
                  relayAlarm2 = (Request_buff[indexRequest + 12] - 0x30)*10 + (Request_buff[indexRequest + 13] - 0x30);
                  sprintf(DATS,"{%s.26.%d}",&_ID,relayAlarm2);
                  Send_data(DATS);
                  send_data_test(DATS, 12);
               }
               
               if ((lengthRequest - (indexRequest + 12)) > 12) goto HANDLER_REQUEST;
            }
      }
      Clear_array(Request_buff,50);
      Clear_array(_buffer,255);
}


