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

