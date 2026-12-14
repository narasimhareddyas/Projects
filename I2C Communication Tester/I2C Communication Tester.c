#include <reg51.h>

/* I2C pin configuration */
sbit SDA = P2^0;
sbit SCL = P2^1;

/* Test data */
#define TOTAL_TESTS 4

unsigned char test_data[TOTAL_TESTS] =
{
    0x55, 0xAA, 0xF0, 0x0F
};

/* I2C delay */
void I2C_Delay(void)
{
    unsigned char i;

    for(i = 0; i < 20; i++);
}

/* UART initialization: 9600 baud */
void UART_Init(void)
{
    TMOD = (TMOD & 0x0F) | 0x20;
    TH1 = 0xFD;
    SCON = 0x50;
    TI = 0;
    TR1 = 1;
}

/* UART transmit */
void UART_Tx(unsigned char value)
{
    SBUF = value;

    while(TI == 0);

    TI = 0;
}

/* UART string */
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

/* I2C START */
void I2C_Start(void)
{
    SDA = 1;
    SCL = 1;
    I2C_Delay();

    SDA = 0;
    I2C_Delay();

    SCL = 0;
}

/* I2C STOP */
void I2C_Stop(void)
{
    SDA = 0;
    SCL = 1;
    I2C_Delay();

    SDA = 1;
    I2C_Delay();
}

/* Write one byte and check ACK */
bit I2C_Write(unsigned char value)
{
    unsigned char i;
    bit ack;

    for(i = 0; i < 8; i++)
    {
        SDA = (value & 0x80) ? 1 : 0;

        SCL = 1;
        I2C_Delay();

        SCL = 0;
        value <<= 1;
    }

    SDA = 1;

    SCL = 1;
    I2C_Delay();

    ack = (SDA == 0);

    SCL = 0;

    return ack;
}

/* Read one byte */
unsigned char I2C_Read(void)
{
    unsigned char i;
    unsigned char value = 0;

    SDA = 1;

    for(i = 0; i < 8; i++)
    {
        value <<= 1;

        SCL = 1;
        I2C_Delay();

        if(SDA)
            value |= 1;

        SCL = 0;
        I2C_Delay();
    }

    return value;
}

/* Send ACK */
void I2C_ACK(void)
{
    SDA = 0;

    SCL = 1;
    I2C_Delay();

    SCL = 0;
    SDA = 1;
}

/* Send NACK */
void I2C_NACK(void)
{
    SDA = 1;

    SCL = 1;
    I2C_Delay();

    SCL = 0;
}

/* EEPROM write */
bit EEPROM_Write(unsigned char address,
                 unsigned char value)
{
    bit ack;

    I2C_Start();

    ack = I2C_Write(0xA0);

    if(!ack)
    {
        I2C_Stop();
        return 0;
    }

    ack = I2C_Write(address);

    if(!ack)
    {
        I2C_Stop();
        return 0;
    }

    ack = I2C_Write(value);

    I2C_Stop();

    if(!ack)
        return 0;

    return 1;
}

/* EEPROM read */
bit EEPROM_Read(unsigned char address,
                unsigned char *value)
{
    I2C_Start();

    if(!I2C_Write(0xA0))
    {
        I2C_Stop();
        return 0;
    }

    if(!I2C_Write(address))
    {
        I2C_Stop();
        return 0;
    }

    I2C_Start();

    if(!I2C_Write(0xA1))
    {
        I2C_Stop();
        return 0;
    }

    *value = I2C_Read();

    I2C_NACK();

    I2C_Stop();

    return 1;
}

/* EEPROM write-cycle delay */
void EEPROM_Delay(void)
{
    unsigned int i;

    for(i = 0; i < 3000; i++);
}

/* Main program */
void main(void)
{
    unsigned char i;
    unsigned char rx_data;
    unsigned char pass_count = 0;

    UART_Init();

    SDA = 1;
    SCL = 1;

    UART_String("\r\nI2C COMMUNICATION TESTER\r\n");
    UART_String("------------------------\r\n");

    for(i = 0; i < TOTAL_TESTS; i++)
    {
        UART_String("\r\nTX DATA: 0x");
        UART_Hex(test_data[i]);

        if(EEPROM_Write(i, test_data[i]))
        {
            EEPROM_Delay();

            if(EEPROM_Read(i, &rx_data))
            {
                UART_String("\r\nRX DATA: 0x");
                UART_Hex(rx_data);

                if(rx_data == test_data[i])
                {
                    UART_String("\r\nRESULT: PASS\r\n");
                    pass_count++;
                }
                else
                {
                    UART_String("\r\nRESULT: FAIL\r\n");
                }
            }
            else
            {
                UART_String("\r\nREAD ERROR\r\n");
            }
        }
        else
        {
            UART_String("\r\nWRITE ERROR\r\n");
        }
    }

    UART_String("\r\n------------------------\r\n");

    if(pass_count == TOTAL_TESTS)
        UART_String("FINAL RESULT: PASS\r\n");
    else
        UART_String("FINAL RESULT: FAIL\r\n");

    while(1);
}