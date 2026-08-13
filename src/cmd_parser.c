#include <stddef.h>
#include <string.h>
#include "cmd_parser.h"
#include "uart.h"
#include "led.h"

#define MAX_ARGS 8

static cmd_status_t handle_cmd_help(uint32_t argc, char *argv[]);
static cmd_status_t handle_cmd_echo(uint32_t argc, char *argv[]);
static cmd_status_t handle_cmd_led(uint32_t argc, char *argv[]);

static const cmd_entry_t cmd_table[] = {
    {"help", handle_cmd_help, "Display available commands"},
    {"echo", handle_cmd_echo, "Echo input back in UPPERCASE: echo <text>"},
    {"led", handle_cmd_led, "Control LEDs (green, orange, red, blue): led <color> <on|off>"},
};

#define NUM_CMD (sizeof(cmd_table)/sizeof(cmd_entry_t))

static cmd_status_t handle_cmd_help(uint32_t argc, char *argv[]){
    uart_write_string("\r\n ==== Available Commands ====\r\n");
    for(size_t i=0; i<NUM_CMD; i++)
    {
        uart_write_string("  ");
        uart_write_string((char*)cmd_table[i].cmd_name);
        uart_write_string(" - ");
        uart_write_string((char*)cmd_table[i].help_desc);
        uart_write_string("\r\n");
    }
    return CMD_SUCCESS;
}

static cmd_status_t handle_cmd_echo(uint32_t argc, char *argv[]){
    if(argc==1)
        return CMD_ERR_INVALID_ARGS;
    uart_write_string("\r\n");
    for(size_t i=1; i<argc; i++)
    {   
        char *temp;
        temp = argv[i];
        while(*temp){
            if(*temp<='z' && *temp>='a'){
                *temp-=32;
            }
            temp++;
        }
        uart_write_string(argv[i]);
        if(i<argc-1){
            uart_write_string(" ");
        }
    }
    uart_write_string("\r\n");
    return CMD_SUCCESS;
}

static cmd_status_t handle_cmd_led(uint32_t argc, char *argv[]){

    if(argc!=3)
        return CMD_ERR_INVALID_ARGS;

    uint8_t led_no;
    if(strcmp(argv[1],"green")==0){
        led_no = LED_GREEN;
    }
    else if(strcmp(argv[1],"orange")==0){
        led_no = LED_ORANGE;
    }
    else if(strcmp(argv[1],"red")==0){
        led_no = LED_RED;
    }
    else if(strcmp(argv[1],"blue")==0){
        led_no = LED_BLUE;
    }
    else{
        return CMD_ERR_INVALID_ARGS;
    }

    if(strcmp(argv[2],"on")==0){
        led_on(led_no);
    }
    else if(strcmp(argv[2],"off")==0){
        led_off(led_no);
    }
    else{
        return CMD_ERR_INVALID_ARGS;
    }

    uart_write_string("\r\n");
    
    return CMD_SUCCESS;
}

void cmd_parser_init(void)
{

}

// --- Main parser entry point ---

cmd_status_t cmd_parser_execute(char *frame)
{
    if(frame == NULL || strlen(frame)==0){
        return CMD_ERR_INVALID_ARGS;
    }

    uint32_t argc = 0;
    char *argv[MAX_ARGS];
    char *saveptr = NULL;

    char *token = strtok_r(frame, " \r\n", &saveptr);
    while(token!= NULL && argc < MAX_ARGS){
        argv[argc++] = token;
        token = strtok_r(NULL, " \r\n", &saveptr);
    }

    if (argc == 0) return CMD_SUCCESS;

    for(size_t i=0; i<NUM_CMD; i++){
        if(strcmp(argv[0],cmd_table[i].cmd_name) == 0){
            return cmd_table[i].handler(argc, argv);
        }
    }

    uart_write_string(argv[0]);

    return CMD_ERR_UNKOWN;
}