#ifndef __I2CROM__
#define __I2CROM__

#define SCL PIN_B3
#define SDA PIN_B4

void I2C_time_start(void);
void I2C_time_stop(void);
void I2C_write_rom (unsigned char dat);
unsigned char I2C_read_rom (void);
void init_DS1307(void);
void DS1307_Write(unsigned char addr,unsigned char dat);
unsigned char DS1307_Read(unsigned char addr);
int8 bcd_int(int8 dat);
int8 int_bcd (int8 dat);

#endif
