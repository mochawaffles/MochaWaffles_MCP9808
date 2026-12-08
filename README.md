# MochaWaffles MCP9808
Arduino library for the MCP9808 I2C temperature sensor from Microchip Technology
```
#include "MochaWaffles_MCP9808.h"
mcp.set_resolution(3);
```
- `resolution`: Set temperature read resolution, input 0, 1, 2, 3 (lowest - highest)

## Examples
- `mcp.read_temperature()`: return temperature in Celsius 
- `mcp.read_temperature_F()`: return temperature in Fahrenheit 
