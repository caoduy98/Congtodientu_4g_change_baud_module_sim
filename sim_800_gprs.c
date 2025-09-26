/*
   Application GPRS for SIM800L
   File:      sim_800_gprs.cpp
   Author:    Pham Duc Long
   BirthdaY:    18/9/1995
   Day:      13/8/2018
   Company:   TPA - Tan Phat Automation
   Dev, who code in this file won't care about the microprocessor is using in core
   This API can use for many kind of microprocessor, depend on your hardware library definition.
   
   modified for A76XX 4G sim
   ref:
   A76XXSeries_AT CommandManual
   A7682E Hardware Design
*/

#include "sim_800_gprs.h"
#include <I2CROM.h>
bool Init_TCP_client( char* ip_address,  char* port)
{
   int initTime = 0;
   int breakTime = 0;
//!   while(!ATE0()){
//!      send_data_test((unsigned char *)"...---", 6);
//!      if (breakTime > 10)
//!      {
//!         breakTime = 0;
//!         break;
//!      }
//!      delay_ms(500);
//!      breakTime++;
//!   }
//!   breakTime = 0;
//!   if(ATE0())
//!      send_data_test((unsigned char *)"...ATE0 ok...", 13);
//!   
//!   //check module
//!   while(!AT()){
//!   send_data_test((unsigned char *)"Check AT fail", 13);
//!      if (breakTime > 10)
//!      {
//!         breakTime = 0;
//!         break;
//!      }
//!      delay_ms(500);
//!      breakTime++;
//!   }
//!   breakTime = 0;
//!   if(AT())
//!      send_data_test((unsigned char *)"Check AT ok", 12);
   
   //check sim
//!   while (!AT_CPIN()){
//!      send_data_test((unsigned char *)"Check SIM fail", 14);
//!      if (breakTime > 10)
//!      {
//!         breakTime = 0;
//!         break;
//!      }
//!      delay_ms(500);
//!      breakTime++;
//!   }
//!   breakTime = 0;
//!   if(AT_CPIN())
//!      send_data_test((unsigned char *)"...CPIN ok...", 12);
   
   //check Network Environment
//!   while (AT_CSQ() > 31){
//!      send_data_test((unsigned char *)"Check CSQ fail", 14);
//!      if (!AT_CFUN1())
//!         AT_CFUN();
//!      if (breakTime > 10)
//!      {
//!         breakTime = 0;
//!         break;
//!      }
//!      delay_ms(500);
//!      breakTime++;
//!   }
//!   breakTime = 0;
//!   if(AT_CSQ() <= 31)
//!      send_data_test((unsigned char *)"...CQS ok...", 11);
      
// Thay baudrate     
   while(!AT_IPREX()){
   send_data_test((unsigned char *)"Check AT_IPREX fail", 19);
      if (breakTime > 10)
      {
         breakTime = 0;
         break;
      }
      delay_ms(500);
      breakTime++;
   }
   breakTime = 0;
   if(AT_IPREX())
      send_data_test((unsigned char *)"Check AT_IPREX ok", 17);
   
     //khong can
//!   if(AT_CREG()){
//!      send_data_test((unsigned char *)"...CREG ok...", 13);
//!   }
//!   if(AT_CGATT()){
//!      send_data_test((unsigned char *)"...CGATT ok...", 14);
//!   }
//!   
//!   //Configure Context
//!   if(AT_CGDCONT()){
//!     send_data_test((unsigned char *)"...CGDCONT ok...", 16);
//!   }
   
   //Activate context
   AT_NETOPEN();
   AT_IPADDR();
   //check reponsd thay hien ip la duoc

   //get time
   initTime = AT_CTZUCHECK();
   delay_ms(10);
   if(initTime == 0x01)
   {
      AT_CTZU1();
      delay_ms(10);
      AT_CFUN();
      delay_ms(10);
      send_data_test(DATS, sprintf(DATS,"Cai dat time zone - RESET CHIP"));
      delay_ms(10);
      reset_cpu();
   }
   else if(initTime == 0x02)
   {
      send_data_test((unsigned char *)"Da Cai dat time", 15);
   }
   else if(initTime == 0x00)
   {
      send_data_test((unsigned char *)"CTZU fail", 9);
      reset_cpu();
   }
   delay_ms(10);
   if(!AT_CFUN1()){
      AT_CFUN();
      reset_cpu();
   }
   
   if(AT_CCLK() == true)
   {
      DS1307_Write(0x00,g_time_sim[5]);   //Giay
      delay_ms(10);
      DS1307_Write(0x01,g_time_sim[4]);  //Phut
      delay_ms(10);
      DS1307_Write(0x02,g_time_sim[3]);  //Gio
      delay_ms(10);
      DS1307_Write(0x04,g_time_sim[2]);  //Ng�y
      delay_ms(10);
      DS1307_Write(0x05,g_time_sim[1]);  //Th�ng
      delay_ms(10);
      DS1307_Write(0x06,g_time_sim[0]);  //Nam 
      delay_ms(10);
      send_data_test((unsigned char *)"Lay thoi gian OK", 16);
   }
   // thuc hien cai dat thoi gian
   if(AT_CIPOPEN(ip_address, port))
   {
      // Connect to server successful
      send_data_test((unsigned char *)"CONNECT START", 13);
      AT_CIPSTATUS();

      return true;     
   }
   else
   {
      // Connect to server fail, please reset your module
      return false;    
   }

   
}

bool Send_data(char* str)
{
   if (AT_CIPSEND() == true)
   {
      Send_uart_str(str);
      fs(0x1A)
      return true;
   }
   else 
   {
      return false;
   }
}

bool Check_Connect(void)
{
   return AT_CIPSTATUS();
}

//char OK = "OK";
unsigned char Parse_data(char* buffer)            // Phân tích cấu trúc lệnh trả về từ Server
{
   char index[16] = {   '0', '1', '2', '3', 
                  '4', '5', '6', '7', 
                  '8', '9', 'A', 'B', 
                  'C', 'D', 'E', 'F'   };
   unsigned char cmd_index = 0x00;
   int num1;
   for( num1 = 0; num1 < 16; num1++)
   {
      if ( buffer[0] == index[num1])
         cmd_index = cmd_index + num1 * 0x10;
      if ( buffer[1] == index[num1])
         cmd_index = cmd_index + num1;
   }
   // Đọc mã lệnh
   switch (cmd_index)
   {
      case 0x01: 
         Send_data(&OK);
         break; 
   }
   return 0;
}

