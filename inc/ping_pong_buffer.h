#ifndef PING_PONG_BUFFER_H
#define PING_PONG_BUFFER_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#define PINGPONG_BUF_SIZE 32

typedef struct pingpong_buf{
    uint8_t buf[2][PINGPONG_BUF_SIZE]; // Bank 0 and Bank 1
    volatile uint8_t active_bank;      // 0 or 1 set by ISR
    volatile uint32_t write_index;     // till what active bank is witten
    volatile uint8_t ready_bank;       // Bank containing complete packet ready for Main
    volatile uint8_t bank_ready_flag;  // Set to 1 when a frame is ready
    volatile uint32_t ready_len;       // Length of frame in ready_ban
}pingpong_buf_t;

// API function

void pingpong_init(pingpong_buf_t *pp);
void pingpong_put_char(pingpong_buf_t *pp, uint8_t ch);
bool pingpong_get_frame(pingpong_buf_t *pp, char **out_frame, uint32_t *out_len);

#endif