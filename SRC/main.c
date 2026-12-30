#include "STD_TYPES.h"
#include "DIO/DIO.h"
#include "EXTI/EXTI.h"
#include "LCD/LCD.h"
#include "DELAY.h"
#include "KEYPAD/KEYPAD.h"
#include <GI.h>
#include <stdlib.h>

#define MCUCR_REG (*(volatile uint8_t*)0x55)

volatile uint8_t deleteFlag = 0;
volatile uint8_t deleteEveryThingFlag = 0;
volatile uint8_t onOrOff = 0;
uint8_t calculatorState = 1;
uint8_t previousState = 1;

uint8_t any_Keypad_is_pressed(uint8_t pressedKey[4][4])
{
    uint8_t elseButton = (
        pressedKey[0][0] == LOW || pressedKey[0][1] == LOW ||
        pressedKey[0][2] == LOW || pressedKey[0][3] == LOW ||
        pressedKey[1][0] == LOW || pressedKey[1][1] == LOW ||
        pressedKey[1][2] == LOW || pressedKey[1][3] == LOW ||
        pressedKey[2][0] == LOW || pressedKey[2][1] == LOW ||
        pressedKey[2][2] == LOW || pressedKey[2][3] == LOW ||
        pressedKey[3][0] == LOW || pressedKey[3][1] == LOW ||
        pressedKey[3][2] == LOW || pressedKey[3][3] == LOW
    );

    return elseButton;
}

void reset_keypad_array(uint8_t pressedKey[4][4])
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            pressedKey[i][j] = HIGH;
        }
    }
}

void wait_for_key_release(uint8_t pressedKey[4][4])
{
    do
    {
    	reset_keypad_array(pressedKey);
        KEYPAD_scan(pressedKey);
        _delay_ms(5);
    }
    while (any_Keypad_is_pressed(pressedKey));

    _delay_ms(20);
}

void deleteNumber()
{
	deleteFlag = 1;
}

void clearEveryThing()
{
	deleteEveryThingFlag = 1;
}

void OnOff()
{
	onOrOff = 1;
}

EXTI_setting_t INT0_config =
{
	 INT0,
	 SENSE_FALING_EDGE,
	 clearEveryThing
};

EXTI_setting_t INT1_config =
{
	 INT1,
	 SENSE_FALING_EDGE,
	 deleteNumber
};

EXTI_setting_t INT2_config =
{
	 INT2,
	 SENSE_RISING_EDGE,
	 OnOff
};


float parseNumber(char expression[], uint8_t *index)
{
    float number = 0;
    float decimalPlace = 0.1;
    uint8_t digit;
    uint8_t decimalMode = 0;

    for (; *index < 16; (*index)++)
    {
        if (expression[*index] == '+' ||
            expression[*index] == '-' ||
            expression[*index] == '*' ||
            expression[*index] == '/' ||
            expression[*index] == '\0')
        {
            break;
        }

        if (expression[*index] == '.')
        {
            decimalMode = 1;
            continue;
        }

        digit = expression[*index] - '0';

        if (decimalMode == 0)
        {
            number = number * 10 + digit;
        }
        else
        {
            number += digit * decimalPlace;
            decimalPlace /= 10;
        }
    }

    return number;
}


float calculateExpression(char expression[], uint8_t *error)
{

	*error = 0;

    uint8_t index = 0;

    float result;
    float nextNumber;
    char operation;

    result = parseNumber(expression, &index);

   	while (expression[index] != '\0')
   	{
   	   	operation = expression[index];
   	    index++;
   	   	nextNumber = parseNumber(expression, &index);

   	   	switch(operation)
   	   	{
   	   	    case '+':
   	   	        result += nextNumber;
   	   	        break;

   	   	    case '-':
   	   	    	result -= nextNumber;
   	   	        break;

   	   	    case '*':
   	   	    	result *= nextNumber;
   	   	        break;

   	   	    case '/':
   	   	    if (nextNumber == 0)
   	   	    {
   	   	        *error = 1;
   	   	        return 0;
   	   	    }
   	   	    	result /= nextNumber;
   	   	        break;
   	   	}
   	}



   	return result;

}

uint8_t validateExpression(char expression[])
{
    uint8_t index = 0;
    uint8_t decimalFound = 0;

    if (expression[0] < '0' || expression[0] > '9')
    {
        return 0;
    }

    while (expression[index] != '\0')
    {
        char current = expression[index];

        if (current >= '0' && current <= '9')
        {
            // Valid digit
        }
        else if (current == '.')
        {
            if (decimalFound == 1)
            {
                return 0;
            }

            if (expression[index + 1] < '0' ||
                expression[index + 1] > '9')
            {
                return 0;
            }

            decimalFound = 1;
        }
        else if (current == '+' || current == '-' ||
                 current == '*' || current == '/')
        {
            if (index == 0 ||
                expression[index + 1] == '\0' ||
                expression[index + 1] == '+' ||
                expression[index + 1] == '-' ||
                expression[index + 1] == '*' ||
                expression[index + 1] == '/')
            {
                return 0;
            }

            if (expression[index - 1] == '.')
            {
                return 0;
            }

            decimalFound = 0;
        }
        else
        {
            return 0;
        }

        index++;
    }

    return 1;
}

