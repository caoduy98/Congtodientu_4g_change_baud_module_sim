#include <main.h>
#include <math.h>
#include <val.c>
#include <stdio.h>
#include <MyComm.c>

Void system_int (void)
{
   set_tris_B(0x0003);
   set_tris_C(0x0000);
   set_tris_D(0x0200);
   set_tris_F(0x0015);
   set_tris_A(0xffff);
   output_D(0x0200);
   output_F(0x0015);
   output_B(0xFFFF);
   stage_RL1 = 1;
   output_low(Relay1);
   output_high(L_Relay1);
   stage_RL2 = 1;
   output_low(Relay2);
   output_high(L_Relay2);
   output_high(RS485_DTE);
   
   init_DS1307();
   delay_ms(100);
   
   output_high(RESET_SIM800);
   output_low(DTR_SIM800);
   Init_timer45(0);
   Init_timer(0);
   output_high(POWER_SIM800);
   delay_ms(3000);
   send_data_test(DATS, sprintf(DATS,">>>> DANG CO DIEN"));
  
}
