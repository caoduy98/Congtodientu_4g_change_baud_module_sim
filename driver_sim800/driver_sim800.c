/*
   Driver for SIM800L
   File:      driver_sim800.cpp
   Author:    Pham Duc Long
   BirthdaY:    18/9/1995
   Day:      13/8/2018
   Company:   TPA - Tan Phat Automation
   Version 1.0:Language C/C++
   This API can use for many kind of microprocessor, do not depend on your hardware library definition.
*/

#include "string.h"                     // Library for string function
#include "driver_sim800.h"               // Library of SIM800 

//char _buffer[256];
char OK[] = "OK";
//========================================================================= //
unsigned char AT(void)                                                          // ATCheck connection SIM      
{
   int16 num1;  
   A T fs(0x0D) fs(0x0A)                                                     // Send command to SIM800
   Receive_AT_respond(_buffer, 1000000);  // Read AT respond from SIM800 and save in buffer
   for(num1 = 0; num1 < 256;num1 ++)
   {
      if((_buffer[num1] == 'O')&&(_buffer[num1+1] == 'K'))
      {
         Clear_array(_buffer,255);
         return true;                                                           // Connection good, just send next command
      }    
   }
   Clear_array(_buffer,255);
   return false;
}
//========================================================================= //
bool ATE0(void)                                                                  // ATE0 Turn off echo mode
{
   int num1;
   A T E fs('0') fs(0x0D) fs(0x0A)                                               // Send command to SIM800
   Receive_AT_respond(_buffer, 2000000);                                         // Read AT respond from SIM800 and save in buffer
   for(num1 = 0; num1 < 256;num1 ++)
   {
      if((_buffer[num1] == 'O')&&(_buffer[num1+1] == 'K'))
      {
         Clear_array(_buffer,255);
         return true;                                                            // Connection good, just send next command
      }      
   }
   Clear_array(_buffer,255);
   return false;
}
//========================================================================= //
bool AT_CPIN(void)                                                               // AT_CPIN? Whether some password is required or not
{   
   int16 num1,num2 = 0,num3;
   char CPIN[12] = {'+','C','P','I','N',':',' ','R','E','A','D','Y'};
   A T fs('+') C P I N fs('?') fs(0x0D) fs(0x0A)                                 // Send command to SIM800
   Receive_AT_respond(_buffer, 1000000);                                         // Read AT respond from SIM800 and save in buffer  
   for(num1 = 0;num1 < 256;num1++)
   {
      if(_buffer[num1] == CPIN[num2])
      {
         num2 ++;
         if(num2 >= 12)for(num3 = 12;num3 < 250;num3 ++)if((_buffer[num3] == 'O')&&(_buffer[num3+1] == 'K'))
         {
            Clear_array(_buffer,255);
            return true;   // Connection good, just send next command
         }
      }
   }
   Clear_array(_buffer,255);
   return false;
}
//========================================================================= //
bool AT_CREG(void)                                             // AT+CREG?             Check the registration of the ME
{
   int16 num1,num2 = 0,num3;
   char CREG[10] = {'+','C','R','E','G',':',' ','0',',','2'}; //"1"
   A T fs('+') C R E G fs('?') fs(0x0D) fs(0x0A)                        // Send command to SIM800
   Receive_AT_respond(_buffer, 1000000);                           // Read AT respond from SIM800 and save in buffer
   for(num1 = 0;num1 < 256;num1++)
   {
      if(_buffer[num1] == CREG[num2])
      {
         num2 ++;
         if(num2 >= 10)for(num3 = 10;num3 < 250;num3 ++)if((_buffer[num3] == 'O')&&(_buffer[num3+1] == 'K'))
         {
            Clear_array(_buffer,255);
            return true;
         }
      }
   }
   Clear_array(_buffer,255);
   return false;
}
//========================================================================= //
bool AT_CGATT(void)                                             // AT+CGATT?             Check GPRS service's status
{
   int16 num1,num2 = 0,num3;
   char CGATT[9] = {'+','C','G','A','T','T',':',' ','0'};  //"1"
   A T fs('+') C G A T T fs('?') fs(0x0D) fs(0x0A)                        // Send command to SIM800
   Receive_AT_respond(_buffer, 1000000);                           // Read AT respond from SIM800 and save in buffer
   for(num1 = 0;num1 < 256;num1++)
   {
      if(_buffer[num1] == CGATT[num2])
      {
         num2 ++;
         if(num2 >= 9)for(num3 = 9;num3 < 250;num3 ++)if((_buffer[num3] == 'O')&&(_buffer[num3+1] == 'K'))
         {
            Clear_array(_buffer,255);
            return true;
         }
      }
   }
   Clear_array(_buffer,255);
   return false;
}

