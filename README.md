# Arduino Library "EepromTools"

## Source
This library is available at [Github repository][Github_EepromTools] and [PlatformIO registry][PlatformIO_EepromTools].

## Description
EepromTools is a C++ library for Arduino that provides a single static class of the same name.\
The functions of that class read and write data from/to EEPROM with automatic address incrementation, check if the current EEPROM address is valid, and calculate CRC checksum on a given EEPROM range.

The read or written data is of the following types:

- boolean: `bool`
- numeric: `uint8_t`, `int8_t`, `uint16_t`, `int16_t`, `uint32_t`, `int32_t`.
- bytes: a given number of bytes from/to a RAM address (`uint8_t*`)

The byte order of `uint16_t`, `int16_t`, `uint32_t`, `int32_t`, and the bytes from/to RAM can be inverted during reading and writing.

## Usage
The class has no constructor; all methods are `static`.

The functions of the class take the EEPROM address as a `uint16_t&` reference, therefore no constants or literals can be used, but that's not the intention anyway.\
The purpose of the functions is reading and writing multiple values in a row, without having to calculate the next address manually, because the address is automatically incremented according to the size of the read/written value or data.

Example for writing and checksum calculation:
```c++
static const bool c_InvertByteOrder = true;  // set 'true' if you want to store the values in human-readable byte order.

bool     deviceIdsUsed;
bool     messageIdUsed;
uint32_t deviceId;
char     deviceName[32];
uint16_t payloadBuffersSize;

uint16_t address = startAddress;
bool isOK = true;
isOK &= EepromTools::WriteValueAndMovePtr (address, deviceIdsUsed);
isOK &= EepromTools::WriteValueAndMovePtr (address, messageIdUsed);
isOK &= EepromTools::WriteValueAndMovePtr (address, deviceId, c_InvertByteOrder);
isOK &= EepromTools::WriteBytesAndMovePtr (address, sizeof (deviceName), (uint8_t*)deviceName, false);
isOK &= EepromTools::WriteValueAndMovePtr (address, payloadBuffersSize, c_InvertByteOrder);
uint16_t eepromConfigDataSize = address - startAddress;

uint16_t checksum;
isOK &= EepromTools::CalcChecksumCRC16_From (i_Address, eepromConfigDataSize, checksum);
isOK &= EepromTools::WriteValueAndMovePtr (address, checksum, c_InvertByteOrder);
```

Example for reading and checksum calculation:
```c++
static const bool c_InvertByteOrder = true;  // set 'true' if you want to store the values in human-readable byte order.

bool     deviceIdsUsed;
bool     messageIdUsed;
uint32_t deviceId;
char     deviceName[32];
uint16_t payloadBuffersSize;

uint16_t address = startAddress;
bool isOK = true;
isOK &= EepromTools::ReadValueAndMovePtr (address, deviceIdsUsed);
isOK &= EepromTools::ReadValueAndMovePtr (address, messageIdUsed);
isOK &= EepromTools::ReadValueAndMovePtr (address, deviceId, c_InvertByteOrder);
isOK &= EepromTools::ReadBytesAndMovePtr (address, sizeof (deviceName), (uint8_t*)deviceName, false);
isOK &= EepromTools::ReadValueAndMovePtr (address, payloadBuffersSize, c_InvertByteOrder);
uint16_t eepromConfigDataSize = address - startAddress;

uint16_t checksumFromEEPROM = 0;
isOK &= EepromTools::ReadValueAndMovePtr (address, checksumFromEEPROM, c_InvertByteOrder);

uint16_t checksum;
isOK &= EepromTools::CalcChecksumCRC16_From (startAddress, eepromConfigDataSize, checksum);
isOK &= checksum == checksumFromEEPROM;
```

If parts of EEPROM need to be erased, the functions `WriteRange_...()` can be used to fill a given range in EEPROM with a specified byte value.\
The range can be defined using
- start address and size: `WriteRange_From()`
- end address and size: `WriteRange_To()`
- start and end address: `WriteRange_FromTo()`

## Dependencies
- Arduino
- frankboesing/FastCRC @ ^1.41
- tobiasknauss/ByteOrder @ ^0.3.0

## Notices

### Updates

The github repsitory (link above) may contain newer versions of the library and/or enhancements and corrections in the README.\
Code changes will be published in the PlatformIO registry soon after, but other types of changes may appear delayed because creating a new version number --which is requires for every publication-- is pointless if only the README or other non-code-related files are changed.



[Github_EepromTools]: https://github.com/TobiasKnauss/ArduinoLib_EepromTools
[PlatformIO_EepromTools]: https://registry.piolabs.com/libraries/tobiasknauss/EepromTools
