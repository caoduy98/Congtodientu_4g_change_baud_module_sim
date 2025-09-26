#include <dsPIC.h>

void send_byte_uart (unsigned int8 data)
{
   putchar(data,COM_B);
}
/*----------------------------------------------------------------------------*/
unsigned char read_byte_uart (void)
{
   unsigned char data;
   while (kbhit(COM_B))
   {
      data = getchar(COM_B);
   }
   return (data);
}
/*----------------------------------------------------------------------------*/
int1 Pic_uart_available (void)
{
   int1 data;
   data = kbhit(COM_B);
   return(data);
}
/*----------------------------------------------------------------------------*/
unsigned int32 Pic_run_timer (void)
{
   unsigned int32 data;
   data = get_timer23();
   data = data*1.6;
   return(data); 
}
/*----------------------------------------------------------------------------*/
void Init_timer23 (unsigned char time)
{
   setup_timer2(TMR_INTERNAL|TMR_DIV_BY_8|TMR_32_BIT );
   setup_timer3(TMR_INTERNAL|TMR_DIV_BY_8);
   set_timer23(time);
}