//========================================================================= //
bool AT_CGATT_1(void)                                          // AT+CGATT=1                Turn on your GPRS connection
{
   A T fs('+') C G A T T fs('=') fs('1') fs(0x0D) fs(0x0A)                  // Send command to SIM800
   Receive_AT_respond(_buffer, 1000000);  // Read AT respond from SIM800 and save in buffer
   Clear_array(_buffer,255);
   return 0;
}


bool AT_CIPSEND(void)
{
   int16 num1;
   A T fs('+') C I P S E N D fs('=') fs('0') fs(0x0D) fs(0x0A)                        // Prepare to send data to Server
   Receive_AT_respond(_buffer, 1000000);
   send_data_test(&_buffer,4);
   for(num1 = 0; num1 < 256;num1 ++)
   {
      if(_buffer[num1] == '>')
      {
         Clear_array(_buffer,255);
         return true;
      }         
   }
   Clear_array(_buffer,255);
   return false;
}

unsigned char AT_NETCLOSE(void)
{
   A T fs('+') N E T C L O S E fs(0x0D) fs(0x0A)
   Receive_AT_respond(_buffer, 1000000);
   Clear_array(_buffer,255);
   return 0;
}

unsigned char AT_CRESET(void)
{
   A T fs('+') C R E S E T fs(0x0D) fs(0x0A)
   Receive_AT_respond(_buffer, 1000000);
   Clear_array(_buffer,255);
   return 0;
}

unsigned char AT_CIPCLOSE(void)
{
   A T fs('+') C I P C L O S E fs('=') fs('0') fs(0x0D) fs(0x0A)
   Receive_AT_respond(_buffer, 1000000);
   Clear_array(_buffer,255);
   return 0;
}

//========================================================================= //

//========================================================================= //
unsigned char AT_CSQ(void)                                                          // ATCheck connection SIM      
{
   int16 num1;  
   unsigned char DataCSQreturn = 0;
   A T fs('+') C S Q fs(0x0D) fs(0x0A)                                                        // Send command to SIM800
   Receive_AT_respond(_buffer, 1000000);  // Read AT respond from SIM800 and save in buffer
   for(num1 = 0; num1 < 256;num1 ++)
   {
      if((_buffer[num1] == 'O')&&(_buffer[num1+1] == 'K'))
      {
         for(num1 = 0; num1 < 256;num1 ++)
         {
            if((_buffer[num1] == 'C')&&(_buffer[num1+1] == 'S')&&(_buffer[num1+2] == 'Q'))
            {
               DataCSQreturn = ((_buffer[num1 + 5] - 0x30)*10) + (_buffer[num1 + 6] - 0x30);
            }
         }
         Clear_array(_buffer,255);
         return(DataCSQreturn);
      }    
   }
   Clear_array(_buffer,255);
   return(100);
}

