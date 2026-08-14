#include <Wire.h>

#define DEVICE_ADDRESS 0x24

char buffer[64];

char print_buffer[64];
byte i2c_buffer[64];
char counter;
char left_to_transmit;

void setup() {
  Wire.begin();
  Wire.setClock(20000);
  Wire.setWireTimeout(500000, true); 
  Serial.begin(9600);
  while (!Serial); // Wait for Serial Monitor to open
  Serial.println("\nI2C Initializing...");
}

void set_i2c_address(char location){
  // 1. Point to the register you want to read from
  Wire.beginTransmission(DEVICE_ADDRESS);
  Wire.write(location);
  Wire.endTransmission(true);
  delay(400);
}

// Write x-bytes from the Device Address
void write_i2c_address(char * data, int size){
  byte count = 0;
  Wire.beginTransmission(DEVICE_ADDRESS);
  for (int count = 0; count < size; count++) {
    Wire.write(data[count]);
    delay(20);
  }
  Wire.endTransmission(true);
  delay(400);
}

// Read x-bytes from the Device Address
void read_i2c_address(char * data, int size){
  byte count = 0;
  Wire.requestFrom(DEVICE_ADDRESS, size);
  data[count] = Wire.read();
  count = count + 1;
  delay(20);
  while (Wire.available()) {
    data[count] = Wire.read();
    count = count + 1;
    delay(20);
  }
  Wire.endTransmission(true);
  delay(400);
}

byte incomingByte;

void loop() {

  //==========================================================================
  //
  //  Register 0 (Board Identifier and Firmware Version)
  //    i2c_buffer[0] - Value of 0
  //    i2c_buffer[1 - 23] - Version Information
  //
  //==========================================================================

  // Set I2C to read Version Information
  set_i2c_address(0);

  // Read Data from Register 0
  read_i2c_address(i2c_buffer, 24);

  // print contents of Register 0, stop once byte 0xFF is read
  sprintf(print_buffer, "Register 0 Payload 0x%02X : ", i2c_buffer[0]);
  Serial.print(print_buffer);
  for (int i = 1; i < 24; i++) {
    if ((i2c_buffer[i] != 0xFF) && (i2c_buffer[i] != 0x00))
    {
      sprintf(print_buffer, "%c", i2c_buffer[i]);
      Serial.print(print_buffer);
    }
    else
    {
      i = 24;
    }
  }
  Serial.println();

  //==========================================================================
  //
  //  Register 1 (Last received NEC Frame)
  //    i2c_buffer[0] - Value of 1
  //    i2c_buffer[1 - 2] - Last receive NEC Frame Address
  //    i2c_buffer[3] - Last receive NEC Frame Command
  //    i2c_buffer[4] - Seconds since NEC Frame was received
  //
  //==========================================================================

  // Set I2C to read incoming NEC Frame information
  set_i2c_address(1);

  // Read Data from Register 1
  read_i2c_address(i2c_buffer, 5);

  // print contents of Register 1
  sprintf(print_buffer, "Register 1 Payload 0x%02X : ", i2c_buffer[0]);
  Serial.print(print_buffer);
  for (int i = 1; i < 5; i++) {
    sprintf(print_buffer, "0x%02X ", i2c_buffer[i]);
    Serial.print(print_buffer);
  }
  Serial.println();

  // print NEC Frame Address
  sprintf(print_buffer, "  Incoming NEC Address : 0x%02X%02X", i2c_buffer[1], i2c_buffer[2]);
  Serial.println(print_buffer);

  // print NEC Frame Command
  sprintf(print_buffer, "  Incoming NEC Command : 0x%02X", i2c_buffer[3]);
  Serial.println(print_buffer);

  // print Age of NEC Frame
  sprintf(print_buffer, "  Incoming NEC Age : 0x%02X", i2c_buffer[4]);
  Serial.println(print_buffer);

  //==========================================================================
  //
  //  Register 2 (Transmit NEC Frame)
  //    i2c_buffer[0] - Value of 1
  //    i2c_buffer[1 - 2] - NEC Frame Address to Transmit
  //    i2c_buffer[3] - NEC Frame Command to Transmit
  //    i2c_buffer[4] - Times to Repeat NEC Frame Transmission
  //    i2c_buffer[5] - Seconds between each Repeated Transmission
  //
  //==========================================================================

  // Set I2C to read Transmit Instructions for NEC Frame
  set_i2c_address(2);

  // Read Data from Register 2
  read_i2c_address(i2c_buffer, 6);

  // print contents of Register 2
  sprintf(print_buffer, "Register 2 Payload 0x%02X : ", i2c_buffer[0]);
  Serial.print(print_buffer);
  for (int i = 1; i < 6; i++) {
    sprintf(print_buffer, "0x%02X ", i2c_buffer[i]);
    Serial.print(print_buffer);
  }
  Serial.println();

  // Write to Register 2 if no current transmission are pending
  if ((i2c_buffer[0] == 2) && (i2c_buffer[4] < 1))
  {
    // Register Value
    i2c_buffer[0] = 2;

    // NEC Frame Address 0xFB11
    i2c_buffer[1] = 0xFB;
    i2c_buffer[2] = 0x11;

    // NEC Frame Command 0x25
    i2c_buffer[3] = 0x25;

    // Repeat NEC Frame Transmission 3 Times
    i2c_buffer[4] = 0x03;

    // Delay NEC Frame Transmission 1 Second
    i2c_buffer[5] = 0x01;

    // Write Data to Transmit Instructions for NEC Frame
    write_i2c_address(i2c_buffer, 6);

    // print NEC Frame Address
    sprintf(print_buffer, "  Outgoing NEC Address : 0x%02X%02X", i2c_buffer[1], i2c_buffer[2]);
    Serial.println(print_buffer);

    // print NEC Frame Command
    sprintf(print_buffer, "  Outgoing NEC Command : 0x%02X", i2c_buffer[3]);
    Serial.println(print_buffer);

    // print Retransmission Count
    sprintf(print_buffer, "  Retransmission Count : 0x%02X", i2c_buffer[4]);
    Serial.println(print_buffer);

    // print Delay between each Retransmission
    sprintf(print_buffer, "  Delays between Transmission : 0x%02X", i2c_buffer[5]);
    Serial.println(print_buffer);
  }

  Serial.println();
  delay(1000);
}
