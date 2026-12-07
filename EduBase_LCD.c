/**
 * @file EduBase_LCD.c
 * @brief Source code for the EduBase 16x2 HD44780 LCD driver.
 *
 * LCD data D4-D7 are connected to PA2-PA5, Enable is PC6, and RS is PE0.
 */

#include "EduBase_LCD.h"

static uint8_t display_control = 0x00;
static uint8_t display_mode = 0x00;

void EduBase_LCD_Ports_Init(void)
{
	// Enable GPIOA, GPIOC, and GPIOE clocks.
	SYSCTL->RCGCGPIO |= 0x15;

	// PA2-PA5: LCD data lines.
	GPIOA->DIR |= 0x3C;
	GPIOA->AFSEL &= ~0x3C;
	GPIOA->AMSEL &= ~0x3C;
	GPIOA->PCTL &= ~0x00FFFF00;
	GPIOA->DEN |= 0x3C;
	GPIOA->DATA &= ~0x3C;

	// PC6: LCD Enable.
	GPIOC->DIR |= 0x40;
	GPIOC->AFSEL &= ~0x40;
	GPIOC->AMSEL &= ~0x40;
	GPIOC->PCTL &= ~0x0F000000;
	GPIOC->DEN |= 0x40;
	GPIOC->DATA &= ~0x40;

	// PE0: LCD Register Select. LCD R/W is hardwired to ground.
	GPIOE->DIR |= 0x01;
	GPIOE->AFSEL &= ~0x01;
	GPIOE->AMSEL &= ~0x01;
	GPIOE->PCTL &= ~0x0000000F;
	GPIOE->DEN |= 0x01;
	GPIOE->DATA &= ~0x01;
}

void EduBase_LCD_Pulse_Enable(void)
{
	GPIOC->DATA &= ~0x40;
	SysTick_Delay1us(1);
	GPIOC->DATA |= 0x40;
	SysTick_Delay1us(1);
	GPIOC->DATA &= ~0x40;
}

void EduBase_LCD_Write_4_Bits(uint8_t data, uint8_t control_flag)
{
	// Put the upper data nibble onto PA2-PA5 (LCD DB4-DB7).
	GPIOA->DATA = (GPIOA->DATA & ~0x3C) | ((data & 0xF0) >> 2);

	// RS=0 for a command, RS=1 for display data.
	if (control_flag & SEND_DATA_FLAG)
	{
		GPIOE->DATA |= 0x01;
	}
	else
	{
		GPIOE->DATA &= ~0x01;
	}

	EduBase_LCD_Pulse_Enable();

	// Allow the LCD to latch the nibble before the next transfer.
	GPIOA->DATA &= ~0x3C;
	SysTick_Delay1us(1000);
}

void EduBase_LCD_Send_Command(uint8_t command)
{
	EduBase_LCD_Write_4_Bits(command & 0xF0, SEND_COMMAND_FLAG);
	EduBase_LCD_Write_4_Bits((uint8_t)(command << 4), SEND_COMMAND_FLAG);

	// Clear Display and Return Home need longer execution times.
	if (command < 0x03)
	{
		SysTick_Delay1us(1520);
	}
	else
	{
		SysTick_Delay1us(37);
	}
}

void EduBase_LCD_Send_Data(uint8_t data)
{
	EduBase_LCD_Write_4_Bits(data & 0xF0, SEND_DATA_FLAG);
	EduBase_LCD_Write_4_Bits((uint8_t)(data << 4), SEND_DATA_FLAG);
}

void EduBase_LCD_Init(void)
{
	EduBase_LCD_Ports_Init();
	SysTick_Delay1ms(50);

	// Reset the HD44780, then switch it to 4-bit mode.
	EduBase_LCD_Write_4_Bits(
		FUNCTION_SET | CONFIG_EIGHT_BIT_MODE,
		SEND_COMMAND_FLAG
	);
	SysTick_Delay1us(4500);

	EduBase_LCD_Write_4_Bits(
		FUNCTION_SET | CONFIG_EIGHT_BIT_MODE,
		SEND_COMMAND_FLAG
	);
	SysTick_Delay1us(4500);

	EduBase_LCD_Write_4_Bits(
		FUNCTION_SET | CONFIG_EIGHT_BIT_MODE,
		SEND_COMMAND_FLAG
	);
	SysTick_Delay1us(150);

	EduBase_LCD_Write_4_Bits(
		FUNCTION_SET | CONFIG_FOUR_BIT_MODE,
		SEND_COMMAND_FLAG
	);

	EduBase_LCD_Send_Command(
		FUNCTION_SET | CONFIG_5x8_DOTS | CONFIG_TWO_LINES
	);

	display_control = 0x00;
	display_mode = 0x00;

	EduBase_LCD_Enable_Display();
	EduBase_LCD_Return_Home();
	EduBase_LCD_Clear_Display();
	EduBase_LCD_Disable_Cursor_Blink();
	EduBase_LCD_Disable_Cursor();
	EduBase_LCD_Left_to_Right();
}