int AT_CTZUCHECK(void)
{
   int16 num1;
   Clear_array(_buffer,255);
   A T fs('+') C T Z U fs('?') fs(0x0D) fs(0x0A)
   Receive_AT_respond(_buffer, 1000000);
   send_data_test(DATS, sprintf(DATS,"RES >>"));
   send_data_test(_buffer, 40);
   for(num1 = 0;num1 < 256;num1 ++)
   {
      if((_buffer[num1] == 'C')&&(_buffer[num1+1] == 'T')&&(_buffer[num1+2] == 'Z')&&(_buffer[num1+3] == 'U'))                        // If respond is "OK", should be use strcmpi
      {
         if(_buffer[num1+6] == '1')
         {
            Clear_array(_buffer,255);
            return 0x02;
         }
         else
         {
            Clear_array(_buffer,255);
            return 0x01;
         }
      }
   }
   Clear_array(_buffer,255);
   return 0x00;
}

bool AT_CTZU1(void)
{
   int16 num1;
   Clear_array(_buffer,255);
   A T fs('+') C T Z U fs('=') fs('1') fs(0x0D) fs(0x0A)
   Receive_AT_respond(_buffer, 1000000);
   for(num1 = 0;num1 < 256;num1 ++)
   {
      if((_buffer[num1] == 'O')&&(_buffer[num1+1] == 'K'))                             // If respond is "OK", should be use strcmpi
      {
         Clear_array(_buffer,255);
         return true;
      }
   }
   Clear_array(_buffer,255);
   return false;
}

//khong dung
bool AT_andW(void)
{
   int16 num1;
   Clear_array(_buffer,255);
   A T fs('&') W fs(0x0D) fs(0x0A)
   Receive_AT_respond(_buffer, 1000000);
   for(num1 = 0;num1 < 256;num1 ++)
   {
      if((_buffer[num1] == 'O')&&(_buffer[num1+1] == 'K'))                             // If respond is "OK", should be use strcmpi
      {
         Clear_array(_buffer,255);
         return true;
      }
   }
   Clear_array(_buffer,255);
   return false;
}

extern void send_data_test (unsigned char *data, unsigned char lengt);
bool AT_CCLK(void)
{
   int16 num1;
   Clear_array(_buffer,255);
   A T fs('+') C C L K fs('?') fs(0x0D) fs(0x0A)
   Receive_AT_respond(_buffer, 2000000);
   for(num1 = 0;num1 < 256;num1 ++)
   {
      if((_buffer[num1] == 'C')&&(_buffer[num1+1] == 'C')&&(_buffer[num1+2] == 'L')&&(_buffer[num1+3] == 'K'))                             // If respond is "OK", should be use strcmpi
      {
         g_time_sim[0] = (_buffer[num1 + 7] - 0x30) * 10 + (_buffer[num1 + 8] - 0x30);
         g_time_sim[1] = (_buffer[num1 + 10] - 0x30) * 10 + (_buffer[num1 + 11] - 0x30);
         g_time_sim[2] = (_buffer[num1 + 13] - 0x30) * 10 + (_buffer[num1 + 14] - 0x30);
         g_time_sim[3] = (_buffer[num1 + 16] - 0x30) * 10 + (_buffer[num1 + 17] - 0x30);
         g_time_sim[4] = (_buffer[num1 + 19] - 0x30) * 10 + (_buffer[num1 + 20] - 0x30);
         g_time_sim[5] = (_buffer[num1 + 22] - 0x30) * 10 + (_buffer[num1 + 23] - 0x30);
         send_data_test(&_buffer[num1], 25);
         Clear_array(_buffer,255);
         return true;
      }
   }
   Clear_array(_buffer,255);
   return false;
}

bool AT_CFUN(void)
{
   A T fs('+') C F U N fs('=') fs('1') fs(',') fs('1') fs(0x0D) fs(0x0A)
   return true;
}

