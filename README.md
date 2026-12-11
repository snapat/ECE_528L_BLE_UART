# ECE 528/L - Robotics and Embedded Systems with Lab
**CSU Northridge**

**Department of Electrical and Computer Engineering**

## Bluetooth Low Energy (BLE) Lab
The Bluetooth Low Energy (BLE) lab interfaces with the following:

* User LEDs of the TI MSP432 LaunchPad
* Pololu Gearmotor with Encoder - [Product Link](https://www.pololu.com/product/3675)
* Adafruit Bluefruit LE UART Friend - Bluetooth Low Energy (BLE) Module - [Product Link](https://www.adafruit.com/product/2479)

## Pre-Lab Assignment
1. Bluetooth Low Energy (BLE) is the low-power version of Bluetooth that was introduced in Bluetooth 4.0. It is made for devices that send small amounts of data, like sensors. BLE uses much less power than regular (Classic) Bluetooth because the radio sleeps between short transmissions, while Classic Bluetooth keeps a continuous link for things like audio. Both use the 2.4 GHz band and have a similar range (about 10 m to 100 m depending on the transmit power).

2. GAP stands for Generic Access Profile. It controls advertising and connections, so it decides how a device is seen and how two devices connect. A Peripheral is a small, low-power device that advertises and waits for a connection (the BLE UART module). A Central is a more powerful device that scans for peripherals and starts the connection (the phone).

3. GATT stands for Generic Attribute Profile. It defines how two connected BLE devices transfer data using Services and Characteristics. The peripheral is the GATT server that holds the data, and the central is the GATT client that sends requests to it.
   * Profile: a pre-defined collection of Services for one use case (for example, the Heart Rate Profile).
   * Service: a group of related Characteristics, identified by a UUID.
   * Characteristic: a single data value that can be read, written, or notified, identified by a UUID.

4. An advertising packet is a small packet that a peripheral broadcasts at a set interval before a connection so that central devices can find it. It can hold up to 31 bytes of data, such as the device name, flags, service UUIDs, transmit power, and manufacturer data.

5. A UUID is a unique number that identifies a Service or a Characteristic. 16-bit UUIDs are used for the standard ones defined by the Bluetooth SIG. 128-bit UUIDs are used for custom services (like the Nordic UART Service on the BLE UART module) so that they do not conflict with any other UUID.

6. The UCMSB bit (Bit 13) of the UCAxCTLW0 register. 0 = LSB first, 1 = MSB first.

7.

| Pin | Mnemonic | Input Pin Primary Function | Output Pin Primary Function |
|---|---|---|---|
| P2.2 | PM_UCA1RXD / PM_UCA1SOMI | eUSCI_A1 UART RXD / SPI SOMI | eUSCI_A1 SPI SOMI |
| P2.3 | PM_UCA1TXD / PM_UCA1SIMO | eUSCI_A1 SPI SIMO | eUSCI_A1 UART TXD / SPI SIMO |
| P3.2 | PM_UCA2RXD / PM_UCA2SOMI | eUSCI_A2 UART RXD / SPI SOMI | eUSCI_A2 SPI SOMI |
| P3.3 | PM_UCA2TXD / PM_UCA2SIMO | eUSCI_A2 SPI SIMO | eUSCI_A2 UART TXD / SPI SIMO |

8.
```c
void P2_2_and_P2_3_Init()
{
    P2->SEL0 |= 0x0C;
    P2->SEL1 &= ~0x0C;
}
```

## References
1. Adafruit, "Introduction to Bluetooth Low Energy": https://learn.adafruit.com/introduction-to-bluetooth-low-energy
2. Texas Instruments, MSP432P4xx Technical Reference Manual (SLAU356I), Section 24.4 (eUSCI_A UART Registers) and Section 12.2.6 (Function Select Registers).
3. Texas Instruments, MSP432P401R Datasheet, Table 6-45 (Default Mapping).
