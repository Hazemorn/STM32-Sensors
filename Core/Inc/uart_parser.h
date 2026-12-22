#ifndef UART_PARSER_H
#include <stdbool.h>
#include <stdint.h>

#define MAX_CMD_LEN 16U

typedef enum {
    STATE_WAIT_START,
    STATE_READ_CMD,
    STATE_READ_PARAM,
    STATE_READ_CS_HIGH,
    STATE_READ_CS_LOW,
    STATE_WAIT_END    
} ParserState;


typedef struct {
    ParserState state;
    char cmd[MAX_CMD_LEN];
    uint8_t cmd_idx;
    int32_t param;
    uint32_t param_sign;
    bool has_digits;
    uint8_t calc_cs;
    uint8_t rx_cs;
} UartParser;

void parser_init(UartParser *p);
bool parser_feed_byte(UartParser *p, char ch);

#endif /* UART_PARSER_H */