#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define BUFFER_SIZE 32

typedef struct ring_buff{
	volatile size_t head;
	volatile size_t tail;
	uint8_t ring_buff[BUFFER_SIZE];
	size_t size;
} ring_buff_t;

// API Functions
void ring_buf_init(ring_buff_t* ring);
bool ring_buf_put(ring_buff_t* ring, uint8_t data);
bool ring_buf_get(ring_buff_t* ring, uint8_t *data);

#endif