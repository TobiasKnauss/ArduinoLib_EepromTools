#include <EEPROM.h>
#include <FastCRC.h>

#include <MemoryTools_ByteOrder.h>

#include "EepromTools.h"

using namespace MemoryTools;

//--------------------------------------------------------------------
bool EepromTools::CalcChecksumCRC16_From (uint16_t  i_StartAddress,
                                          uint16_t  i_ByteCount,
                                          uint16_t& o_Checksum)
{
  if (!CheckAddressRange (i_StartAddress, i_ByteCount))
    return false;
  o_Checksum = 0;
  if (i_ByteCount <= 0)
    return true;

  FastCRC16 crc16;
  uint8_t byteValue = EEPROM.read (i_StartAddress);
  o_Checksum = crc16.modbus (&byteValue, 1);
  for (uint16_t index = 1; index < i_ByteCount; index++)
  {
    byteValue = EEPROM.read (i_StartAddress + index);
    o_Checksum = crc16.modbus_upd (&byteValue, 1);
  }
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::CalcChecksumCRC16_To (uint16_t  i_EndAddress,
                                        uint16_t  i_ByteCount,
                                        uint16_t& o_Checksum)
{
  if (i_ByteCount > i_EndAddress)
    return false;

  return CalcChecksumCRC16_From ( i_EndAddress - i_ByteCount,
                                  i_ByteCount,
                                  o_Checksum);
}

//--------------------------------------------------------------------
bool EepromTools::CalcChecksumCRC16_FromTo (uint16_t  i_StartAddress,
                                            uint16_t  i_EndAddress,
                                            uint16_t& o_Checksum)
{
  if (i_StartAddress > i_EndAddress)
    return false;

  return CalcChecksumCRC16_From ( i_StartAddress,
                                  i_EndAddress - i_StartAddress,
                                  o_Checksum);
}

//--------------------------------------------------------------------
bool EepromTools::CheckAddress (uint16_t i_Address)
{
  return i_Address < EEPROM.length ();
}

//--------------------------------------------------------------------
bool EepromTools::CheckAddressRange ( uint16_t  i_Address,
                                      uint16_t  i_ByteCount)
{
  return i_Address + i_ByteCount <= EEPROM.length ();
}

//--------------------------------------------------------------------
bool EepromTools::ReadBytesAndMovePtr ( uint16_t& io_Address,
                                        uint16_t  i_ByteCount,
                                        uint8_t*  i_pDestination,
                                        bool      i_InvertByteOrder)
{
  if (i_pDestination == nullptr)
    return false;
  if (!CheckAddressRange (io_Address, i_ByteCount))
    return false;
  if (i_ByteCount == 0)
    return true;

  if (i_InvertByteOrder)
  {
    for (uint16_t index = 1; index <= i_ByteCount; index++)
      i_pDestination[i_ByteCount - index] = EEPROM.read (io_Address++);
    return true;
  }

  for (uint16_t index = 0; index < i_ByteCount; index++)
    i_pDestination[index] = EEPROM.read (io_Address++);
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::ReadBytesAndMovePtr ( uint16_t&   io_Address,
                                        uint16_t    i_ByteCount,
                                        ByteBuffer* i_pDestination,
                                        bool        i_InvertByteOrder)
{
  if (i_pDestination == nullptr)
    return false;
  if (!CheckAddressRange (io_Address, i_ByteCount))
    return false;
  if (i_ByteCount == 0)
    return true;
  if (i_ByteCount > i_pDestination->get_Length ())
    return false;

  uint16_t bytesUntilEndInDestination = i_pDestination->get_Length () - i_pDestination->get_CurrentWriteAddress ();
  if (!i_pDestination->get_IsRingBuffer ()
  &&  i_ByteCount > bytesUntilEndInDestination)
    return false;

  if (i_InvertByteOrder)
  {
    for (uint16_t index = 1; index <= i_ByteCount; index++)
    {
      if (!i_pDestination->WriteValueAndMovePtr (EEPROM.read (io_Address + i_ByteCount - index)))
        return false;  // should not happen because of previous check
    }
    io_Address += i_ByteCount;
    return true;
  }

  for (uint16_t index = 0; index < i_ByteCount; index++)
  {
    if (!i_pDestination->WriteValueAndMovePtr (EEPROM.read (io_Address++)))
      return false;  // should not happen because of previous check
  }
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::ReadValueAndMovePtr ( uint16_t& io_Address,
                                        bool&     o_Value)
{
  uint8_t byteCount = sizeof (o_Value);
  if (!CheckAddressRange (io_Address, byteCount))
    return false;

  EEPROM.get (io_Address, o_Value);
  io_Address += byteCount;
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::ReadValueAndMovePtr ( uint16_t& io_Address,
                                        uint8_t&  o_Value)
{
  uint8_t byteCount = sizeof (o_Value);
  if (!CheckAddressRange (io_Address, byteCount))
    return false;

  EEPROM.get (io_Address, o_Value);
  io_Address += byteCount;
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::ReadValueAndMovePtr ( uint16_t& io_Address,
                                        int8_t&   o_Value)
{
  uint8_t byteCount = sizeof (o_Value);
  if (!CheckAddressRange (io_Address, byteCount))
    return false;

  EEPROM.get (io_Address, o_Value);
  io_Address += byteCount;
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::ReadValueAndMovePtr ( uint16_t& io_Address,
                                        uint16_t& o_Value,
                                        bool      i_InvertByteOrder)
{
  uint8_t byteCount = sizeof (o_Value);
  if (!CheckAddressRange (io_Address, byteCount))
    return false;

  EEPROM.get (io_Address, o_Value);
  if (i_InvertByteOrder)
    o_Value = ByteOrder::Invert (o_Value);
  io_Address += byteCount;
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::ReadValueAndMovePtr ( uint16_t& io_Address,
                                        int16_t&  o_Value,
                                        bool      i_InvertByteOrder)
{
  uint8_t byteCount = sizeof (o_Value);
  if (!CheckAddressRange (io_Address, byteCount))
    return false;

  EEPROM.get (io_Address, o_Value);
  if (i_InvertByteOrder)
    o_Value = ByteOrder::Invert (o_Value);
  io_Address += byteCount;
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::ReadValueAndMovePtr ( uint16_t& io_Address,
                                        uint32_t& o_Value,
                                        bool      i_InvertByteOrder)
{
  uint8_t byteCount = sizeof (o_Value);
  if (!CheckAddressRange (io_Address, byteCount))
    return false;

  EEPROM.get (io_Address, o_Value);
  if (i_InvertByteOrder)
    o_Value = ByteOrder::Invert (o_Value);
  io_Address += byteCount;
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::ReadValueAndMovePtr ( uint16_t& io_Address,
                                        int32_t&  o_Value,
                                        bool      i_InvertByteOrder)
{
  uint8_t byteCount = sizeof (o_Value);
  if (!CheckAddressRange (io_Address, byteCount))
    return false;

  EEPROM.get (io_Address, o_Value);
  if (i_InvertByteOrder)
    o_Value = ByteOrder::Invert (o_Value);
  io_Address += byteCount;
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::WriteBytesAndMovePtr (uint16_t& io_Address,
                                        uint16_t  i_ByteCount,
                                        uint8_t*  i_pSource,
                                        bool      i_InvertByteOrder)
{
  if (i_pSource == nullptr)
    return false;
  if (!CheckAddressRange (io_Address, i_ByteCount))
    return false;
  if (i_ByteCount == 0)
    return true;

  if (i_InvertByteOrder)
  {
    for (uint16_t index = 1; index <= i_ByteCount; index++)
      EEPROM.update (io_Address++, i_pSource[i_ByteCount - index]);
    return true;
  }

  for (uint16_t index = 0; index < i_ByteCount; index++)
    EEPROM.update (io_Address++, i_pSource[index]);
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::WriteBytesAndMovePtr (uint16_t&   io_Address,
                                        uint16_t    i_ByteCount,
                                        ByteBuffer* i_pSource,
                                        bool        i_InvertByteOrder)
{
  if (i_pSource == nullptr)
    return false;
  if (!CheckAddressRange (io_Address, i_ByteCount))
    return false;
  if (i_ByteCount == 0)
    return true;
  if (i_ByteCount > i_pSource->get_Length ())
    return false;

  uint16_t bytesUntilEndInSource = i_pSource->get_Length () - i_pSource->get_CurrentReadAddress ();
  if (!i_pSource->get_IsRingBuffer ()
  &&  i_ByteCount > bytesUntilEndInSource)
    return false;

  if (i_InvertByteOrder)
  {
    for (uint16_t index = 1; index <= i_ByteCount; index++)
    {
      uint8_t valueUI8;
      if (!i_pSource->ReadValueAndMovePtr (valueUI8))
        return false;  // should not happen because of previous check
      EEPROM.update (io_Address + i_ByteCount - index, valueUI8);
    }
    io_Address += i_ByteCount;
    return true;
  }

  for (uint16_t index = 0; index < i_ByteCount; index++)
  {
    uint8_t valueUI8;
    if (!i_pSource->ReadValueAndMovePtr (valueUI8))
      return false;  // should not happen because of previous check
    EEPROM.update (io_Address++, valueUI8);
  }
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::WriteValueAndMovePtr (uint16_t& io_Address,
                                        bool      i_Value)
{
  uint8_t byteCount = sizeof (i_Value);
  if (!CheckAddressRange (io_Address, byteCount))
    return false;

  EEPROM.put (io_Address, i_Value);
  io_Address += byteCount;
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::WriteValueAndMovePtr (uint16_t& io_Address,
                                        uint8_t   i_Value)
{
  uint8_t byteCount = sizeof (i_Value);
  if (!CheckAddressRange (io_Address, byteCount))
    return false;

  EEPROM.put (io_Address, i_Value);
  io_Address += byteCount;
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::WriteValueAndMovePtr (uint16_t& io_Address,
                                        int8_t    i_Value)
{
  uint8_t byteCount = sizeof (i_Value);
  if (!CheckAddressRange (io_Address, byteCount))
    return false;

  EEPROM.put (io_Address, i_Value);
  io_Address += byteCount;
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::WriteValueAndMovePtr (uint16_t& io_Address,
                                        uint16_t  i_Value,
                                        bool      i_InvertByteOrder)
{
  uint8_t byteCount = sizeof (i_Value);
  if (!CheckAddressRange (io_Address, byteCount))
    return false;

  if (i_InvertByteOrder)
    i_Value = ByteOrder::Invert (i_Value);
  EEPROM.put (io_Address, i_Value);
  io_Address += byteCount;
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::WriteValueAndMovePtr (uint16_t& io_Address,
                                        int16_t   i_Value,
                                        bool      i_InvertByteOrder)
{
  uint8_t byteCount = sizeof (i_Value);
  if (!CheckAddressRange (io_Address, byteCount))
    return false;

  if (i_InvertByteOrder)
    i_Value = ByteOrder::Invert (i_Value);
  EEPROM.put (io_Address, i_Value);
  io_Address += byteCount;
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::WriteValueAndMovePtr (uint16_t& io_Address,
                                        uint32_t  i_Value,
                                        bool      i_InvertByteOrder)
{
  uint8_t byteCount = sizeof (i_Value);
  if (!CheckAddressRange (io_Address, byteCount))
    return false;

  if (i_InvertByteOrder)
    i_Value = ByteOrder::Invert (i_Value);
  EEPROM.put (io_Address, i_Value);
  io_Address += byteCount;
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::WriteValueAndMovePtr (uint16_t& io_Address,
                                        int32_t   i_Value,
                                        bool      i_InvertByteOrder)
{
  uint8_t byteCount = sizeof (i_Value);
  if (!CheckAddressRange (io_Address, byteCount))
    return false;

  if (i_InvertByteOrder)
    i_Value = ByteOrder::Invert (i_Value);
  EEPROM.put (io_Address, i_Value);
  io_Address += byteCount;
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::WriteRange_From ( uint16_t  i_StartAddress,
                                    uint16_t  i_ByteCount,
                                    uint8_t   i_Value)
{
  if (!CheckAddressRange (i_StartAddress, i_ByteCount))
    return false;

  for (uint16_t index = 0; index < i_ByteCount; index++)
    EEPROM.update (i_StartAddress++, i_Value);
  return true;
}

//--------------------------------------------------------------------
bool EepromTools::WriteRange_To ( uint16_t  i_EndAddress,
                                  uint16_t  i_ByteCount,
                                  uint8_t   i_Value)
{
  if (i_ByteCount > i_EndAddress)
    return false;

  return WriteRange_From (i_EndAddress - i_ByteCount,
                          i_ByteCount,
                          i_Value);
}

//--------------------------------------------------------------------
bool EepromTools::WriteRange_FromTo ( uint16_t  i_StartAddress,
                                      uint16_t  i_EndAddress,
                                      uint8_t   i_Value)
{
  if (i_StartAddress > i_EndAddress)
    return false;

  return WriteRange_From (i_StartAddress,
                          i_EndAddress - i_StartAddress,
                          i_Value);
}
