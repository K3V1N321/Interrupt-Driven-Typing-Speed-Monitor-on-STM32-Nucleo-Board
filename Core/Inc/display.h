#ifndef __DISPLAY_H
#define __DISPLAY_H

#include "ssd1306.h"
#include "ssd1306_fonts.h"
#include <stdio.h>

void display_Init(void);
void display_WriteSpeed(uint16_t numCharsTyped);
void display_ClearSpeed(void);

#endif /* __DISPLAY_H */
