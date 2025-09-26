/*
   Driver for SIM800L
   File:      driver_sim800.h
   Author:    Pham Duc Long
   BirthdaY:    18/9/1995
   Day:      13/8/2018
   Company:   TPA - Tan Phat Automation
   This API can use for many kind of microprocessor, depend on your hardware library definition.
*/

#ifndef AT_CMD_H
#define AT_CMD_H

#ifdef bool 
   #undef bool
   #define bool unsigned char
#else
   #define bool unsigned char
#endif
   

#undef true
#define true !0
#undef false
#define false 0

#define PIC                           // Sửa định nghĩa 

#ifdef Arduino                              // Sửa định nghĩa
   #include "Arduino.h"
   #define Send_uart(X); Serial1.write(X);         // Hàm gửi 1 byte qua cổng UART (để kèm dấu ; trong define)
   #define Read_uart() Serial1.read()            // Hàm đọc 1 byte qua cổng UART
   #define Uart_available() Serial1.available()   // Hàm kiểm tra xem có dữ liệu nhận từ cổng UART không?
   #define Run_timer() micros()               // Hàm đếm thời gian timer

void Init_timer(unsigned char t);               // Bắt đầu đêm timer t

#endif

#ifdef PIC
   #include <dsPIC.c>                           // Chèn các thư viện cần sử dụng: thư viện UART, thư viện Timer
   #define Send_uart(X) send_byte_uart(X);      // Chèn hàm gửi 1 byte qua UART 
   #define Read_uart() read_byte_uart()        // Chèn hàm nhận 1 byte qua UART
   #define Uart_available() Pic_uart_available()                   // Chèn hàm kiểm tra xem có dữ liệu nhận từ cổng UART không?
   #define Run_timer()  Pic_run_timer()                       // Chèn hàm đếm thời gian chạy timer trả về unsigned long, đơn vị us
   #define Init_timer(X) Init_timer23(X) 
//void Init_timer(unsigned char time);               // Bắt đầu đêm timer t

#endif

void Send_uart_str(char *str);             // Buffer max: 256 byte
void Send_uart_strln(char* str);             // Buffer max: 256 byte

   #define fs(X) Send_uart(X);
   #define gsx123(X) Send_uart_str(X);

#ifdef A
   #undef A
#endif

#ifdef B
   #undef B
#endif

#ifdef C
   #undef C
#endif
   
#define A Send_uart('A');
#define B Send_uart('B');
#define C Send_uart('C');
#define D Send_uart('D');
#define E Send_uart('E');
#define F Send_uart('F');
#define G Send_uart('G');
#define H Send_uart('H');
#define I Send_uart('I');
#define J Send_uart('J');
#define K Send_uart('K');
#define L Send_uart('L');
#define M Send_uart('M');
#define N Send_uart('N');
#define O Send_uart('O');
#define P Send_uart('P');
#define Q Send_uart('Q');
#define R Send_uart('R');
#define S Send_uart('S');
#define T Send_uart('T');
#define U Send_uart('U');
#define V Send_uart('V');
#define W Send_uart('W');
#define X Send_uart('X');
#define Y Send_uart('Y');
#define Z Send_uart('Z');
 
#define Time_out_type unsigned char
#define INIT1 0
#define RUN1 1
extern char Request_buff[50];

bool Receive_uart(char* buffer, unsigned int32 time_out);                  // Receive string with UART and save in buffer
//bool Time_out1(Time_out_type cmd, unsigned int32 time_out, unsigned char timer);   // Set timeout for send AT command
void Clear_array(char* array, unsigned int16 length);                        // Clear array
void Receive_AT_respond(char* buffer, unsigned int32 time_out);               // Tách các câu trả lời trong 1 gói tin phản hồi

#endif
