#ifndef __BYTE_VALUE_CHECK_H_
#define __BYTE_VALUE_CHECK_H_

#include <stdbool.h>
#include <stdint.h>

bool __is_letter__(uint8_t byteReceived);
bool __is_digit__(uint8_t byteReceived);
bool __is_punctuation__(uint8_t byteReceived);
bool __is_whitespace__(uint8_t byteReceived);
bool __is_delete__(uint8_t byteReceived)
bool is_character(uint8_t byteReceived);

#endif /* _BYTE_VALUE_CHECK_H_ */
