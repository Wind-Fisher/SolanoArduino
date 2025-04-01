# Solano Arduino Reader
These codes are meant to be flashed on an Arduino-compatible board for reading the Solano data through an I2C connection. 

## Prepare your board
The Solano Reader was tested on a **Xiao ESP32S3** board, with the i2C pins soldered following the standard i2C configuration:

- **SDA = D4 = GPIO_5**
- **SCL = D5 = GPIO_6**
- **GND**
- **VCC = 3V3**

## Prepare the i2C connector
The i2C connector follows the same order as the one used by default on Pixhawk boards : GND, SDA, SCL, VCC

It's showcased here : https://docs.px4.io/main/en/sensor_bus/i2c_general.html 

And can be verified here : https://cdn.shopify.com/s/files/1/0604/5905/7341/files/Pixhawk4-Pinouts.pdf  

## Flashing an ESP32S3
## 1. Install IDE and Dependencies

The Solano Reader was tested on a **Xiao ESP32S3** board. To set up your environment:

- Install **Arduino IDE (v2.3 and above)** and all dependencies linked to this board. Follow the instructions here until the "Bootloader mode" section:
  [Seeed Studio Xiao ESP32S3 Setup](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/#software-preparation)

Ensure that the **XIAO_ESP32S3** board is recognized when plugged in.

For **Linux users**, make sure you have the proper permissions to access the serial port. You may need to add your user to the `dialout` group:

```bash
sudo usermod -a -G dialout $USER
```

## 2. Configure Parameters

In the **Arduino IDE**, navigate to the `Tools` menu and match the # Solano Arduino Flashing

## 1. Install IDE and Dependencies

The Solano uses a **Xiao ESP32S3** board. To set up your environment:

- Install **Arduino IDE (v2.3 and above)** and all dependencies linked to this board. Follow the instructions here until the "Bootloader mode" section: [Seeed Studio Xiao ESP32S3 Setup](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/#software-preparation)

Ensure that the **XIAO\_ESP32S3** board is recognized when plugged in.

For **Linux users**, make sure you have the proper permissions to access the serial port. You may need to add your user to the `dialout` group:

```bash
sudo usermod -a -G dialout $USER
```

## 2. Configure Parameters

In the **Arduino IDE**, navigate to the `Tools` menu and match the parameters as follows:

- **Board:** "XIAO\_ESP32S3"
- **Port:** "/dev/ttyACM1" (select the COM port accordingly)
- **USB CDC On Boot:** "Enabled"
- **CPU Frequency:** "240MHz (WiFi)"
- **Core Debug Level:** "None"
- **USB DFU On Boot:** "Disabled"
- **Erase All Flash Before Sketch Upload:** "Enabled"
- **Events Run On:** "Core 1"
- **Flash Mode:** "QIO 80MHz"
- **Flash Size:** "8MB (64Mb)"
- **JTAG Adapter:** "Disabled"
- **Arduino Runs On:** "Core 1"
- **USB Firmware MSC On Boot:** "Disabled"
- **Partition Scheme:** "Default with spiffs (3MB APP/1.5MB SPIFFS)"
- **PSRAM:** "Disabled"
- **Upload Mode:** "UART0 / Hardware CDC"
- **Upload Speed:** "921600"
- **USB Mode:** "Hardware CDC and JTAG"

## 3. Upload the Code

1. Open the `.ino` file of your choice.
2. Click **Upload**.
3. Open the **Arduino Serial Monitor** to view the probe's data output.
