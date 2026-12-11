/**
 * @file BLE_UART.c
 *
 * @brief Source code for the BLE_UART driver.
 *
 * This file contains the function definitions for the BLE_UART driver.
 *
 * It interfaces with the Adafruit Bluefruit LE UART Friend Bluetooth Low Energy (BLE) module, which uses the UART communication protocol.
 *  - Product Link: https://www.adafruit.com/product/2479
 *
 * The following connections must be made:
 *  - BLE UART MOD  (Pin 1)     <-->  MSP432 LaunchPad Pin P1.6
 *  - BLE UART CTS  (Pin 2)     <-->  MSP432 LaunchPad GND
 *  - BLE UART TXO  (Pin 3)     <-->  MSP432 LaunchPad Pin P9.6 (PM_UCA3RXD)
 *  - BLE UART RXI  (Pin 4)     <-->  MSP432 LaunchPad Pin P9.7 (PM_UCA3TXD)
 *  - BLE UART VIN  (Pin 5)     <-->  MSP432 LaunchPad VCC (3.3V)
 *  - BLE UART RTS  (Pin 6)     <-->  Not Connected
 *  - BLE UART GND  (Pin 7)     <-->  MSP432 LaunchPad GND
 *  - BLE UART DFU  (Pin 8)     <-->  Not Connected
 *
 * @note For more information regarding the Enhanced Universal Serial Communication Interface (eUSCI),
 * refer to the MSP432Pxx Microcontrollers Technical Reference Manual
 *
 * @author Napat Sungkamee
 *
 */

#include "../inc/BLE_UART.h"

void BLE_UART_Init()
{
    // P9.6 (PM_UCA3RXD) and P9.7 (PM_UCA3TXD) use the primary module function
    P9->SEL0 |= 0xC0;
    P9->SEL1 &= ~0xC0;

    // P1.6 is an output GPIO pin (MOD)
    P1->SEL0 &= ~0x40;
    P1->SEL1 &= ~0x40;
    P1->DIR |= 0x40;

    // Hold EUSCI_A3 in reset
    EUSCI_A3->CTLW0 |= 0x01;

    EUSCI_A3->MCTLW &= ~0xFF;

    // No parity, LSB first, 8-bit data, one stop bit
    EUSCI_A3->CTLW0 &= ~0x8000;
    EUSCI_A3->CTLW0 &= ~0x4000;
    EUSCI_A3->CTLW0 &= ~0x2000;
    EUSCI_A3->CTLW0 &= ~0x1000;
    EUSCI_A3->CTLW0 &= ~0x0800;

    // UART mode, asynchronous, SMCLK
    EUSCI_A3->CTLW0 &= ~0x0600;
    EUSCI_A3->CTLW0 &= ~0x0100;
    EUSCI_A3->CTLW0 |= 0x00C0;

    // Baud rate: 12,000,000 / 9600 = 1250
    EUSCI_A3->BRW = 1250;

    // Disable UCTXCPTIE and UCSTTIE, enable UCTXIE and UCRXIE
    EUSCI_A3->IE &= ~0x0C;
    EUSCI_A3->IE |= 0x03;

    // Release EUSCI_A3 from reset
    EUSCI_A3->CTLW0 &= ~0x01;
}

uint8_t BLE_UART_InChar()
{
    // Wait until a character is received (UCRXIFG)
    while((EUSCI_A3->IFG & 0x01) == 0);

    return EUSCI_A3->RXBUF;
}

void BLE_UART_OutChar(uint8_t data)
{
    // Wait until the transmit buffer is empty (UCTXIFG)
    while((EUSCI_A3->IFG & 0x02) == 0);

    EUSCI_A3->TXBUF = data;
}

int BLE_UART_InString(char *buffer_pointer, uint16_t buffer_size)
{
    int length = 0;
    int string_size = 0;

    char character = BLE_UART_InChar();

    // Read characters until a line feed is received
    while(character != LF)
    {
        // Remove the last character if a back space is received
        if (character == BS)
        {
            if (length)
            {
                buffer_pointer--;
                length--;
                BLE_UART_OutChar(BS);
            }
        }

        // Otherwise, store the character in the buffer
        else if (length < buffer_size)
        {
            *buffer_pointer = character;
            buffer_pointer++;
            length++;
            string_size++;
        }
        character = BLE_UART_InChar();
    }

    *buffer_pointer = 0;

    return string_size;
}

void BLE_UART_OutString(char *pt)
{
    while(*pt)
    {
        BLE_UART_OutChar(*pt);
        pt++;
    }
}

uint8_t Check_BLE_UART_Data(char BLE_UART_Data_Buffer[], char *data_string)
{
    if (strstr(BLE_UART_Data_Buffer, data_string) != NULL)
    {
        return 0x01;
    }
    else
    {
        return 0x00;
    }
}

void BLE_UART_Reset()
{
    // Switch to CMD mode (MOD = 1)
    P1->OUT |= 0x40;
    Clock_Delay1ms(1000);

    // Send the system reset command
    BLE_UART_OutString("ATZ\r\n");
    Clock_Delay1ms(3000);

    // Switch back to DATA mode (MOD = 0)
    P1->OUT &= ~0x40;
}

void BLE_UART_InPacket(char *buffer_pointer)
{
    // Discard characters until the '!' header is received
    char character = BLE_UART_InChar();

    while(character != '!')
    {
        character = BLE_UART_InChar();
    }

    buffer_pointer[0] = character;

    // Store the next four bytes (type, button, state, checksum)
    for (int i = 1; i < 5; i++)
    {
        buffer_pointer[i] = BLE_UART_InChar();
    }
}
