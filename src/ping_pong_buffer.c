#include "ping_pong_buffer.h"

void pingpong_init(pingpong_buf_t *pp){
    pp->active_bank = 0;
    pp->write_index = 0;
    pp->ready_bank  = 1;
    pp->bank_ready_flag = 0;
    pp->ready_len = 0; 
}

void pingpong_put_char(pingpong_buf_t *pp, uint8_t ch){
    if (ch == '\n' && pp->write_index == 0) {
        // Swallow lone \n in \r\n sequence to avoid duplicate empty frames
        return;
    }

    pp->buf[pp->active_bank][pp->write_index++] = ch;
    if(ch == '\r' || ch == '\n' || (pp->write_index >= PINGPONG_BUF_SIZE-1)){
        pp->buf[pp->active_bank][pp->write_index] = '\0';
        pp->ready_bank = pp->active_bank;
        pp->active_bank ^= 1;
        pp->bank_ready_flag = 1;
        pp->ready_len = pp->write_index;
        pp->write_index = 0;
    }
}

bool pingpong_get_frame(pingpong_buf_t *pp, char **out_frame, uint32_t *out_len){
    if(pp->bank_ready_flag == 1)
    {
        *out_frame = (char *)pp->buf[pp->ready_bank];
        *out_len = pp->ready_len;
        pp->bank_ready_flag = 0;
        pp->ready_len = 0;
        return true;  // Frame ready and retrieved!
    }
    return false;     // No frame ready yet
}