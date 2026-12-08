#include "MochaWaffles_MCP9808.h"

MochaWaffles_MCP9808 mcp = MochaWaffles_MCP9808();

void setup() {
  Serial.begin(9600);
  /* 
  Set resolution
  Input | Resolution (C) | Req'd Delay Time (ms)
    0           0.5                 30
    1           0.25                65
    2           0.125               130
    3           0.0625              250
  */
  mcp.set_resolution(3); 
}

void loop() {
  /* 
  Read and return temperature readings in Celsius and Fahrenheit 
  adjust delay according to desired resolution
  */
  double temperature_C = mcp.read_temperature();
  double temperature_F = mcp.read_temperature_F();
  Serial.print(temperature_C, 3);
  Serial.print('\t');
  Serial.println(temperature_F, 3);
  delay(500);
}
