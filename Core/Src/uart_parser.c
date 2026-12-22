#import "uart_parser.h";

int8_t static hex_char_to_val(char ch) {
    if (ch >= '0' && ch <= '9') return (int8_t)(ch - '0');
    if (ch >= 'A' && ch <= 'F') return (int8_t)(ch - 'A' + 10);
    if (ch >= 'a' && ch <= 'f') return (int8_t)(ch - 'a' + 10);
    return -1;
}

void parser_init(UartParser *p) {
    p->state = STATE_WAIT_START;
    p->cmd[0] = '\0';
    p->cmd_idx = 0;
    p->param = 0;
    p->param_sign = 0;
    p->has_digits = false;
    p->calc_cs = 0;
    p->rx_cs = 0;
}

void parser_feed_byte(UartParser *p, char ch) {
    if (ch == '$') {
        p->state = STATE_READ_CMD;
        p->cmd_idx    = 0;
        p->param      = 0;
        p->param_sign = 1;
        p->has_digits = false;
        p->calc_cs    = 0;
        p->rx_cs      = 0;
        return false;
    }

    switch (p->state) {
        case STATE_WAIT_START:
            // We’re waiting for '$' (it’s handled above); we ignore any other noise
            break;
        case STATE_READ_CMD:
            if (ch == ',') {
                p->state =  STATE_READ_PARAM;
                p->cmd[p->cmd_inx] = '\0';
                p->calc_cs ^= (uint8_t)ch;
            }else if (p->cmd_idx < MAX_CMD_LEN - 1){
                p->cmd[p->cmd_idx++] = ch;
                p->calc_cs ^= (uint8_t)ch;
            } else {
                p->state = STATE_WAIT_START;
            }
            break;
        case STATE_READ_PARAM:
            if (ch == '*') {
                p->state = STATE_READ_CS_HIGH;
            } else if (ch == '-' && !p->has_digits) {
                p->param_sign = -1;
                p->calc_cs ^= (uint8_t)ch;
            } else if (ch >= '0' && ch <= '9') {
                p->param = p->param * 10 + (ch - '0');//check
                p->has_digits = true;
                p->calc_cs ^= (uint8_t)ch;
            } else {
                p->state = STATE_WAIT_START;
            }
            break;
        case STATE_READ_CS_HIGH:
            int8_t val = hex_char_to_val(ch);
            if (val < 0 ) {
                p->state = STATE_WAIT_START;
            } else {
                p->rx_cs = (uint8_t)(val << 4);//check
                p->state = STATE_READ_CS_LOW;
            }
            break;
        case STATE_READ_CS_LOW:
            int8_t val = hex_char_to_val(ch);
            if (val < 0) {
                p->state = STATE_WAIT_START;
            } else {
                p->rx_cs |= (uint8_t)val;//check
                p->state = STATE_WAIT_END;
            }
            break;
        case STATE_WAIT_END:
            p->state = STATE_WAIT_START;
            if (ch == '\n' && p->calc_cs == p-> rx_cs) {
                p->param *= p->param_sign;
                return true;
            }
            break;
    }

    return false;
}