bool AT_CFUN1(void)                                             // AT+CFUN?             
{
   int16 num1,num2 = 0,num3;
   char CFUN[8] = {'+','C','F','U','N',':',' ','1'};  //"1"
   A T fs('+') C F U N fs('?') fs(0x0D) fs(0x0A)                        // Send command to SIM800
   Receive_AT_respond(_buffer, 1000000);                           // Read AT respond from SIM800 and save in buffer
   for(num1 = 0;num1 < 256;num1++)
   {
      if(_buffer[num1] == CFUN[num2])
      {
         num2 ++;
         if(num2 >= 8)for(num3 = 8;num3 < 250;num3 ++)if((_buffer[num3] == 'O')&&(_buffer[num3+1] == 'K'))
         {
            Clear_array(_buffer,255);
            return true;
         }
      }
   }
   Clear_array(_buffer,255);
   return false;
}

//set ip
bool AT_CGDCONT(void)                                       // AT+CGDCONT=1,"IP","CMNET"         Define PDP context
{
   int num1;
   char AT_CGDCONT[] = "AT+CGDCONT=1,\"IP\",\"CMNET\"";
   Send_uart_str(&AT_CGDCONT);   fs(0x0D) fs(0x0A)                           // Send command to SIM800
   Receive_AT_respond(_buffer, 1000000);                           // Read AT respond from SIM800 and save in buffer
   for(num1 = 0; num1 < 256;num1 ++)
   {
      if((_buffer[num1] == 'O')&&(_buffer[num1+1] == 'K'))
      {
         Clear_array(_buffer,255);
         return true;
      }      
   }
   Clear_array(_buffer,255);
   return false;
}

//mo ket noi tcp
bool AT_NETOPEN(void)
{
   int16 num1,num2,num3 = 0;
   char STATE[11] = {'+','N','E','T','O','P','E','N',':',' ','0'};
   Clear_array(_buffer,255);
   A T fs('+') N E T O P E N fs(0x0D) fs(0x0A)
   Receive_AT_respond(_buffer, 1000000);
   send_data_test(DATS, sprintf(DATS,"RES >>"));
   send_data_test(_buffer, 40);
   for(num1 = 0;num1 < 256;num1 ++)
   {
      if((_buffer[num1] == 'O')&&(_buffer[num1+1] == 'K'))                             // If respond is "OK", should be use strcmpi
      {
         for(num2 = num1 + 1;num2 < 250;num2 ++)
         {
            if(_buffer[num2] == STATE[num3])
            {
               num3++;
               if(num3 >= 11)
               {
                  putchar(13,COM_C);
                  send_data_test(DATS, sprintf(DATS,"NET OPEN: OK"));
                  Clear_array(_buffer,255);
                  return true;
               }
            }        // Connection good, just send next command
         }
      }
   }
   Clear_array(_buffer,255);
   return false;
}

//kiem tra ip
bool AT_IPADDR(void)                                             //                Get local IP address
{
   A T fs('+') I P A D D R fs(0x0D) fs(0x0A)                           // Send command to SIM800
   Receive_AT_respond(_buffer, 1000000);                           // Read AT respond from SIM800 and save in buffer
   // Now we have IP of SIM800 in buffer
   send_data_test(_buffer, 40);
   Clear_array(_buffer,255);
   return 0;
}

//ket noi server
bool AT_CIPOPEN(char* ip_address, char* port)
{
   int16 num1,num2,num3 = 0;
   char AT_CIPOPEN[] = "AT+CIPOPEN=0,\"TCP\",\"";
   char CONNECT_OK[13] = {'+','C','I','P','O','P','E','N',':',' ','0',',','0'};
   Send_uart_str(&AT_CIPOPEN);
   Send_uart_str(ip_address);
   fs('\"') fs(',') fs('\"')
   Send_uart_str(port);
   fs('\"')
   fs(0x0D) fs(0x0A)
   Receive_AT_respond(_buffer, 5000000);
   for(num1 = 0;num1 < 256;num1 ++)
   {
      if((_buffer[num1] == 'O')&&(_buffer[num1+1] == 'K'))
      {
         for(num2 = num1 + 1;num2 < 250;num2 ++)
         {
            if(_buffer[num2] == CONNECT_OK[num3])
            {
               num3++;if(num3 >= 13)
               {
                  Clear_array(_buffer,255);
                  return true;
               }
            }
         }
      }
   }
   Clear_array(_buffer,255);
   return false;
}

