#include <reg51.h>

#define TOTAL_TESTS 4

unsigned char test_data[TOTAL_TESTS] = {'A', '5', 'Z', '?'};

/* UART Initialization */
void UART_Init(void)
{
    TMOD = 0x20;       // Timer 1, Mode 2
    TH1 = 0xFD;        // 9600 baud at 11.0592 MHz
    SCON = 0x50;       // UART Mode 1, 8-bit data, receiver enabled
    TI = 0;
    RI = 0;
    TR1 = 1;           // Start Timer 1
}

/* Transmit one byte */
void UART_Tx(unsigned char value)
{
    SBUF = value;

    while(TI == 0);

    TI = 0;
}

/* Receive one byte */
unsigned char UART_Rx(void)
{
    while(RI == 0);

    RI = 0;

    return SBUF;
}

/* Transmit a string */
void UART_String(char *str)
{
    while(*str)
    {
        UART_Tx(*str);
        str++;
    }
}

/* Main Function */
void main(void)
{
    unsigned char i;
    unsigned char tx_data;
    unsigned char rx_data;
    unsigned char pass_count = 0;

    UART_Init();

    UART_String("\r\n");
    UART_String("========================\r\n");
    UART_String(" UART PROTOCOL TESTER\r\n");
    UART_String("========================\r\n");

    for(i = 0; i < TOTAL_TESTS; i++)
    {
        tx_data = test_data[i];

        UART_String("\r\nTX DATA: ");
        UART_Tx(tx_data);

        /* Receive transmitted data through loopback */
        rx_data = UART_Rx();

        UART_String("\r\nRX DATA: ");
        UART_Tx(rx_data);

        if(tx_data == rx_data)
        {
            UART_String("\r\nRESULT: PASS\r\n");
            pass_count++;
        }
        else
        {
            UART_String("\r\nRESULT: FAIL\r\n");
        }
    }

    UART_String("\r\n------------------------\r\n");

    if(pass_count == TOTAL_TESTS)
    {
        UART_String("FINAL RESULT: PASS\r\n");
    }
    else
    {
        UART_String("FINAL RESULT: FAIL\r\n");
    }

    UART_String("------------------------\r\n");

    while(1);
}