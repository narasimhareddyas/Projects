#include <reg51.h>

/* SPI Pin Configuration */
sbit CS   = P1^0;
sbit SCK  = P1^1;
sbit MOSI = P1^2;
sbit MISO = P1^3;

#define TOTAL_TESTS 4

unsigned char test_data[TOTAL_TESTS] =
{
    0x55,
    0xAA,
    0xF0,
    0x0F
};

/* Small SPI delay */
void SPI_Delay(void)
{
    unsigned char i;

    for(i = 0; i < 20; i++);
}

/* UART Initialization: 9600 baud */
void UART_Init(void)
{
    TMOD = (TMOD & 0x0F) | 0x20;
    TH1 = 0xFD;
    SCON = 0x50;

    TI = 0;
    RI = 0;

    TR1 = 1;
}

/* UART Transmit */
void UART_Tx(unsigned char value)
{
    SBUF = value;

    while(TI == 0);

    TI = 0;
}

/* UART String */
void UART_String(char *text)
{
    while(*text)
    {
        UART_Tx(*text);
        text++;
    }
}

/* Display hexadecimal value */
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

/* SPI Initialization */
void SPI_Init(void)
{
    CS = 1;
    SCK = 0;
    MOSI = 0;
    MISO = 1;
}

/* SPI Transfer - Mode 0, MSB First */
unsigned char SPI_Transfer(unsigned char tx_value)
{
    unsigned char rx_value = 0;
    unsigned char i;

    for(i = 0; i < 8; i++)
    {
        /* Send most significant bit first */
        if(tx_value & 0x80)
            MOSI = 1;
        else
            MOSI = 0;

        SPI_Delay();

        /* Generate rising clock edge */
        SCK = 1;

        /* Read MISO */
        rx_value <<= 1;

        if(MISO == 1)
            rx_value |= 0x01;

        SPI_Delay();

        /* Generate falling clock edge */
        SCK = 0;

        tx_value <<= 1;
    }

    return rx_value;
}

/* Main Program */
void main(void)
{
    unsigned char i;
    unsigned char tx_value;
    unsigned char rx_value;
    unsigned char pass_count = 0;

    UART_Init();
    SPI_Init();

    UART_String("\r\n");
    UART_String("========================\r\n");
    UART_String(" SPI COMMUNICATION TESTER\r\n");
    UART_String("========================\r\n");

    for(i = 0; i < TOTAL_TESTS; i++)
    {
        tx_value = test_data[i];

        /* Select SPI device */
        CS = 0;

        /* Transmit and receive */
        rx_value = SPI_Transfer(tx_value);

        /* Deselect SPI device */
        CS = 1;

        UART_String("\r\nTX DATA: 0x");
        UART_Hex(tx_value);

        UART_String("\r\nRX DATA: 0x");
        UART_Hex(rx_value);

        if(tx_value == rx_value)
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