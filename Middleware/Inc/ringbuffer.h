#ifndef RINGBUFFER_H
#define RINGBUFFER_H

#include <stdint.h>
#include <stddef.h>

typedef struct 
{
    uint8_t *buffer;
    size_t head;
    size_t tail;
    size_t size;
} RingBuffer_t;

uint8_t RingBuffer_Init(RingBuffer_t *rb, const size_t buf_size, uint8_t *buffer);

#endif