#ifndef CMD_PARSER_H
#define CMD_PARSER_H

#include <stdint.h>

typedef enum{
    CMD_SUCCESS = 0,
    CMD_ERR_UNKOWN,
    CMD_ERR_INVALID_ARGS
}cmd_status_t;

// Signature for command callback functions
typedef cmd_status_t (*cmd_handler_t)(uint32_t argc, char *argv[]);

// Command Registry Structure
typedef struct{
    const char *cmd_name;
    cmd_handler_t handler;
    const char *help_desc;
} cmd_entry_t;

// API Functions
void cmd_parser_init(void);
cmd_status_t cmd_parser_execute(char *frame);
#endif