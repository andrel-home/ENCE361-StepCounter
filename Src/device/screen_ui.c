#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "device/ssd1306.h"
#include "device/ssd1306_conf.h"
#include "device/ssd1306_fonts.h"

#include "device/screen_ui.h"
#include "device/user_adc.h"
#include "stepcounter.h"
#include "statemachine.h"

#define BUFFER_MAX_SIZE 50
static char formattedText[BUFFER_MAX_SIZE];


void ScreenInit() {
	ssd1306_Init();
	ssd1306_SetCursor(0, 0);
}

//Basic template that prints a title, and string
void PrintTemplate(char* title, char* formattedDataString) {

	ssd1306_Fill(Black); // Clear screen

	ssd1306_SetCursor(0, 0);
	ssd1306_WriteString(title, Font_7x10, White);

	ssd1306_SetCursor(0, 15);
	ssd1306_WriteString(formattedDataString, Font_7x10, White);

	//Print Test mode message
	if (GetState() == TEST){
		ssd1306_SetCursor(0, 55);
		ssd1306_WriteString("* TEST MODE ACTIVE", Font_6x8, White);
	}

	ssd1306_UpdateScreen();
}

//Formats data (with units) into a buffer for printing
char* SimpleFormatData(int value, char* units) {

	snprintf(formattedText, sizeof(formattedText), "%d%s", value, units);

	return formattedText;
}

void PrintCurrentSteps() {
	if (GetUnit() == UNIT_A) {
		PrintTemplate("Steps Taken:", SimpleFormatData(GetSteps(), " Steps"));
	} else {
		PrintTemplate("Steps Taken:", SimpleFormatData(GetStepGoalPercentage(), "% of Goal"));
	}
}

void PrintGoalProgress() {
	snprintf(formattedText, sizeof(formattedText), "%d / %d steps", GetSteps(), GetGoal());

	PrintTemplate("Current Progress:", formattedText);
}

void PrintCurrentDist() {

	if (GetUnit() == UNIT_A) {
			snprintf(formattedText, sizeof(formattedText), "%d.%02d Km", GetStepDistanceKm(), GetStepDistanceM());

			PrintTemplate("Current Distance:", formattedText);
		} else {
			PrintTemplate("Current Distance:", SimpleFormatData(GetStepDistanceYards(), " Yards"));
		}

}

void PrintSetGoal()
{
	PrintTemplate("Set Goal To:", SimpleFormatData(GetNewGoal(), " steps"));
}

void DisplayGoalComplete() {

	ssd1306_Fill(Black); // Clear screen

	ssd1306_SetCursor(35, 0);
	ssd1306_WriteString("Goal", Font_11x18, White);
	ssd1306_SetCursor(0, 30);
	ssd1306_WriteString("Complete!!!", Font_11x18, White);

	ssd1306_UpdateScreen();
}


