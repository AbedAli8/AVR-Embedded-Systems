/*
 * LCD.c
 *
 *  Created on: Sep 5, 2026
 *      Author: abed
 */
#include "LCD/LCD.h"
#include "LCD/LCD_config.h"
#include "LCD/LCD_private.h"

/* Initialization function */
void LCD_init(void)
{
	/* Set pins direction */
	DIO_void_set_pin_direction(LCD_PORT, RS_PIN, OUTPUT);
	DIO_void_set_pin_direction(LCD_PORT, E_PIN, OUTPUT);
	DIO_void_set_pin_direction(LCD_PORT, D4_PIN, OUTPUT);
	DIO_void_set_pin_direction(LCD_PORT, D5_PIN, OUTPUT);
	DIO_void_set_pin_direction(LCD_PORT, D6_PIN, OUTPUT);
	DIO_void_set_pin_direction(LCD_PORT, D7_PIN, OUTPUT);
	_delay_ms(50);

	/* Function set */
	/* step 1 */
	DIO_void_set_pin_value(LCD_PORT, RS_PIN, LOW);
	_delay_us(1);
	DIO_void_toggle_pin_value(LCD_PORT, E_PIN);
	_delay_us(1);
	DIO_void_set_pin_value(LCD_PORT, D7_PIN, GET_BIT(FS(DL, N, F), 7));
	DIO_void_set_pin_value(LCD_PORT, D6_PIN, GET_BIT(FS(DL, N, F), 6));
	DIO_void_set_pin_value(LCD_PORT, D5_PIN, GET_BIT(FS(DL, N, F), 5));
	DIO_void_set_pin_value(LCD_PORT, D4_PIN, GET_BIT(FS(DL, N, F), 4));
	_delay_us(1);
	DIO_void_toggle_pin_value(LCD_PORT, E_PIN);

	/* step 2 */
	_delay_us(10);
	DIO_void_toggle_pin_value(LCD_PORT, E_PIN);
	_delay_us(1);
	DIO_void_set_pin_value(LCD_PORT, D7_PIN, GET_BIT(FS(DL, N, F), 7));
	DIO_void_set_pin_value(LCD_PORT, D6_PIN, GET_BIT(FS(DL, N, F), 6));
	DIO_void_set_pin_value(LCD_PORT, D5_PIN, GET_BIT(FS(DL, N, F), 5));
	DIO_void_set_pin_value(LCD_PORT, D4_PIN, GET_BIT(FS(DL, N, F), 4));
	_delay_us(1);
	DIO_void_toggle_pin_value(LCD_PORT, E_PIN);

	/* step 3 */
	_delay_us(10);
	DIO_void_toggle_pin_value(LCD_PORT, E_PIN);
	_delay_us(1);
	DIO_void_set_pin_value(LCD_PORT, D7_PIN, GET_BIT(FS(DL, N, F), 3));
	DIO_void_set_pin_value(LCD_PORT, D6_PIN, GET_BIT(FS(DL, N, F), 2));
	DIO_void_set_pin_value(LCD_PORT, D5_PIN, GET_BIT(FS(DL, N, F), 1));
	DIO_void_set_pin_value(LCD_PORT, D4_PIN, GET_BIT(FS(DL, N, F), 0));
	_delay_us(1);
	DIO_void_toggle_pin_value(LCD_PORT, E_PIN);
	_delay_us(50);

	/* Display on */
	send_cmd(DISP_ON_OFF(D, C, B));
	_delay_us(50);

	/* Display Clear */
	send_cmd(0x01);
	_delay_ms(2);

	/* Entry mode */
	send_cmd(ENTRY_MODE(I_D, SH));
	_delay_us(50);
}

/* Control */
void LCD_disp_on(void)
{
	send_cmd(DISP_ON_OFF(1, C, B));
	_delay_us(100);
}

void LCD_disp_off(void)
{
	send_cmd(DISP_ON_OFF(0, C, B));
	_delay_us(100);
}

void LCD_clear(void)
{
	send_cmd(0x01);
	_delay_ms(2);
}

void LCD_return_home(void)
{
	send_cmd(0x02);
	_delay_ms(2);
}

