// Configuration bits
#pragma config FOSC = HS        // High-Speed Oscillator
#pragma config WDTE = OFF       // Disable Watchdog Timer
#pragma config PWRTE = OFF      // Disable Power-up Timer
#pragma config BOREN = ON       // Enable Brown-out Reset
#pragma config LVP = OFF        // Disable Low-Voltage Programming
#pragma config CPD = OFF        // Disable Data EEPROM Code Protection
#pragma config WRT = OFF        // Disable Flash Memory Write Protection
#pragma config CP = OFF         // Disable Flash Memory Code Protection

#include <xc.h>

#define _XTAL_FREQ 20000000     // Define system clock as 20 MHz

// Define LCD pins
#define RS RC0
#define EN RC1
#define D4 RD4
#define D5 RD5
#define D6 RD6
#define D7 RD7

// Function prototypes
void init_ADC();
unsigned int read_ADC(unsigned char channel);  // Change to return 10-bit value
void LCD_Init();
void LCD_Command(unsigned char cmd);
void LCD_Write_Char(char data);
void LCD_Write_String(const char *str);
void LCD_Set_Cursor(unsigned char row, unsigned char column);

void main() {
    // Port configurations
    TRISA = 0xFF;  // PORTA as input for ADC
    TRISD = 0x00;  // PORTD as output for LCD (data lines)
    TRISC = 0x00;  // PORTC as output for LCD (control lines)

    // Initialize ADC and LCD
    init_ADC();
    LCD_Init();

    while (1) {
        // Read ADC value from channel 0 (RA0)
        unsigned int adc_value = read_ADC(0);

        // Display ADC value on LCD
        LCD_Set_Cursor(1, 1);
        LCD_Write_String("ADC Value:");
        LCD_Set_Cursor(2, 1);
        
        // Convert 10-bit ADC value to string for display
        LCD_Write_Char((adc_value / 100) + '0');        // Hundreds place
        LCD_Write_Char(((adc_value / 10) % 10) + '0');   // Tens place
        LCD_Write_Char((adc_value % 10) + '0');         // Units place
    }
}

// Initialize ADC
void init_ADC() {
    ADCON0 = 0x41; // ADC enabled, select channel 0
    ADCON1 = 0x80; // Right-justify result, VDD as reference
}

// Read ADC value (10-bit result from specified channel)
unsigned int read_ADC(unsigned char channel) {
    ADCON0 = (ADCON0 & 0xC5) | (channel << 3);  // Select ADC channel
    __delay_us(2);                              // Acquisition time
    GO_nDONE = 1;                               // Start conversion
    while (GO_nDONE);                           // Wait for conversion to finish
    return (ADRESH << 8) | ADRESL;               // Combine 8-bit high byte and 8-bit low byte for 10-bit result
}

// Initialize LCD
void LCD_Init() {
    LCD_Command(0x02); // Initialize in 4-bit mode
    LCD_Command(0x28); // 2-line, 4-bit mode, 5x7 font
    LCD_Command(0x0C); // Display ON, cursor OFF
    LCD_Command(0x06); // Increment cursor
    LCD_Command(0x01); // Clear display
    __delay_ms(2);     // Wait for LCD to initialize
}

// Send a command to the LCD
void LCD_Command(unsigned char cmd) {
    RS = 0;                 // Command mode
    D4 = (cmd >> 4) & 0x01; // Send higher nibble
    D5 = (cmd >> 5) & 0x01;
    D6 = (cmd >> 6) & 0x01;
    D7 = (cmd >> 7) & 0x01;
    EN = 1;                 // Latch data
    __delay_ms(2);
    EN = 0;

    D4 = cmd & 0x01;        // Send lower nibble
    D5 = (cmd >> 1) & 0x01;
    D6 = (cmd >> 2) & 0x01;
    D7 = (cmd >> 3) & 0x01;
    EN = 1;                 // Latch data
    __delay_ms(2);
    EN = 0;
}

// Write a character to the LCD
void LCD_Write_Char(char data) {
    RS = 1;                 // Data mode
    D4 = (data >> 4) & 0x01; // Send higher nibble
    D5 = (data >> 5) & 0x01;
    D6 = (data >> 6) & 0x01;
    D7 = (data >> 7) & 0x01;
    EN = 1;                 // Latch data
    __delay_ms(2);
    EN = 0;

    D4 = data & 0x01;       // Send lower nibble
    D5 = (data >> 1) & 0x01;
    D6 = (data >> 2) & 0x01;
    D7 = (data >> 3) & 0x01;
    EN = 1;                 // Latch data
    __delay_ms(2);
    EN = 0;
}

// Write a string to the LCD
void LCD_Write_String(const char *str) {
    while (*str) {
        LCD_Write_Char(*str++);
    }
}

// Set cursor position on the LCD
void LCD_Set_Cursor(unsigned char row, unsigned char column) {
    unsigned char address;
    if (row == 1)
        address = 0x80 + column - 1; // First row
    else
        address = 0xC0 + column - 1; // Second row
    LCD_Command(address);
}
