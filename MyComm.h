
#include <Check_CRC.c>


unsigned int8 Buffer_Volts[10] = {0,0,0,0,0,0,0,0,0,0};
unsigned int8 Buffer_Amps[10] = {0,0,0,0,0,0,0,0,0,0};
unsigned int8 Buffer_Watts[10] = {0,0,0,0,0,0,0,0,0,0};
unsigned int8 Buffer_VAr[10] = {0,0,0,0,0,0,0,0,0,0};
unsigned int8 Buffer_KWH[10] = {0,0,0,0,0,0,0,0,0,0};
unsigned int8 Buffer_KVARH[10] = {0,0,0,0,0,0,0,0,0,0};
unsigned int8 Tx_buffer[8] = {0,0,0,0,0,0,0,0};


#define LED1   PIN_B5
#define LED2   PIN_B6
#define LED3   PIN_B7
#define LED4   PIN_B8

#define Relay1 PIN_C13
#define Relay2 PIN_C14

#define L_Relay1 PIN_B9
#define L_Relay2 PIN_B10

#define BT1    PIN_B0
#define BT2    PIN_B1
//!#define RING   PIN_A11

#define RESET_SIM800 PIN_D2
#define DTR_SIM800   PIN_D1
#define POWER_SIM800 PIN_B2

#define RS485_DTE    PIN_D0

/* Dia chi thanh ghi Modbus doi voi cong to 3 pha */
#define Volts_L   0xCE     //Average line to line volts
//#define Volts_L   0x00    //Average line to line volts
#define Amps_L    0x2E     //Average line current.
#define Watts_L   0x34     //Total system power.
#define VAr_L     0x3C     //Total system VAr. 
#define PF_L      0x3E     //Total system power factor
#define Freq_L    0x46

#define KWH_H     0x01
#define KWH_L     0x56
#define KVARH_H   0x01
#define KVARH_L   0x58


#define U1TXREG   0x0210
#define U1STA     0x020E

char DATS[256];
char DATC[5];
int1 stage_RL1 = 1,stage_RL2 = 1,stage_SYS = 1;
int16 relayAlarm1 = 0, relayAlarm2 = 0;
int16 relayOff1 = 0, relayOff2 = 0;

char _server[] = "14.248.84.128";
char _port[] = "9162";
unsigned char _ID[] = "0140";

char VOLT[5],AMPE[5],POWER[8],ENERGY_H[8],ENERGY_L[8],STR_DAYS[3],STR_MONTHS[3],STR_YEARS[3],STR_HOURS[3],STR_MINUTES[3],STR_SECONDS[3];
unsigned int16 Volt_meter = 2205, Current_meter = 305, Power_meter = 10000;
unsigned int32 Energy_meter = 2455656779;
unsigned char Sign = 0;
unsigned char count_bt1 = 0,count_bt2 = 0,count_bt3 = 0,count_bt4 = 0;
char string_RL1[2],string_RL2[2],string_SYS[2];
unsigned char MyCSQ = 0;

char count1,count2,count3,count4,count5,count6,count7,count8,count9,count10,count11,count12,count13,count14,count15,count16;

unsigned int16 TimeOutToServer = 0;
unsigned int8 TimeSendDataServer = 0;
unsigned char remem_hours = 0,remem_minuts = 0,remem_seconds = 0;
unsigned char hours = 0,minute = 0,seconds = 0;
unsigned char days = 0,months = 0,years = 0;

void send_data_modbus_F04(int8 slave, int8 First_regis, int8 Second_regis,int8 leght);
unsigned int32 Time_stick (void);
void Init_timer45 (unsigned char time);
void Send_address_power_meter (unsigned int32 time);
void send_data_test (unsigned char *data, unsigned char lengt);
void Read_data_power_meter (unsigned char type);
void convert_dec_to_string (char type,unsigned int16 dat);
void send_automatic_powermeter (void);
unsigned int32 convert_read_powermeter_to_dec (char dot, int32 dat1,int32 dat2,int32 dat3,int32 dat4);
void control_sleep_simcom (void);
void Read_server_respond(void);               // Tách các câu lệnh phản h�"i từ server
void Check_CSQ (unsigned char data_CSQ);
void read_time_for_send_server (void);