int main(void)
{
    uint8_t pressedKey[4][4] = {0};

    char keyMap[4][4] =
    {
        {'7', '8', '9', '/'},
        {'4', '5', '6', '*'},
        {'1', '2', '3', '-'},
        {'.', '0', '=', '+'}
    };

	LCD_init();
	KEYPAD_init();

    EXTI_void_init(&INT0_config);
    EXTI_void_init(&INT1_config);
    EXTI_void_init(&INT2_config);

	GI_enable();

    LCD_clear();
    LCD_set_cursor(0, 0);

    char expression[17] = {0};
    uint8_t index = 0;

    uint8_t resultShown = 0;

    while(1)
    {
    	    if(onOrOff == 1)
    	    {
    	        _delay_ms(20);
    	        onOrOff = 0;

    	        if(calculatorState == 1)
    	        {
    	            calculatorState = 0;
    	            LCD_clear();
    	        }
    	        else
    	        {
    	            calculatorState = 1;
    	            LCD_clear();
    	            LCD_set_cursor(0, 0);
    	            index = 0;
    	            expression[0] = '\0';
    	            resultShown = 0;
    	        }
    	    }

    	    if(calculatorState == 0)
    	    {
    	        asm volatile ("cli");

    	        if(calculatorState == 0 && onOrOff == 0)
    	        {
    	            MCUCR_REG = (MCUCR_REG & ~(0x70)) | 0xA0;
    	            asm volatile ("sei");
    	            asm volatile ("sleep");
    	            MCUCR_REG &= ~(1 << 7);
    	        }
    	        else
    	        {
    	            asm volatile ("sei");
    	        }
    	        continue;
    	    }


        reset_keypad_array(pressedKey);

        _delay_ms(20);
        KEYPAD_scan(pressedKey);

        if(deleteEveryThingFlag == 1)
        {
        	    index = 0;
        	    expression[0] = '\0';
        	    LCD_clear();
        	    LCD_set_cursor(0, 0);

        	    resultShown = 0;

        	    deleteEveryThingFlag = 0;
        }

        if(deleteFlag == 1)
        {

        	if (resultShown == 1)
        	{
        	    LCD_clear();
        	    LCD_set_cursor(0, index);
        	    resultShown = 0;
        	}

        	if(index > 0)
        	{
        	    index--;
        	    expression[index] = '\0';
        	    LCD_set_cursor(0, index);
        	    LCD_write_char(' ');
        	    LCD_set_cursor(0, index);

        	}
        	resultShown = 0;
        	deleteFlag = 0;
        }

        if (any_Keypad_is_pressed(pressedKey))
               {
                   uint8_t keyFound = 0;

                   for (uint8_t i = 0; i < 4 && !keyFound; i++)
                   {
                	   for (uint8_t j = 0; j < 4 && !keyFound; j++)
                       {
                           if (pressedKey[i][j] == LOW)
                           {
                               char key = keyMap[i][j];

                               if (resultShown == 1 && key != '=')
                               {
                                   LCD_clear();
                                   index = 0;
                                   expression[0] = '\0';
                                   LCD_set_cursor(0, 0);
                                   resultShown = 0;
                               }

                               if (key == '=')
                               {
                            	   if (index > 0)
                            	   {
                                       uint8_t calculationError;
                                       float answer;
                                       char resultString[24];

                                       // Validate expression before calculating

                                       if (validateExpression(expression) == 1)
                                           {
                                           answer = calculateExpression(
                                           expression,
                                           &calculationError);
                                            }
                                        else
                                         {
                                           calculationError = 1;
                                           answer = 0;
                                         }

                                       LCD_set_cursor(1, 0);
                                       for (uint8_t k = 0; k < 16; k++)
                                       {
                                           LCD_write_char(' ');
                                       }

                                       LCD_set_cursor(1, 0);

                                       if (calculationError == 1)
                                       {
                                           LCD_write_str("Error");
                                       }
                                       else
                                       {
                                           dtostrf(answer, 1, 2, resultString);

                                           for (uint8_t k = 0; resultString[k] != '\0' && k < 16; k++)
                                           {
                                               LCD_write_char(resultString[k]);
                                           }
                                       }

                                       resultShown = 1;
                                   }
                               }
                               else if (index < 16)
                               {
                                   LCD_set_cursor(0, index);

                                   LCD_write_char(key);

                                   expression[index] = key;
                                   index++;
                                   expression[index] = '\0';
                               }
                        keyFound = 1;
                        break;
                    }
                }
            }
            if(keyFound)
            {
                wait_for_key_release(pressedKey);
            }
        }


    }
}
