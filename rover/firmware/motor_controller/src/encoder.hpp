#pragma once
#include <Arduino.h>
#include <stdint.h>
#include <rcl/rcl.h>


void initializeEncoders();
void getEncoderCounts(
    int32_t &fl,
    int32_t &fr,
    int32_t &bl,
    int32_t &br);