// AT+CIPOPEN? kiem tra conection
unsigned char AT_CIPSTATUS(void)
{
   int16 num1,num2 = 0;
//!   char STATE[41] = {'+','C','I','P','O','P','E','N',':',' ','1',',','\"','T','C','P','\"',',','\"','1','4','.','2','4','8','.','8','4','.','1','2','8','\"',',','9','1','6','2',',','-','1'};
   char STATE[] = "+CIPOPEN: 0,\"TCP\",\"14.248.84.128\",9162,-1";
   Clear_array(_buffer,255);
   A T fs('+') C I P O P E N fs('?') fs(0x0D) fs(0x0A)
   Receive_AT_respond(_buffer, 1000000);
   for(num1 = 0;num1 < 43;num1 ++)
   {
      if(_buffer[num1] == STATE[num2])
      {
         num2++;
         if(num2 >= 41)
         {
            Clear_array(_buffer,255);
            send_data_test((unsigned char *)"-CONNECT OK-", 12);
            return true;
         }
      }           //Connection good, just send next command
   }
   Clear_array(_buffer,255);
   send_data_test((unsigned char *)"-CONNECT FAIL-", 14);
   return false;
}
///////////////////
//!bool AT_IPREX(void)
//!{
//!   int16 num1,num2,num3 = 0;
//!   char STATE[13] = {'+','I','P','R','E','X','=','1','1','5','2','0','0'};
//!   Clear_array(_buffer,255);
//!   A T fs('+') I P R E X fs('=') fs('1') fs('1') fs('5') fs('2') fs('0') fs('0')  fs(0x0D) fs(0x0A)
//!   Receive_AT_respond(_buffer, 1000000);
//!   send_data_test(DATS, sprintf(DATS,"RES >>"));
//!   send_data_test(_buffer, 40);
//!   for(num1 = 0;num1 < 256;num1 ++)
//!   {
//!      if((_buffer[num1] == 'O')&&(_buffer[num1+1] == 'K'))                             // If respond is "OK", should be use strcmpi
//!      {
//!         for(num2 = num1 + 1;num2 < 250;num2 ++)
//!         {
//!            if(_buffer[num2] == STATE[num3])
//!            {
//!               num3++;
//!               if(num3 >= 13)
//!               {
//!                  putchar(13,COM_C);
//!                  send_data_test(DATS, sprintf(DATS,"IPREX: OK"));
//!                  Clear_array(_buffer,255);
//!                  return true;
//!               }
//!            }        // Connection good, just send next command
//!         }
//!      }
//!   }
//!   Clear_array(_buffer,255);
//!   return false;
//!}
//!

bool AT_IPREX(void)
{
   int16 num1,num2,num3 = 0;
   char STATE[13] = {'+','I','P','R','E','X','=','9','6','0','0'};
   Clear_array(_buffer,255);
   A T fs('+') I P R E X fs('=') fs('9') fs('6') fs('0') fs('0') fs(0x0D) fs(0x0A)
   Receive_AT_respond(_buffer, 1000000);
   send_data_test(DATS, sprintf(DATS,"RES >>"));
   send_data_test(_buffer, 40);
   for(num1 = 0;num1 < 256;num1 ++)
   {
      if((_buffer[num1] == 'O')&&(_buffer[num1+1] == 'K'))                             // If respond is "OK", should be use strcmpi
      {
         for(num2 = num1 + 1;num2 < 250;num2 ++)
         {
            if(_buffer[num2] == STATE[num3])
            {
               num3++;
               if(num3 >= 11)
               {
                  putchar(13,COM_C);
                  send_data_test(DATS, sprintf(DATS,"IPREX: OK"));
                  Clear_array(_buffer,255);
                  return true;
               }
            }        // Connection good, just send next command
         }
      }
   }
   Clear_array(_buffer,255);
   return false;
}
