/*
 ============================================================================
 Name        : Lab2.c
 Author      : Austin Tian
 Version     :
 Copyright   : Copyright 2020
 Description : Signed number and unsigned numbers, Ansi-style
 ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define SIZE 32   // maximum size of the binary number is 32 bit. 
#define number1 "11000001010010000000000000000000"
#define number2 "01000001010101000000000000000000"
void convert_binary_to_signed(const char *binary)
{
	int value = 0;

	// Convert first 7 bits normally
	for (int i = 1; i < 8; i++) {
		value = value * 2 + (binary[i] - '0'); //since '1' is 49 and '0' is 48 for ASCII value i use binari[i] - '0' to get 1 or 0
	}

	// If MSB is 1 ? negative number (two's complement)
	if (binary[0] == '1') {
		value -= 128;
	}

	printf("Signed decimal value = %d\n", value);
}

void convert_binary_to_float(const char *binary)
{
    	// 1. SIGN BIT 
	int sign = (binary[0] == '1') ? -1 : 1; //if first number is one sign is negative and vice versa
	// 2. EXPONENT (8 bits, biased by 127)
	int exponent = 0;
	for (int i = 1; i <= 8; i++) {
		exponent = exponent * 2 + (binary[i] - '0'); //calculate the exponent
	}
	exponent -= 127; // remove bias
	// 3. Significand (23 bits)
	float significand = 1.0f;   // implicit leading 1
	float frac_value = 0.5f;

	for (int i = 9; i < 32; i++) {
    		if (binary[i] == '1') {
        		significand += frac_value;
    		}
    		frac_value /= 2.0f; //frac value will keep dividing by 2 as long as it reaches the end.
	}
	// 4. FINAL VALUE
	float result = sign * significand * powf(2, exponent); //calculate the final number
	printf("Floating-point value = %f\n", result);


}	
char *menu =    "\n" \
                "\n" \
                "===================================================================\n" \
                "************Please select the following options********************\n" \              
                " *    1. Binary number to signed decimal number conversion.(Lab 2) *\n" \
                " *    2. Binary number to Floating number conversion (Lab 2)       *\n" \
                " *******************************************************************\n" \
                " *    e. To Exit, Type 'e'                                         *\n" \
                " *******************************************************************\n";

int main(void) {
	    char options;  // the option should only be a byte
        char inputs[33] = {0};  // 32-bit string plus a ending indicator.         
        do{
            puts(menu); /* prints Memory Simulation */
            scanf(" %c", &options); // this line ignores \n everytime i press enter so it doesn't print results twice
            switch (options)
            {             
                case '1': /* lab 2. Convert binary number into a SIGNED decimal
                           number and display */
                    puts("Please input your BINARY number, "\
                            "I will convert it to signed decimal:");
                    scanf("%s", &inputs[0]);  // Input must be a string with 0/1
                    // Finish function convert_binary_to_signed to convert the 8-bit binary inputs to signed decimal number.
                    convert_binary_to_signed(inputs);
                    continue;
                case '2':/* lab 2. Convert 32-bit binary number into a floating 
                          *  point number number and display */
                    puts("Please input your 32-bit floating point number " \
                            "in binary, I will convert it to decimal");
                    scanf("%s", &inputs[0]);  // Input must be a string with 0/1
                    // Finish function convert_binary_to_float to convert the 32-bit binary inputs to floating point number. 
                    convert_binary_to_float(inputs);
                    continue;  
                case 'e':
                    puts("Code finished, exit now");
                    return EXIT_SUCCESS;
                default:
                    puts("Not a valid entry, exit now");
                    continue;                  
            } 
        }while (1);
}
