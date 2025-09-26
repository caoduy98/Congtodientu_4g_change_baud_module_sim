/*
   Driver for SIM800L
   File:      driver_sim800.c
   Author:    Pham Duc Long
   BirthdaY:    18/9/1995
   Day:      13/8/2018
   Company:   TPA - Tan Phat Automation
   This API can use for many kind of microprocessor, depend on your hardware library definition.
*/


#include "driver_sim800/raw_function.h"
char Request_buff[50];
//char* _addr_of_respond[10];                                    // Địa chỉ các gói tin phản hồi
//unsigned char _number_of_respond;                              // Số gói tin phản hồi
//char* _add_server_respond[10];                                 // Địa chỉ các gói tin nhận từ Server
//unsigned char _number_server_respond;                           // Số gói tin nhận từ Server

// Send string to UART port (without CR LF) =========================== //
void Send_uart_str(char *str)                            // Send string without CR LF
{                                                      // Buffer max: 256 byte
   unsigned char num1 = 0;                                    // The counter of string's length [256]
   while(str[num1] != 0)                                    // If string is not end, send character to UART
   {                                                   // 
      Send_uart(str[num1]);                                    // Send one byte to UART post
      num1++;                                             // Increase the counter
   }                                                   // 
}                                                      // 

// Send string to UART port (with CR LF) ============================== //
void Send_uart_strln(char* str)                            // Send string with CR LF
{                                                      // Buffer max: 256 byte
   unsigned char num1 = 0;                                    // The counter of string's length [256]
   while(str[num1] != 0)                                       // If string is not end, send character to UART
   {                                                   // 
      Send_uart(str[num1]);                                    // Send one byte to UART post
      num1++;                                             // Increase the counter
   }                                                   // 
   Send_uart(0x0D);                                       // Send <CR> (\r) character
   Send_uart(0x0A);                                       // Send <LF> (\n) character
}

// Read raw data from UART port ======================================= //
bool Receive_uart(char* buffer, unsigned int32 time_out)               // Read data from UART port with max: 256 character
{                                              
   unsigned int16 num1 = 0, num2 = 0;   // The counter for byte
   unsigned int32 time_count = 0;
   char _buf = 0x00;
   char flag_request = 0x00;
   while (time_count < time_out)
   {     
      if((kbhit(COM_B) == 1))
      {
         _buf = getchar(COM_B);
         if (_buf == '{') {flag_request = 0x01;}
         if (_buf == '}') {flag_request = 0x00;}
         
         if(flag_request == 0x01 && (num2 < 50))
         { 
            Request_buff[num2] =  _buf;
            num2++;
         }
         if(flag_request == 0x00 && (num1 < 256))
         { 
            buffer[num1] =  _buf;
            num1 ++;
         }
           
      }  
      time_count = Pic_run_timer();
   }
   time_count = Pic_run_timer();
   if(time_count >= time_out){num1 = 0;set_timer23(0);}
   return false; 
}  


#if    ( (defined Arduino) == 1)
   void Init_timer(unsigned char time)
   {
      // Start run Timer t in Microprocessor
   }   
#endif

// ============================================================================ //
// Clear all data in the array ======================================== //
void Clear_array(char* array, unsigned int16 length)                  // Clear array
{      
   unsigned int16 num1;                                                //
   for(num1 = 0; num1 < length; num1++)                     // Make a loop to clear all element
   {                                                   // 
      array[num1] = 0x00;                                 // Set byte = 0x00
   }                                                   
}   

void Receive_AT_respond(char* buffer, unsigned int32 time_out)
{
   Receive_uart(buffer, time_out);
}



