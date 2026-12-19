# ECE 528/L - Robotics and Embedded Systems with Lab
**CSU Northridge**

**Department of Electrical and Computer Engineering**

## Bluetooth Low Energy (BLE) Lab
The Bluetooth Low Energy (BLE) lab interfaces with the following:

* User LEDs of the TI MSP432 LaunchPad
* Pololu Gearmotor with Encoder - [Product Link](https://www.pololu.com/product/3675)
* Adafruit Bluefruit LE UART Friend - Bluetooth Low Energy (BLE) Module - [Product Link](https://www.adafruit.com/product/2479)

DEMO LINK: https://youtube.com/shorts/3HBVm3BTEiQ?is=VMHo-rnzyWMG9mZs

## Pre-Lab Assignment

1. Bluetooth Low Energy (BLE) is the low-power version of Bluetooth introduced in Bluetooth 4.0. It is made for devices that send small amounts of data, like sensors. BLE uses much less power than Classic Bluetooth because the radio sleeps between short transmissions, while Classic Bluetooth keeps a continuous link for things like audio. Both use the 2.4 GHz band and have a similar range, about 10 m to 100 m depending on transmit power.

2. GAP stands for Generic Access Profile. It controls advertising and connections, so it decides how a device is seen and how two devices connect. A Peripheral is a small, low-power device that advertises and waits for a connection (the BLE UART module). A Central is a more powerful device that scans for peripherals and starts the connection (the phone).

3. GATT stands for Generic Attribute Profile. It defines how two connected BLE devices transfer data using Services and Characteristics. The peripheral is the GATT server that holds the data, and the central is the GATT client that sends requests to it. A Profile is a pre-defined collection of Services for one use case, such as the Heart Rate Profile. A Service is a group of related Characteristics, identified by a UUID. A Characteristic is a single data value that can be read, written, or notified, also identified by a UUID.

4. An advertising packet is a small packet that a peripheral broadcasts at a set interval before a connection so that central devices can find it. It can hold up to 31 bytes of data, such as the device name, flags, service UUIDs, transmit power, and manufacturer data.

5. A UUID is a unique number that identifies a Service or a Characteristic. 16-bit UUIDs are used for the standard ones defined by the Bluetooth SIG. 128-bit UUIDs are used for custom services, like the Nordic UART Service on the BLE UART module, so they do not conflict with any other UUID.

6. The UCMSB bit (Bit 13) of the UCAxCTLW0 register. 0 = LSB first, 1 = MSB first.

7. The pins and their primary functions:

<table>
  <tr><th>Pin</th><th>Mnemonic</th><th>Input Pin Primary Function</th><th>Output Pin Primary Function</th></tr>
  <tr><td>P2.2</td><td>PM_UCA1RXD / PM_UCA1SOMI</td><td>eUSCI_A1 UART RXD / SPI SOMI</td><td>eUSCI_A1 SPI SOMI</td></tr>
  <tr><td>P2.3</td><td>PM_UCA1TXD / PM_UCA1SIMO</td><td>eUSCI_A1 SPI SIMO</td><td>eUSCI_A1 UART TXD / SPI SIMO</td></tr>
  <tr><td>P3.2</td><td>PM_UCA2RXD / PM_UCA2SOMI</td><td>eUSCI_A2 UART RXD / SPI SOMI</td><td>eUSCI_A2 SPI SOMI</td></tr>
  <tr><td>P3.3</td><td>PM_UCA2TXD / PM_UCA2SIMO</td><td>eUSCI_A2 SPI SIMO</td><td>eUSCI_A2 UART TXD / SPI SIMO</td></tr>
</table>

8. Setting SEL0 and clearing SEL1 on bits 2 and 3 selects the primary module function for P2.2 and P2.3:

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
