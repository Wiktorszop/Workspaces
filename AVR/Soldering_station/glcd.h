#ifndef GLCD_H_
#define GLCD_H_

#include <avr/io.h>
#include <avr/pgmspace.h>
#include <util/delay.h>
#include "static_bitmaps.h"
#include <stdlib.h>

static void GLCD_Pin_Set();
void GLCD_Command(uint8_t command);
void GLCD_Char(uint8_t data);
void GLCD_String_Big(uint8_t *str);
void GLCD_String(uint8_t *str);
void GLCD_Custom_Char(uint8_t w);
void GLCD_Custom_Char_Bitmap(uint8_t w);
void GLCD_Init(void);
void GLCD_GraphicMode(uint8_t bool);
void GLCD_Clear(uint8_t bool);
void GLCD_Draw_Line(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1);
void GLCD_String_Int(uint16_t variable);
void GLCD_DrawBitmap(const uint8_t *image);
void GLCD_DrawBitmap_Temp(const uint8_t *image);
void GLCD_Set_Cursor(uint8_t x, uint8_t y);

#endif
