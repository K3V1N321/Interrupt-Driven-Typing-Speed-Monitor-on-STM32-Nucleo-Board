#ifndef __SPEED_MOVING_AVERAGE_H_
#define __SPEED_MOVING_AVERAGE_H_

#include <stdint.h>
#include "main.h"

uint8_t __update_index__(uint8_t index);
uint8_t __compute_average_speed__(uint16_t runningTotal, uint8_t curWindowSize);
void handle_speed_moving_average();

#endif /* INC_SPEED_MOVING_AVERAGE_H_ */
