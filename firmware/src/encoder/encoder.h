#ifndef ENCODER_H
#define ENCODER_H

#include <stdint.h>
#define ENCODER_PPR 12

void encoder_init(void);
uint32_t encoder_get_count(void);
uint32_t encoder_get_and_reset_count(void);

#endif