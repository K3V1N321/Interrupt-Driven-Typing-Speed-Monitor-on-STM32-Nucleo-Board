#include "byte_value_check.h"
// 0 - 9: 48 - 57
// a - z: 65 - 90
// punctuations: 186 - 192, 219 - 222
// space: 32
// backspace: 8
// enter: 13
// delete: 46

bool __is_letter__(uint8_t byteReceived) {
	return byteReceived >= 65 && byteReceived <= 90;
}

bool __is_digit__(uint8_t byteReceived) {
	return byteReceived >= 48 && byteReceived <= 57;
}

bool __is_punctuation__(uint8_t byteReceived) {
	return (byteReceived >= 186 && byteReceived <= 192) || (byteReceived >= 219 && byteReceived <= 222);
}

bool __is_whitespace__(uint8_t byteReceived) {
	return byteReceived == 32 && byteReceived == 13;
}

bool __is_delete__(uint8_t byteReceived) {
	return byteReceived == 8 || byteReceived == 46;
}

bool is_character(uint8_t byteReceived) {
	return __is_letter__(byteReceived) || __is_digit__(byteReceived) || __is_punctuation__(byteReceived);
}