void EduBase_LCD_Clear_Display(void)
{
	EduBase_LCD_Send_Command(CLEAR_DISPLAY);
}

void EduBase_LCD_Return_Home(void)
{
	EduBase_LCD_Send_Command(RETURN_HOME);
}

void EduBase_LCD_Set_Cursor(uint8_t col, uint8_t row)
{
	if (col >= 16 || row > 1)
	{
		return;
	}

	EduBase_LCD_Send_Command(
		SET_DDRAM_ADDR | (row ? (uint8_t)(0x40 + col) : col)
	);
}

void EduBase_LCD_Disable_Display(void)
{
	display_control &= (uint8_t)~DISPLAY_ON;
	EduBase_LCD_Send_Command(DISPLAY_CONTROL | display_control);
}

void EduBase_LCD_Enable_Display(void)
{
	display_control |= DISPLAY_ON;
	EduBase_LCD_Send_Command(DISPLAY_CONTROL | display_control);
}

void EduBase_LCD_Disable_Cursor(void)
{
	display_control &= (uint8_t)~CURSOR_ON;
	EduBase_LCD_Send_Command(DISPLAY_CONTROL | display_control);
}

void EduBase_LCD_Enable_Cursor(void)
{
	display_control |= CURSOR_ON;
	EduBase_LCD_Send_Command(DISPLAY_CONTROL | display_control);
}

void EduBase_LCD_Disable_Cursor_Blink(void)
{
	display_control &= (uint8_t)~CURSOR_BLINK_ON;
	EduBase_LCD_Send_Command(DISPLAY_CONTROL | display_control);
}

void EduBase_LCD_Enable_Cursor_Blink(void)
{
	display_control |= CURSOR_BLINK_ON;
	EduBase_LCD_Send_Command(DISPLAY_CONTROL | display_control);
}

void EduBase_LCD_Scroll_Display_Left(void)
{
	EduBase_LCD_Send_Command(
		CURSOR_OR_DISPLAY_SHIFT | DISPLAY_MOVE | MOVE_LEFT
	);
}

void EduBase_LCD_Scroll_Display_Right(void)
{
	EduBase_LCD_Send_Command(
		CURSOR_OR_DISPLAY_SHIFT | DISPLAY_MOVE | MOVE_RIGHT
	);
}

void EduBase_LCD_Left_to_Right(void)
{
	display_mode |= ENTRY_SHIFT_INCREMENT;
	EduBase_LCD_Send_Command(ENTRY_MODE_SET | display_mode);
}

void EduBase_LCD_Right_to_Left(void)
{
	display_mode &= (uint8_t)~ENTRY_SHIFT_INCREMENT;
	EduBase_LCD_Send_Command(ENTRY_MODE_SET | display_mode);
}

void EduBase_LCD_Create_Custom_Character(
	uint8_t location,
	uint8_t character_buffer[]
)
{
	location &= 0x07;
	EduBase_LCD_Send_Command(
		SET_CGRAM_ADDR | (uint8_t)(location << 3)
	);

	for (uint8_t i = 0; i < 8; ++i)
	{
		EduBase_LCD_Send_Data(character_buffer[i]);
	}
}

void EduBase_LCD_Display_String(char *string)
{
	if (string == 0)
	{
		return;
	}

	while (*string != '\0')
	{
		EduBase_LCD_Send_Data((uint8_t)*string++);
	}
}

void EduBase_LCD_Display_Integer(int value)
{
	char buffer[32];
	sprintf(buffer, "%d", value);
	EduBase_LCD_Display_String(buffer);
}

void EduBase_LCD_Display_Double(double value)
{
	char buffer[32];
	sprintf(buffer, "%.6f", value);
	EduBase_LCD_Display_String(buffer);
}

void EduBase_LCD_Display_Heart(void)
{
	EduBase_LCD_Enable_Display();
	EduBase_LCD_Clear_Display();
	EduBase_LCD_Set_Cursor(0, 0);
	EduBase_LCD_Send_Data(HEART_SHAPE_LOCATION);
}