#include "EepromTools.h"

class CTest
{
public:
  int m_Value = 1;
};

uint8_t*    m_pArray1 = nullptr;
uint8_t*    m_pArray2 = nullptr;
ByteBuffer* m_pBuffer = nullptr;

void setup ()
{
  //--------------------------------------------------------------------

  uint16_t checksum = 0;
  uint16_t address = 0;

  EepromTools::CalcChecksumCRC16_From   (0, 1, checksum);
  EepromTools::CalcChecksumCRC16_To     (0, 1, checksum);
  EepromTools::CalcChecksumCRC16_FromTo (0, 1, checksum);

  EepromTools::CheckAddress (1);
  EepromTools::CheckAddressRange (1, 2);

  bool      valueB    = false;
  uint8_t   valueUI8  = 0;
  int8_t    valueI8   = 0;
  uint16_t  valueUI16 = 0;
  int16_t   valueI16  = 0;
  uint32_t  valueUI32 = 0;
  int32_t   valueI32  = 0;

  EepromTools::ReadBytesAndMovePtr (address, 2, m_pArray1, false);
  EepromTools::ReadBytesAndMovePtr (address, 2, m_pBuffer, false);
  EepromTools::ReadValueAndMovePtr (address, valueB);
  EepromTools::ReadValueAndMovePtr (address, valueUI8);
  EepromTools::ReadValueAndMovePtr (address, valueI8);
  EepromTools::ReadValueAndMovePtr (address, valueUI16, false);
  EepromTools::ReadValueAndMovePtr (address, valueI16,  false);
  EepromTools::ReadValueAndMovePtr (address, valueUI32, false);
  EepromTools::ReadValueAndMovePtr (address, valueI32,  false);

  EepromTools::WriteBytesAndMovePtr (address, 2, m_pArray2, false);
  EepromTools::WriteBytesAndMovePtr (address, 2, m_pBuffer, false);
  EepromTools::WriteValueAndMovePtr (address, valueB);
  EepromTools::WriteValueAndMovePtr (address, valueUI8);
  EepromTools::WriteValueAndMovePtr (address, valueI8);
  EepromTools::WriteValueAndMovePtr (address, valueUI16, false);
  EepromTools::WriteValueAndMovePtr (address, valueI16,  false);
  EepromTools::WriteValueAndMovePtr (address, valueUI32, false);
  EepromTools::WriteValueAndMovePtr (address, valueI32,  false);

  EepromTools::WriteRange_From   (1, 2, 3);
  EepromTools::WriteRange_To     (1, 2, 3);
  EepromTools::WriteRange_FromTo (1, 2, 3);
}

void loop ()
{
}
