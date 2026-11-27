/*
 *Copyright (C) 2026  Moon Seongmu
 *SPDX-License-Identifier: MIT
 */

#pragma once

#include <stdint.h>

typedef enum
{
    SUCCESS = 0,
    SRC_BUFFER_ZERO_LENGTH = -1,
    DESTINATION_BUFFER_OVERFLOW = -2,
    NULL_BUFFER = -3
} cobs_status;

typedef struct
{
    cobs_status status;
    size_t count;
} cobs_return;

cobs_return cobs_encode(uint8_t *src_buffer,
                        uint8_t *dest_buffer,
                        size_t src_size,
                        size_t dest_size);