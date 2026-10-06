#ifndef MOTOR_H
#define MOTOR_H

#include <stdint.h>


void motor_init(void);
void motor_forward(void);
void motor_reverse(void);
void motor_stop(void);
void motor_set_speed(uint8_t percent);

#endif