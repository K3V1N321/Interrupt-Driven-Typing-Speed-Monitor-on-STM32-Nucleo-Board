#include "speed_moving_average.h"


#define TIMER_INTERRUPT_TIME_SEC 0.5
#define WINDOW_TIME_RANGE_SEC 60
#define WINDOW_SIZE ((int)(WINDOW_TIME_RANGE_SEC / TIMER_INTERRUPT_TIME_SEC))

/**
  * @brief  Update index pointer for circular buffer
  * @param  index: Index for circular buffer
  * @retval uint8_t: Updated value for circular buffer index pointer
  */
uint8_t __update_index__(uint8_t index) {
	if (index == WINDOW_SIZE - 1) {
		return 0;
	}
	else {
		return index + 1;
	}
}

/**
 *  @brief  Compute the current average speed for the current window of values
 *  @param  runningTotal: Current running total of speed values
 *  @param  curWindowSize: Current size of window of speed values
 *  @retval uint8_t: Average speed
 */
uint8_t __compute_average_speed__(uint16_t runningTotal, uint8_t curWindowSize) {
	if (curWindowSize == WINDOW_SIZE) {
		return (uint8_t)(runningTotal / (curWindowSize + 1));
	}
	else {
		return (uint8_t)(runningTotal / curWindowSize);
	}
}


void handle_speed_moving_average() {
	uint8_t timerTriggered = 0;
	uint8_t speedBuffer[WINDOW_SIZE];
	uint8_t numCharsTypedCopy = 0;
	uint8_t curSpeed = 0;
	uint16_t runningTotal = 0;
	uint8_t curAverageSpeed = 0;
	uint8_t prevAverageSpeed = 0;
	uint8_t curWindowSize = 0;
	uint8_t startIndex = 0;
	uint8_t endIndex = 0;


	while (1) {
		__disable_irq();
		timerTriggered = timerFlag;
		timerFlag = 0;
		__enable_irq();

		if (timerTriggered) {
			__disable_irq();
			numCharsTypedCopy = numCharsTyped;
			numCharsTyped = 0;
			__enable_irq();

			curSpeed = (int)(numCharsTypedCopy * WINDOW_SIZE);

			if (curWindowSize == WINDOW_SIZE) {
				runningTotal -= speedBuffer[startIndex];
				startIndex = __update_index__(startIndex);
			}

			runningTotal += curSpeed;

			curAverageSpeed = __compute_average_speed__(runningTotal, curWindowSize);


			if (curAverageSpeed != prevAverageSpeed) {
				display_ClearSpeed();
				display_WriteSpeed(curAverageSpeed);
			}

			prevAverageSpeed = curAverageSpeed;
			speedBuffer[endIndex] = curSpeed;

			endIndex = __update_index__(endIndex);

			if (curWindowSize < WINDOW_SIZE) {
				curWindowSize++;
			}

			timerTriggered = 0;
		}
	}
}
