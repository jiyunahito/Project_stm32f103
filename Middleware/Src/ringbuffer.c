#include "ringbuffer.h"
#include "stdlib.h"
#include "string.h"

static uint8_t RingBuffer_Is_Full(RingBuffer_t *rb)
{
    return ((rb->head + 1) == rb->tail);
}

static uint8_t RingBuffer_Is_Empty(RingBuffer_t *rb)
{
    return (rb->tail == rb->head);
}

static size_t get_remaining(RingBuffer_t *rb)
{   
    size_t size = 0, w_ptr = 0, r_ptr = 0;
    // atomic
    w_ptr = rb->head; r_ptr = rb->tail;
    size = (w_ptr >= r_ptr) ? (rb->size - w_ptr + r_ptr) : (r_ptr - w_ptr);

    return size - 1;
}

static uint8_t RingBuffer_Write(RingBuffer_t *rb, const uint8_t *data, size_t data_len)
{
    if(data == NULL || data_len == 0) return 0;

    size_t remaining_space = get_remaining(rb);
    if(remaining_space < data_len) return 0; // 位置不夠直接丟棄

    size_t w_ptr = 0;
    // atomic
    w_ptr = rb->head;
    if(rb->size - w_ptr >= data_len){
        memcpy(rb->buffer[w_ptr], &data[0], data_len);
    }
    else{
        memcpy(rb->buffer[w_ptr], &data[0], rb->size - w_ptr);
        memcpy(rb->buffer[0], &data[rb->size - w_ptr], data_len - (rb->size - w_ptr));
    }
    return 1;
}

static uint8_t RingBuffer_Read(RingBuffer_t *rb, uint8_t *data, size_t read_len)
{
    
}

uint8_t RingBuffer_Init(RingBuffer_t *rb, const size_t buf_size, uint8_t *buffer)
{
    if(rb == NULL || buf_size == 0 || buffer == NULL){
        return 0;
    }
    rb->buffer = buffer;
    rb->head = 0;
    rb->tail = 0;
    rb->size = buf_size;    

    return 1;
}

