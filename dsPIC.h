
#ifndef dsPIC_H
#define dsPIC_H

#include <stdio.h>
#include <string.h>

void send_byte_uart (unsigned int8 data);
unsigned char read_byte_uart (void);
int1 Pic_uart_available (void);
unsigned int32 Pic_run_timer (void);
void Init_timer23 (unsigned char time);
/*----------------------------------------------------------------------------*/