void LCD_set_cursor(uint8_t row, uint8_t col)
{
	uint8_t address = 0x80 + (row*0x40) + col;
	send_cmd(address);
	_delay_us(100);
}

/* Data */
void LCD_write_char(const uint8_t chr)
{
	send_data(chr);
	_delay_us(100);
}

void LCD_write_str(const uint8_t* str)
{
	while(*str != '\0')
	{
		send_data(*str++);
		_delay_us(100);
	}
}

void LCD_write_number(const uint32_t number)
{
    uint32_t temp = number;
    uint32_t divisor = 1;

    if (number == 0)
    {
        LCD_write_char('0');
        return;
    }

    while (temp >= 10)
    {
        temp = temp / 10;
        divisor = divisor * 10;
    }

    temp = number;

    while (divisor > 0)
    {
        LCD_write_char((temp / divisor) + '0');

        temp = temp % divisor;
        divisor = divisor / 10;
    }
}

void LCD_write_float(const float64_t nubmer)
{

}

/* Custom characters */
void LCD_create_custom_char(uint8_t id, uint8_t* chr)
{
    uint8_t i;

    send_cmd(0x40 | (id * 8));

    for(i = 0; i < 8; i++)
    {
        send_data(chr[i]);
        _delay_us(100);
    }
    LCD_set_cursor(0, 0);
}

void send_cmd(const uint8_t instruction)
{
	/* step 1 */
	DIO_void_set_pin_value(LCD_PORT, RS_PIN, LOW);
	_delay_us(1);
	DIO_void_toggle_pin_value(LCD_PORT, E_PIN);
	_delay_us(1);
	DIO_void_set_pin_value(LCD_PORT, D7_PIN, (instruction >> 7) & 1);
	DIO_void_set_pin_value(LCD_PORT, D6_PIN, (instruction >> 6) & 1);
	DIO_void_set_pin_value(LCD_PORT, D5_PIN, (instruction >> 5) & 1);
	DIO_void_set_pin_value(LCD_PORT, D4_PIN, (instruction >> 4) & 1);
	_delay_us(1);
	DIO_void_toggle_pin_value(LCD_PORT, E_PIN);

	/* step 2 */
	_delay_us(10);
	DIO_void_toggle_pin_value(LCD_PORT, E_PIN);
	_delay_us(1);
	DIO_void_set_pin_value(LCD_PORT, D7_PIN, (instruction >> 3) & 1);
	DIO_void_set_pin_value(LCD_PORT, D6_PIN, (instruction >> 2) & 1);
	DIO_void_set_pin_value(LCD_PORT, D5_PIN, (instruction >> 1) & 1);
	DIO_void_set_pin_value(LCD_PORT, D4_PIN, (instruction >> 0) & 1);
	_delay_us(1);
	DIO_void_toggle_pin_value(LCD_PORT, E_PIN);
}

void send_data(const uint8_t data)
{
	/* step 1 */
	DIO_void_set_pin_value(LCD_PORT, RS_PIN, HIGH);
	_delay_us(1);
	DIO_void_toggle_pin_value(LCD_PORT, E_PIN);
	_delay_us(1);
	DIO_void_set_pin_value(LCD_PORT, D7_PIN, (data >> 7) & 1);
	DIO_void_set_pin_value(LCD_PORT, D6_PIN, (data >> 6) & 1);
	DIO_void_set_pin_value(LCD_PORT, D5_PIN, (data >> 5) & 1);
	DIO_void_set_pin_value(LCD_PORT, D4_PIN, (data >> 4) & 1);
	_delay_us(1);
	DIO_void_toggle_pin_value(LCD_PORT, E_PIN);

	/* step 2 */
	_delay_us(10);
	DIO_void_toggle_pin_value(LCD_PORT, E_PIN);
	_delay_us(1);
	DIO_void_set_pin_value(LCD_PORT, D7_PIN, (data >> 3) & 1);
	DIO_void_set_pin_value(LCD_PORT, D6_PIN, (data >> 2) & 1);
	DIO_void_set_pin_value(LCD_PORT, D5_PIN, (data >> 1) & 1);
	DIO_void_set_pin_value(LCD_PORT, D4_PIN, (data >> 0) & 1);
	_delay_us(1);
	DIO_void_toggle_pin_value(LCD_PORT, E_PIN);
}

