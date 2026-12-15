#include <reg51.h>

volatile unsigned char int0_count = 0;
volatile unsigned char int1_count = 0;

unsigned char c0, c1;

/* UART Initialization */
void UART_Init(void)
{
    TMOD = 0x20;       // Timer1 Mode 2
    TH1 = 0xFD;        // 9600 baud
    SCON = 0x50;       // 8-bit UART
    TR1 = 1;
}

/* UART Transmit */
void UART_Tx(unsigned char value)
{
    SBUF = value;

    while(TI == 0);

    TI = 0;
}

/* Print String */
void UART_String(char *str)
{
    while(*str)
    {
        UART_Tx(*str);
        str++;
    }
}

/* Print Hexadecimal Value */
void UART_Hex(unsigned char value)
{
    unsigned char temp;

    temp = value >> 4;

    if(temp < 10)
        UART_Tx(temp + '0');
    else
        UART_Tx(temp - 10 + 'A');

    temp = value & 0x0F;

    if(temp < 10)
        UART_Tx(temp + '0');
    else
        UART_Tx(temp - 10 + 'A');
}

/* External Interrupt 0 ISR */
void External0_ISR(void) interrupt 0
{
    int0_count++;
}

/* External Interrupt 1 ISR */
void External1_ISR(void) interrupt 2
{
    int1_count++;
}

/* Delay */
void Delay(void)
{
    unsigned int i, j;

    for(i = 0; i < 500; i++)
    {
        for(j = 0; j < 1000; j++);
    }
}

/* Main Function */
void main(void)
{
    UART_Init();

    /* Configure falling-edge triggered interrupts */
    IT0 = 1;
    IT1 = 1;

    /* Enable external interrupts */
    EX0 = 1;
    EX1 = 1;

    /* Enable global interrupt */
    EA = 1;

    UART_String("\r\nINTERRUPT VALIDATION SYSTEM\r\n");
    UART_String("----------------------------\r\n");

    while(1)
    {
        Delay();

        /* Safely copy interrupt counters */
        EA = 0;

        c0 = int0_count;
        c1 = int1_count;

        EA = 1;

        UART_String("\r\nINT0 COUNT: ");
        UART_Hex(c0);

        UART_String("\r\nINT1 COUNT: ");
        UART_Hex(c1);

        UART_String("\r\n");
    }
}