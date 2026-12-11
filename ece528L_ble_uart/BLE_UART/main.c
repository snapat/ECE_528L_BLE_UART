/**
 * @file main.c
 *
 * @brief Main source code for the BLE_UART program.
 *
 * This file contains the main entry point for the BLE_UART program,
 * which is used to demonstrate the BLE_UART driver.
 *
 * It interfaces with the Adafruit Bluefruit LE UART Friend Bluetooth Low Energy (BLE) module, which uses the UART communication protocol.
 *  - Product Link: https://www.adafruit.com/product/2479
 *
 * @note For more information regarding the Enhanced Universal Serial Communication Interface (eUSCI),
 * refer to the MSP432Pxx Microcontrollers Technical Reference Manual
 *
 * @author Napat Sungkamee
 *
 */

#include <stdint.h>
#include <math.h>
#include "msp.h"

#include "inc/Clock.h"
#include "inc/CortexM.h"
#include "inc/GPIO.h"
#include "inc/EUSCI_A0_UART.h"
#include "inc/Motor.h"
#include "inc/BLE_UART.h"

// Select which part runs (1 = Procedure, 2 = Task 6.1 Part A, 3 = Task 6.1 Part B, 4 = Task 6.2)
#define LAB4_PART 1

// Initialize constant PWM duty cycle values for the motors
#define PWM_NOMINAL 3000

// 30% duty cycle used in Task 6.2
#define PWM_CONTROLLER 4500

/**
 * @brief Checks the command string from the BLE UART module and controls the RGB LED.
 *
 * @param BLE_UART_Buffer The buffer that contains the received string.
 *
 * @return None
 */
void Process_BLE_UART_Data(char BLE_UART_Buffer[])
{
    if (Check_BLE_UART_Data(BLE_UART_Buffer, "RGB LED GREEN"))
    {
        LED2_Output(RGB_LED_GREEN);
    }

    else if (Check_BLE_UART_Data(BLE_UART_Buffer, "RGB LED OFF"))
    {
        LED2_Output(RGB_LED_OFF);
    }

    else
    {
        printf("BLE UART Command Not Found\n");
    }
}

/**
 * @brief Task 6.1 Part A: transmits 0xAA, 0x55, 0xFF, and 0x00 with a delay between each byte.
 *
 * @param None
 *
 * @return None
 */
void Transmit_Fixed_Bytes()
{
    BLE_UART_OutChar(0xAA);
    Clock_Delay1ms(500);

    BLE_UART_OutChar(0x55);
    Clock_Delay1ms(500);

    BLE_UART_OutChar(0xFF);
    Clock_Delay1ms(500);

    BLE_UART_OutChar(0x00);
    Clock_Delay1ms(500);
}

/**
 * @brief Task 6.1 Part B: transmits one byte selected by the PMOD SWT switches.
 *
 * @param None
 *
 * @return None
 */
void Transmit_Switch_Byte()
{
    uint8_t switch_status = Get_PMOD_SWT_Status();

    switch(switch_status)
    {
        // Only SW1 is on
        case 0x01:
            BLE_UART_OutChar(0xAA);
            break;

        // Only SW2 is on
        case 0x02:
            BLE_UART_OutChar(0x10);
            break;

        // Only SW3 is on
        case 0x04:
            BLE_UART_OutChar(0xF0);
            break;

        // Only SW4 is on
        case 0x08:
            BLE_UART_OutChar(0x0F);
            break;

        // Any other combination
        default:
            BLE_UART_OutChar(0x00);
            break;
    }

    Clock_Delay1ms(100);
}

/**
 * @brief Task 6.2: decodes a Controller button packet and drives the motors.
 *
 * @param BLE_UART_Buffer The buffer that contains the 5-byte packet.
 *
 * @return None
 */
void Decode_Controller_Packet(char BLE_UART_Buffer[])
{
    // Check for a valid Button packet
    if ((BLE_UART_Buffer[0] != '!') || (BLE_UART_Buffer[1] != 'B'))
    {
        return;
    }

    char button = BLE_UART_Buffer[2];
    char state = BLE_UART_Buffer[3];

    // Stop the motors when any button is released
    if (state == '0')
    {
        Motor_Stop();
    }

    // Up
    else if (button == '5')
    {
        Motor_Forward(PWM_CONTROLLER, PWM_CONTROLLER);
    }

    // Down
    else if (button == '6')
    {
        Motor_Backward(PWM_CONTROLLER, PWM_CONTROLLER);
    }

    // Left
    else if (button == '7')
    {
        Motor_Left(PWM_CONTROLLER, PWM_CONTROLLER);
    }

    // Right
    else if (button == '8')
    {
        Motor_Right(PWM_CONTROLLER, PWM_CONTROLLER);
    }
}

int main(void)
{
    // Ensure that interrupts are disabled during initialization
    DisableInterrupts();

    // Initialize the 48 MHz Clock
    Clock_Init48MHz();

    // Initialize the RGB LED on the MSP432 microcontroller
    LED2_Init();

    // Initialize the EUSCI_A0_UART module
    EUSCI_A0_UART_Init_Printf();

    // Initialize the Adafruit Bluefruit LE UART Friend module
    BLE_UART_Init();

    // Initialize the DC motors
    Motor_Init();

    // Initialize the PMOD SWT module with pull-down resistors enabled (Task 6.1 Part B)
    PMOD_SWT_Init();
    P10->REN |= 0x0F;
    P10->OUT &= ~0x0F;

    // Initialize a buffer that will be used to receive command string from the BLE module
    char BLE_UART_Buffer[BLE_UART_BUFFER_SIZE] = {0};

    // Enable the interrupts used by the modules
    EnableInterrupts();

    // Provide a short delay after initialization and reset the BLE module
    Clock_Delay1ms(1000);
    BLE_UART_Reset();

    // Send a message to the BLE module to check if the connection is stable
    BLE_UART_OutString("BLE UART Active\r\n");
    Clock_Delay1ms(1000);

    while(1)
    {
        // Procedure
        if (LAB4_PART == 1)
        {
            int string_size = BLE_UART_InString(BLE_UART_Buffer, BLE_UART_BUFFER_SIZE);

            printf("BLE UART Data: ");

            for (int i = 0; i < string_size; i++)
            {
                printf("%c", BLE_UART_Buffer[i]);
            }

            printf("\n");

            Process_BLE_UART_Data(BLE_UART_Buffer);
        }

        // Task 6.1 Part A
        else if (LAB4_PART == 2)
        {
            Transmit_Fixed_Bytes();
        }

        // Task 6.1 Part B
        else if (LAB4_PART == 3)
        {
            Transmit_Switch_Byte();
        }

        // Task 6.2
        else
        {
            BLE_UART_InPacket(BLE_UART_Buffer);
            printf("Button: %c, State: %c\n", BLE_UART_Buffer[2], BLE_UART_Buffer[3]);
            Decode_Controller_Packet(BLE_UART_Buffer);
        }
    }
}
