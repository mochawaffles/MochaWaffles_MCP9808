#include "MochaWaffles_MCP9808.h" // import header file

MochaWaffles_MCP9808::MochaWaffles_MCP9808(){
  Wire.begin();
}


void MochaWaffles_MCP9808::set_resolution(int resolution){
  /*
    Set MCP9808 resolution:
    0 : 0.5C | 30ms
    1 : 0.25C | 65ms
    2 : 0.125C | 130ms
    3 : 0.0625C | 250ms
  */
  Wire.beginTransmission(MCP9808_ADDR);
  Wire.write(RESOLUTION);
  switch (resolution){
    case 0:
      Wire.write(0x00);
    case 1:
      Wire.write(0x01);
    case 2:
      Wire.write(0x02);
    case 3: 
      Wire.write(0x03);
  }
  Wire.endTransmission();
}

uint8_t MochaWaffles_MCP9808::read_byte(uint8_t reg_addr){
  /* read 8 bit return */
  Wire.beginTransmission(MCP9808_ADDR);
  Wire.write(reg_addr);
  Wire.endTransmission(false);
  Wire.requestFrom(MCP9808_ADDR, 1);
  return Wire.read();
}

uint8_t MochaWaffles_MCP9808::read_device_id() {
  /* return device id */
  return read_byte(DEVICE_ID);
}

uint8_t MochaWaffles_MCP9808::read_manufac_id(){
  /* return manufacturer id */
  return read_byte(MANUFAC_ID);
}

uint8_t MochaWaffles_MCP9808::read_resolution(){
  /* return resolution */
  return read_byte(RESOLUTION);
}

double MochaWaffles_MCP9808::read_temperature(){
  /*
    Retrieve Ambient Temperature in Celsius
    Temperature Conversion: 
    if T_Ambient >= 0: T_Ambient = (upper_byte*2**4 + lower_byte*2**-4)

    if T_Ambient < 0: T_Ambient = 256 - (upper_byte*2**4 + lower_byte*2**-4)

    Refer to Datasheet page 26
  */
  Wire.beginTransmission(MCP9808_ADDR);
  Wire.write(T_AMBIENT);
  Wire.endTransmission(false);
  Wire.requestFrom(MCP9808_ADDR, 2);
  
  double temperature;
  uint8_t upper_byte = Wire.read(); // read 8 bits
  uint8_t lower_byte = Wire.read(); // read 8 bits

  if ((upper_byte & 0x80) == 0x80){}; // Ta > Tcrit
  if ((upper_byte & 0x40) == 0x40){}; // Ta > Tupper
  if ((upper_byte & 0x20) == 0x20){}; // Ta < Tlower

  upper_byte = upper_byte & 0x1F; // clear flag bits

  if ((upper_byte & 0x10) == 0x10){
    upper_byte = upper_byte & 0x0F;
    temperature = 256.0 - (16.0*upper_byte + lower_byte/16.0);
  }
  else 
    temperature = (16.0*upper_byte + lower_byte/16.0);
  
  return temperature;
}

double MochaWaffles_MCP9808::read_temperature_F(){
  /* call read_temperature() function and convert to Fahrenheit */
  double temp_C = read_temperature();
  return (1.8*temp_C) + 32.0;
}
