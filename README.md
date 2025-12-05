# Matter PIR Motion Sensor

This example demonstrates a PIR motion sensor for Home Assistant using the BTE16-19 PIR Motion Sensor Module with the Waveshare ESP32-H2-Zero module.

The application creates an occupancy sensor (binary sensor) on endpoint 1 that reports motion detection status to Home Assistant via Matter.

## Hardware

- **Waveshare ESP32-H2-Zero** - ESP32-H2 development board with Thread support
- **BTE16-19 PIR Motion Sensor Module** - 3-pin PIR sensor (VCC, GND, OUT)

### BTE16-19 Behavior

**Important:** The BTE16-19 module has inverted logic:

- **OUT pin HIGH (voltage present)** = NO motion detected
- **OUT pin LOW (no voltage)** = Motion detected

The driver automatically handles this inverted logic.

## Wiring Connection

Connect the BTE16-19 PIR sensor to the Waveshare ESP32-H2-Zero:

| ESP32-H2-Zero Pin | BTE16-19 Pin | Description             |
| ----------------- | ------------ | ----------------------- |
| 3V3               | VCC          | Power supply            |
| GND               | GND          | Ground                  |
| GPIO 3            | OUT          | Motion detection signal |

**Notes:**

- The default GPIO pin for the PIR sensor is **GPIO 3**
- You can change the GPIO pin through `idf.py menuconfig` → `Example Configuration` → `PIR Data Pin`
- Make sure the GPIO pin you choose is available and not used by other peripherals
- GPIO 9 is reserved for the factory reset button

## Building and Flashing

See the [ESP-Matter documentation](https://docs.espressif.com/projects/esp-matter/en/latest/esp32/developing.html) for detailed instructions on building and flashing.

### Quick Start

1. Set up the ESP-Matter environment:

```bash
cd $ESP_MATTER_PATH
./install.sh
. ./export.sh
```

2. Navigate to the project directory:

```bash
cd pir_motion_sensor
```

3. Set the target to ESP32-H2:

```bash
idf.py set-target esp32h2
```

4. Build and flash:

```bash
idf.py build
idf.py flash monitor
```

## Configuration

### GPIO Pin Configuration

To change the PIR sensor GPIO pin:

```bash
idf.py menuconfig
```

Navigate to: `PIR Motion Sensor Configuration` → `PIR Data Pin` and set your desired GPIO number.

## Usage with Home Assistant

### 1. Commission the Device

Using the Matter integration in Home Assistant or chip-tool:

```bash
# Using chip-tool (commissioning via Thread)
chip-tool pairing ble-thread <node-id> hex:<operational-dataset> 20202021 3840
```

Or use Home Assistant's Matter integration to commission via QR code or manual pairing code.

### 2. Monitor the Sensor

Once commissioned, the PIR motion sensor will appear in Home Assistant as a binary sensor showing:

- **ON/Detected** - Motion is detected
- **OFF/Clear** - No motion detected

### 3. Using chip-tool to test

You can also use chip-tool to subscribe to occupancy events:

```bash
# Interactive mode
chip-tool interactive start

# Subscribe to occupancy sensor
> occupancysensing subscribe occupancy 1 10 <node-id> 1
```

The sensor will report:

- `occupancy: 1` when motion is detected
- `occupancy: 0` when no motion is detected

## Factory Reset

Press and hold the button on GPIO 9 for 5 seconds to perform a factory reset.

## Troubleshooting

### Sensor not detecting motion

1. Check the wiring connections
2. Verify the PIR sensor is powered (VCC = 3.3V)
3. Test the sensor independently - the OUT pin should go LOW when motion is detected
4. Check the GPIO pin configuration matches your wiring
5. Monitor the logs: `idf.py monitor` - you should see "Motion state changed" messages

### Device not commissioning

1. Ensure Thread network is properly configured
2. Check that the commissioning window is open
3. Factory reset and try commissioning again

### GPIO conflicts

If you experience GPIO conflicts, change the PIR_DATA_PIN through menuconfig to an unused GPIO pin.
