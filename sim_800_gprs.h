/*
   Application GPRS for SIM800L
   File:      sim_800_gprs.h
   Author:    Pham Duc Long
   BirthdaY:    18/9/1995
   Day:      13/8/2018
   Company:   TPA - Tan Phat Automation
   Dev, who code in this file won't care about the microprocessor is using in core
   This API can use for many kind of microprocessor, depend on your hardware library definition.
*/

#ifndef SIM800_H
#define SIM800_H

#include "driver_sim800/driver_sim800.c"

#undef bool
#define bool unsigned char
#undef true
#define true !0
#undef false
#define false 0

#define LED_CONNECT     PIN_B11
#define LED_DISCONNECT  PIN_B12

// List function

bool Init_TCP_client(char* ip_address, char* port);      // Hàm khởi tạo kết nối với Server, trả về true: kết nối thành công, false: kết nối thất bại
bool Send_data(char* str);                           // Hàm gửi 1 chuỗi tối đa 256 byte cho Server trả về false: Không gửi được dữ liệu, true: đã gửi dữ liệu
bool Check_Connect(void);                                 // Hàm kiểm tra kết nối với Server, trả về false: Không có kết nối, true: có kết nối
unsigned char Parse_data1(char* buffer) ;                       // Hàm phân tích dữ liệu

#endif
