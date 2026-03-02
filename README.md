# Genesis - WiFi Controlled Robot Car

A wireless robot car project built with ESP8266 that can be controlled over WiFi using HTTP commands.

## Overview

This project creates a WiFi-controlled robot car using an ESP8266 microcontroller. The robot acts as a web server and responds to HTTP GET requests to control its movement and speed.

## Hardware Requirements

- **ESP8266 Development Board** (NodeMCU/Wemos D1 Mini)
- **2x DC Motors** (for differential drive)
- **Motor Driver Module** (L298N or similar H-bridge)
- **Robot Car Chassis**
- **Battery Pack** (for motors)
- **Jumper Wires**
- **Breadboard** (optional)

## Pin Configuration

| Function | ESP8266 Pin | GPIO | Arduino Pin |
|----------|-------------|------|-------------|
| Motor A Pin 1 | D1 | GPIO5 | 5 |
| Motor A Pin 2 | D2 | GPIO4 | 4 |
| Motor A Enable | D3 | GPIO0 | 0 |
| Motor B Pin 1 | D5 | GPIO14 | 14 |
| Motor B Pin 2 | D6 | GPIO12 | 12 |
| Motor B Enable | D7 | GPIO2 | 2 |

## Circuit Diagram

```
ESP8266          L298N Motor Driver
D1 (GPIO5)   ->  IN1
D2 (GPIO4)   ->  IN2
D3 (GPIO0)   ->  ENA
D5 (GPIO14)  ->  IN3
D6 (GPIO12)  ->  IN4
D7 (GPIO2)   ->  ENB

Motor Driver     Motors
OUT1, OUT2   ->  Left Motor
OUT3, OUT4   ->  Right Motor
```

## Setup Instructions

1. **Install Arduino IDE** with ESP8266 board support
2. **Install ESP8266WiFi Library** (usually included)
3. **⚠️ IMPORTANT: Update WiFi Credentials** in `genesis.ino`:
   ```cpp
   const char* ssid = "YourWiFiName";
   const char* password = "YourWiFiPassword";
   ```
4. **Connect Hardware** according to pin configuration
5. **Upload Code** to ESP8266
6. **Monitor Serial Output** for IP address

## Control Commands

Send HTTP GET requests to the robot's IP address:

| Command | URL | Action |
|---------|-----|--------|
| Forward | `http://[IP]/I` | Move forward |
| Backward | `http://[IP]/J` | Move backward |
| Left | `http://[IP]/K` | Turn left (tank turn) |
| Right | `http://[IP]/L` | Turn right (tank turn) |
| Stop | `http://[IP]/O` | Stop all motors |
| Speed | `http://[IP]/[0-1023]` | Set motor speed |

## Usage Examples

1. **Find Robot IP**: Check serial monitor after WiFi connection
2. **Control via Browser**:
   - Navigate to `http://192.168.1.100/I` (replace with actual IP)
   - Robot will move forward and respond with the command
3. **Speed Control**:
   - Send `http://192.168.1.100/512` to set medium speed
   - Speed range: 0-1023 (mapped to PWM 0-255)

## Features

- ✅ WiFi connectivity
- ✅ HTTP web server
- ✅ Directional movement control
- ✅ Variable speed control
- ✅ Tank-style turning
- ✅ Command echo response
- ✅ Serial debugging output

## Troubleshooting

**WiFi Connection Issues:**
- Verify SSID and password
- Check WiFi signal strength
- Ensure 2.4GHz network (ESP8266 doesn't support 5GHz)

**Motor Not Moving:**
- Check wiring connections
- Verify motor driver power supply
- Test motors independently
- Check PWM pin assignments

**No Response to Commands:**
- Confirm robot IP address
- Test with ping command
- Check firewall settings
- Verify HTTP request format

## Future Enhancements

- Mobile app interface
- Sensor integration (ultrasonic, camera)
- Web-based control panel
- Autonomous navigation
- Speed feedback control

## Security Note

⚠️ **Never commit your actual WiFi credentials to version control!** Always use placeholder values in your public repositories.

## License

This project is open source. Feel free to modify and improve!

## Author

Created as a foundational robotics project for learning ESP8266 and motor control.