#include <I2CROM.h>

void I2C_time_start(void)
{
    set_tris_B(0x0003);
    output_high(SDA);
    output_high(SCL);
    delay_us(15);
    output_low(SDA);
    delay_us(15);
    output_low(SCL);
    delay_us(15);
}
/*---------------------------------------------------------------------------*/
void I2C_time_stop(void)
{
    set_tris_B(0x0003);
    output_low(SDA);
    delay_us(15);
    output_high(SCL);
    delay_us(15);
    output_high(SDA);
}
/*---------------------------------------------------------------------------*/
void I2C_write_rom (unsigned char dat)
{
    set_tris_B(0x0003);
    unsigned char num1;
    for (num1 = 0;num1 < 8;num1 ++)
    {
        output_bit(SDA,(dat & 0x80)); 
        output_high(SCL);
        output_low(SCL);
        dat <<= 1;
    }
        output_high(SCL);
        delay_us(15);
        output_low(SCL);
}
/*---------------------------------------------------------------------------*/
unsigned char I2C_read_rom (void)
{
    set_tris_B(0x0013);
    unsigned char num1, dat;
    dat = 0x00;
    for(num1 = 0;num1 < 8;num1 ++)  
    {
        output_high(SCL);
        dat = dat << 1;
        dat = dat | input(SDA); 
        output_low(SCL);
        delay_us(15);
    }
    return dat;
}
/*---------------------------------------------------------------------------*/
void init_DS1307(void)
{
    set_tris_B(0x0003);
    output_high(SDA);
    output_high(SCL);
}
/*---------------------------------------------------------------------------*/
void DS1307_Write(unsigned char addr,unsigned char dat)
{
    dat = int_bcd(dat);
    I2C_time_start();
    I2C_write_rom(0xD0);
    I2C_write_rom(addr);
    I2C_write_rom(dat);
    I2C_time_stop();
}
/*---------------------------------------------------------------------------*/
unsigned char DS1307_Read(unsigned char addr)
{
    unsigned char Data;
    I2C_time_start();
    I2C_write_rom(0xD0);
    I2C_write_rom(addr);
    I2C_time_start();
    I2C_write_rom(0xD1);
    Data = I2C_read_rom();
    I2C_time_stop();
    Data=bcd_int(Data);
    return(Data);
}
int8 bcd_int(int8 dat)
{
   return (((dat/16) * 10) + (dat % 16));
}
int8 int_bcd (int8 dat)
{
    return (((dat/10) * 16) + (dat % 10));
    
}
