#ifndef MochaWaffles_MCP9808_h
#define MochaWaffles_MCP9808_h
#include <Arduino.h>
#include <Wire.h>

#define MCP9808_ADDR 0x18
#define CONFIG 0x01
#define T_UPPER 0x02
#define T_LOWER 0x03
#define T_CRIT 0x04
#define T_AMBIENT 0x05
#define MANUFAC_ID 0x06
#define DEVICE_ID 0x07
#define RESOLUTION 0x08


class MochaWaffles_MCP9808 {
 public:
  MochaWaffles_MCP9808();
  void set_resolution(int resolution);
  uint8_t read_resolution();
  double read_temperature();
  double read_temperature_F();

 private:
  uint8_t read_byte(uint8_t reg_addr);
  uint8_t read_device_id();
  uint8_t read_manufac_id();
};

#endif
  
