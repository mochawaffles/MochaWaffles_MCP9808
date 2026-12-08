# MochaWaffles MCP9808
Arduino library for the MCP9808 I2C temperature sensor from Microchip Technology <br>
Easy to startup:
```
#include "MochaWaffles_MCP9808.h"
MochaWaffles_MCP9808 mcp = MochaWaffles_MCP9808();

void setup() {
Serial.begin(9600);
mcp.set_resolution(3);
}
```


## Examples
- `mcp.set_resolution(n)`: Set temperature read resolution, input 0, 1, 2, 3
- `mcp.read_temperature()`: return temperature in Celsius 
- `mcp.read_temperature_F()`: return temperature in Fahrenheit 
