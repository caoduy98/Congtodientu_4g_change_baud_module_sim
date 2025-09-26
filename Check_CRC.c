
#include <Check_CRC.h>

unsigned int16 check_crc_data (unsigned int8 *data,unsigned int8 dataLength)
{
   unsigned int8 uIndex,i;
   unsigned int8 crc_H = 0xff,crc_L = 0xff;
   unsigned int16 crc_return;
   for(i = 0; i < dataLength; i++)
   {
      uIndex = crc_H ^ *data++;
      crc_H  = crc_L ^ modbus_auchCRCHi[uIndex];
      crc_L  = modbus_auchCRCLo[uIndex];
   }
   crc_return = crc_H*256 + crc_L;
   return(crc_return);
}
/*----------------------------------------------------------------------------*/