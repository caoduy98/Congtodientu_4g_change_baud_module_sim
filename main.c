#include <System.c>

void main(void)
{  
   system_int();
   output_high(LED_DISCONNECT);
   output_low(LED_CONNECT);
   
   output_low(LED1);
   output_low(LED2);
   output_low(LED3);
   output_low(LED4);
   delay_ms(300);
   send_data_test(DATS, sprintf(DATS,"Hello, Connect PC OK!"));
   delay_ms(300);
   if(Init_TCP_client(&_server,&_port)== 1)
   {
      output_low(LED_DISCONNECT);
      output_high(LED_CONNECT);
   }

//!   sprintf(DATS,"{%s:CONNECTED}",&_ID);
//!   Send_data(&DATS);
//!   delay_ms(100);
//!
//!   remem_hours = DS1307_Read(0x02);
//!   if(remem_hours > 23)remem_hours = 0;
//!   delay_ms(10);
//!   remem_minuts = DS1307_Read(0x01);
//!   if(remem_minuts > 59)remem_minuts = 0;
//!   delay_ms(10);
//!   remem_seconds = DS1307_Read(0x00);
//!   if(remem_seconds > 59)remem_seconds = 0;
//!   delay_ms(10);
//!  
//!   send_data_test(DATS,sprintf(DATS,"Time: %2d : %2d : %2d",remem_hours,remem_minuts,remem_seconds));
   
   while(true)  
   {  
//!      Send_address_power_meter(2000000);
//!      control_button();
//!      check_current();
//!      Read_server_respond();
   }
}

