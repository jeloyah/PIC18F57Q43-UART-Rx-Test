
#include <xc.h>
#include "uart1.h"
#include "lcd.h"

/* UART1 configuration */
void UART1_Initialize(void) {
    
    /* Baud rate = 9600 bps with Fosc=64MHz */
    U1BRG = 0x019F;
    
    /* Serial port enable */
    U1CON1 = 0x80;
    
    /* Baud rate normal, auto-baud disable, transmit disable, receiver enable, 8-bit uart no parity */
    U1CON0 = 0x10;
    
    /* UART1 interrupt enable; UART1-receive interrupt enable */
    PIE4 = 0x09;
        
    return;
}

/* UART1 RX ISR */
void __interrupt(__irq(IRQ_U1RX)) U1RX_ISR(void) 
{                
        /* Clear U1IF&U1RXIF in PIR4 register  */
        PIR4 &= 0xF6; 
        
        /* Clear LCD screen*/
        LCD_CLEAR_DISPLAY();
        
        /* Row 1, column 1 */
        LCD_LOCATE(2,1);      
        
        LCD_printchar(U1RXB);
                   
}

/* Send a string through UART1 */
void UART1_send_string(char *string)
{
    while(*string)
    {
        while(!PIR4bits.U1TXIF);          // wait until the transmitter is ready
        U1TXB = *string;                     // send one character
        string++;
    }
}

/* Send a charthrough UART1 */
void UART1_send_char(char data)
{
    while(!PIR4bits.U1TXIF);          // wait until the transmitter is ready
    U1TXB = data;                     // send one character        
}
