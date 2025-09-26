#include <30F4013.h>
#device adc = 10

#FUSES HS                       //High speed Osc (> 4mhz for PCM/PCH) (>10mhz for PCD)
#FUSES NOCKSFSM                 //Clock Switching is disabled, fail Safe clock monitor is disabled
#FUSES NOPUT                    //No Power Up Timer
#FUSES NOBROWNOUT               //No brownout reset
#FUSES MCLR                     //Master Clear pin enabled
#FUSES NOWRT                    //Program memory not write protected
#FUSES NOPROTECT                //Code not protected from reading                  
#FUSES NODEBUG                  //No Debug mode for ICD

//!#use delay(clock=20Mhz)
//module sim 4g (uart2) )default baud = 115200
#use delay(clock=14.7456Mhz,restart_wdt)

#FUSES WDT                      //Watch Dog Timer
#FUSES WPSA512                  //Watch Dog Timer PreScalar A 1:512
#FUSES WPSB5                    //Watch Dog Timer PreScalar B 1:5

#use rs232(UART1,baud=9600,parity=N,bits=8,stream=COM_A)
//!#use rs232(UART2,baud=9600,parity=N,bits=8,stream=COM_B, ERRORS)
#use rs232(UART2,baud=115200,parity=N,bits=8,stream=COM_B, ERRORS)
#use rs232(baud=9600,parity=N,xmit=PIN_D8,rcv=PIN_D9,bits=8,stream=COM_C)






