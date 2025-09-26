/*
   Driver for SIM800L
   File:      driver_sim800.h
   Author:    Pham Duc Long
   BirthdaY:    18/9/1995
   Day:      13/8/2018
   Company:   TPA - Tan Phat Automation
   This API can use for many kind of microprocessor, depend on your hardware library definition.
*/

#ifndef driver_sim800_H
#define driver_sim800_H

#include "driver_sim800/raw_function.c"

#undef bool
#define bool unsigned char
#undef true
#define true !0
#undef false
#define false 0

char _buffer[256];
int g_time_sim[6];

bool AT(void);                                    // AT                         Check connection SIM      
bool ATE0(void);                                 // ATE0                      Turn off echo mode
bool AT_CPIN(void);                                 // AT_CPIN?                      Whether some password is required or not
bool AT_CREG(void);                                 // AT+CREG?                   Check the registration of the ME
bool AT_CGATT(void);                              // AT+CGATT?                   Check GPRS service's status
bool AT_CGATT_1(void);                              // AT+CGATT=1                   Turn on your GPRS connection
bool AT_CIPMUX_0(void);                              // AT+CIPMUX=0                   Config single IP
bool AT_CSTT_CMNET(void);                           // AT+CSTT=\"CMNET\"            Set APN for network
bool AT_CIICR(void);                              // AT+CIICR                   Bring up wireless connection
bool AT_CIFSR(void);                              // AT+CIFSR                   Get local IP address
bool AT_CISPRT(void);                              // AT+CIPSPRT=0                  Hide character '>' when send AT+CIPSEND

bool AT_CIPSTART(char* ip_address, char* port);   // AT+CIPSTART=""TCP","IP","PORT"   Start up connection to server
bool AT_CIPSEND(void);                              // AT+CIPSEND                   Send data to remove server
bool AT_CIPSHUT(void);                              // AT+CIPSHUT                   Deactive GPRS PDP context
bool AT_CIPCLOSE(void);                              // AT+CIPCLOSE                   Close TCP or UDP connection
bool AT_CIPSTATUS(void);                           // AT+CIPSTATUS
bool AT_CSTT(void);
unsigned char AT_CSQ(void);
int AT_CLTSCHECK(void);
bool AT_CLTS1(void);
bool AT_andW(void);
bool AT_CCLK(void);
bool AT_CFUN(void);
bool AT_IPREX(void);     // Change baudrate module sim
#endif
