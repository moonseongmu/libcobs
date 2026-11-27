/*
 *Copyright (C) 2026  Moon Seongmu
 *SPDX-License-Identifier: MIT
 */

#include "cobs.h"
#include <stdint.h>

// encodes packet from src_buffer into dest_buffer,
// returns cobs_return struct, count includes trailing 0
cobs_return cobs_encode(uint8_t *src_buffer,
                        uint8_t *dest_buffer,
                        size_t src_size,
                        size_t dest_size)
{
    cobs_return ret = { .count = 0 };
    // check for null ptrs
    if (src_buffer == nullptr || dest_buffer == nullptr)
    {
        ret.status = NULL_BUFFER;
        return ret;
    }

    if (src_size == 0)
    {
        ret.status = SRC_BUFFER_ZERO_LENGTH;
        return ret;
    }

    // check that there is headroom for stuffing overhead
    if (dest_size < src_size + 2)
    {
        ret.status = DESTINATION_BUFFER_OVERFLOW;
        return ret;
    }

    size_t write_index = 1;
    size_t count_index = 0;
    uint8_t count = 1;

    for (size_t read_index = 0; read_index < src_size; read_index++)
    {
        uint8_t byte = src_buffer[read_index];
        if (byte == 0)
        {
            dest_buffer[count_index] = count;
            count_index = write_index++;
            count = 1;
        }
        else
        {
            count++;
            dest_buffer[write_index++] = byte;
            if (read_index == src_size - 1) // end of src
            {
                break;
            }
            if (count == 0xFF)
            {
                dest_buffer[count_index] = count;
                count_index = write_index++;
                count = 1;
            }
        }
    }
    dest_buffer[count_index] = count;
    dest_buffer[write_index] = 0;

    ret.count = write_index + 1;
    ret.status = SUCCESS;
    return ret;
}

// decodes packet from src_buffer into dest_buffer, returns number of bytes
// decoded)
int cobs_decode(uint8_t *src_buffer, uint8_t *dest_buffer, size_t src_size)
{
    return 0;
}

int cobs_decode_inplace(uint8_t *buffer, size_t size)
{
    return 0;
}