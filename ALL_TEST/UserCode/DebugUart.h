#ifndef __DEBUG_UART_H
#define __DEBUG_UART_H


void uart0_send_char(char ch);
void uart0_send_string(char* str);

void DebugUartInit(void);

#endif