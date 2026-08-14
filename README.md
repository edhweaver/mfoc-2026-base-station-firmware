# mfoc-2026-base-station-firmware
This example code will communicate to the MFOC Badge to Read and Transmit NEC Codes.

Serial Monitor for the sketch will contain following when connected to a badge:

```
Register 0 Payload 0x00 : MFOC 2026 Badge V0.01a
Register 1 Payload 0x01 : 0x00 0x00 0x00 0xFF 
  Incoming NEC Address : 0x0000
  Incoming NEC Command : 0x00
  Incoming NEC Age : 0xFF
Register 2 Payload 0x02 : 0x11 0xFB 0x25 0x00 0x00 
  Outgoing NEC Address : 0xFB11
  Outgoing NEC Command : 0x25
  Retransmission Count : 0x03
  Delays between Transmission : 0x01
```
Register 0 confirms the Badge and Firmware (only has to be checked once).

Register 1 confirms last NEC Reading.  When NEC Age = 0xFF, a NEC Frame has not been received in the last 255 seconds.

Register 2 confirms the last transmit instructions.  When the Retransmission Count = 0, the Code will request 3 transmissions with 1 second delay between transmissions.

All 4 pins of the SAO connector can be directly connected to the Arduino Uno.  No addition connections are required.

```
SAO Header
+---------------------------+
|  [ 3V3 ] [ SDA ] [ NC  ]  |
|  [ GND ] [ SCL ] [ NC  ]  |
+---------------------------+
  (2x3 Pin Header Layout)



      Arduino Uno                     +-----+
         +----[PWR]-------------------| USB |--+
         |                            +-----+  |
         |         GND/RST2  [ ][ ]            |
         |       MOSI2/SCK2  [ ][ ]  A5/SCL[X] |   C5 
         |          5V/MISO2 [ ][ ]  A4/SDA[X] |   C4 
         |                             AREF[ ] |
         |                              GND[ ] |
         | [ ]N/C                    SCK/13[ ] |   B5
         | [ ]IOREF                 MISO/12[ ] |   .
         | [ ]RST                   MOSI/11[ ]~|   .
         | [X]3V3    +---+               10[ ]~|   .
         | [ ]5v    -| A |-               9[ ]~|   .
         | [X]GND   -| R |-               8[ ] |   B0
         | [ ]GND   -| D |-                    |
         | [ ]Vin   -| U |-               7[ ] |   D7
         |          -| I |-               6[ ]~|   .
         | [ ]A0    -| N |-               5[ ]~|   .
         | [ ]A1    -| O |-               4[ ] |   .
         | [ ]A2     +---+           INT1/3[ ]~|   .
         | [ ]A3                     INT0/2[ ] |   .
         | [ ]A4/SDA  RST SCK MISO     TX>1[ ] |   .
         | [ ]A5/SCL  [ ] [ ] [ ]      RX<0[ ] |   D0
         |            [ ] [ ] [ ]              |
         |  UNO_R3    GND MOSI 5V  ____________/
          \_______________________/
		  
		  http://busyducks.com/ascii-art-arduinos
```
