/*
 * i2c-lcd.c
 *
 *  Created on: Dec 11, 2025
 *      Author: ACER
 */

/**
Edit by modify: Ngoc Hang
**/

#include "i2c-lcd.h"
extern I2C_HandleTypeDef hi2c1;  // change your handler here accordingly

#define SLAVE_ADDRESS_LCD (0x21 << 1) // change this according to ur setup

void lcd_send_cmd (char cmd)
{
  char data_u, data_l;
	uint8_t data_t[4];
	data_u = (cmd&0xf0);
	data_l = ((cmd<<4)&0xf0);
	data_t[0] = data_u|0x0C;  //en=1, rs=0
	data_t[1] = data_u|0x08;  //en=0, rs=0
	data_t[2] = data_l|0x0C;  //en=1, rs=0
	data_t[3] = data_l|0x08;  //en=0, rs=0
	HAL_I2C_Master_Transmit (&hi2c1, SLAVE_ADDRESS_LCD,(uint8_t *) data_t, 4, 100);
}

void lcd_send_data (char data)
{
	char data_u, data_l;
	uint8_t data_t[4];
	data_u = (data&0xf0);
	data_l = ((data<<4)&0xf0);
	data_t[0] = data_u|0x0D;  //en=1, rs=0
	data_t[1] = data_u|0x09;  //en=0, rs=0
	data_t[2] = data_l|0x0D;  //en=1, rs=0
	data_t[3] = data_l|0x09;  //en=0, rs=0
	HAL_I2C_Master_Transmit (&hi2c1, SLAVE_ADDRESS_LCD,(uint8_t *) data_t, 4, 100);
}

void lcd_init (void) {
	// Khởi tạo cho màn hình 16x2
	  lcd_send_cmd (0x33);
	  lcd_send_cmd (0x32);
	  HAL_Delay(50);
	  lcd_send_cmd (0x28); // Function set: DL=0 (4-bit), N=1 (2 lines), F=0 (5x8 dots)
	  HAL_Delay(50);
	  lcd_send_cmd (0x01); // Clear display
	  HAL_Delay(50);
	  lcd_send_cmd (0x06); // Entry mode set
	  HAL_Delay(50);
	  lcd_send_cmd (0x0c); // Display ON, Cursor OFF
	  HAL_Delay(50);
	  lcd_send_cmd (0x02); // Return home
	  HAL_Delay(50);
}

void lcd_send_string (char *str)
{
	while (*str) lcd_send_data (*str++);
}

void lcd_clear_display (void)
{
	lcd_send_cmd (0x01); //clear display
}

void lcd_goto_XY (int row, int col)
{
	uint8_t pos_Addr;
	if(row == 1)
	{
		pos_Addr = 0x80 + row - 1 + col;
	}
	else
	{
		pos_Addr = 0x80 | (0x40 + col);
	}
	lcd_send_cmd(pos_Addr);
}
