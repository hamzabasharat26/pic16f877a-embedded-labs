// Configuration Bits
#pragma config FOSC = HS      // High-Speed Oscillator
#pragma config WDTE = OFF     // Watchdog Timer Disable
#pragma config PWRTE = OFF    // Power-up Timer Disable
#pragma config BOREN = ON     // Brown-out Reset Enable
#pragma config LVP = OFF      // Low Voltage Programming Disable
#pragma config CPD = OFF      // Data EEPROM Code Protection
#pragma config WRT = OFF      // Flash Program Write Protection
#pragma config CP = OFF       // Code Protection

#include <xc.h>

#define _XTAL_FREQ 20000000  // Define clock frequency (20 MHz)

void Timer1_Init() {
    T1CON = 0x31; // Timer1 ON, Prescaler = 1:8, Internal clock
    TMR1H = 0x0B; // Load high byte (for 1-second delay)
    TMR1L = 0xDC; // Load low byte (for 1-second delay)
    TMR1IF = 0;   // Clear Timer1 overflow flag
}

void Timer1_Delay_1s() {
    TMR1H = 0x0B; // Reload high byte
    TMR1L = 0xDC; // Reload low byte
    TMR1IF = 0;   // Clear Timer1 overflow flag
    while (!TMR1IF); // Wait for Timer1 overflow (1 second)
}

void main() {
    TRISB = 0x00; // Configure PORTB as output
    PORTB = 0x00; // Initially turn off all LEDs
    
    Timer1_Init(); // Initialize Timer1
    
    while (1) {
        PORTB ^= 0x01;
        PORTB ^= 0x02;//// Toggle LED connected to RB0
        Timer1_Delay_1s(); // 1-second delay
    }
}