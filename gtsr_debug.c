#include "gtsr_debug.h"
#include "gtsr_gpio.h"
#include "gtsr_uart.h"
#include "printf/printf.h"
#include "stm32g4xx.h"
#include "stm32g4xx_hal_cortex.h"
#include "stm32g4xx_hal_uart.h"
#include "stm32g4xx_hal_uart_ex.h"
#include <stdarg.h>
#include <stdint.h>

/** @brief Milliseconds in 1 second */
#define MILLIS            1000

/** @brief Timeout for UART. Minimum of 1ms timeout */
#define UART_TIMEOUT(len) ((((len) * MILLIS) / DEBUG_BAUD_RATE) + 1)

static inline void gtsr_puts(const uint8_t *string, uint16_t size);
static inline void gtsr_putchar(char ch);
static gtsr_uart_t uart_handle;

void testCallback(uint8_t data, volatile void *args);

void gtsr_debug_init(gtsr_uart_modules_t module, gtsr_uart_tx_pin_t tx_pin,
                     gtsr_uart_rx_pin_t rx_pin, gtsr_uart_txrx_swap_t swap_en) {

    // Initialize UART
    gtsr_uart_init_t debug_uart;
    debug_uart.module = module;
    debug_uart.tx_pin = tx_pin;
    debug_uart.rx_pin = rx_pin;
    debug_uart.wordlength = GTSR_UART_WORDLENGTH_8B;
    debug_uart.fifomode = GTSR_UART_FIFOMODE_ENABLE;
    debug_uart.oversamplingmode = GTSR_UART_OVERSAMPLING_16;
    debug_uart.txrx_swap = swap_en;
    debug_uart.paritybit = GTSR_UART_NOPARITY;
    debug_uart.stopbits = GTSR_UART_STOPBITS_1;
    debug_uart.baudRate = DEBUG_BAUD_RATE;
    debug_uart.args = NULL;
    debug_uart.callback = testCallback;

    gtsr_uart_init(&debug_uart, &uart_handle);
}

void testCallback(uint8_t data, volatile void *args) { GTSR_PRINTF("Data Received: %c\n", data); }

int gtsr_printf(const char *format, ...) {
    char buffer[MAX_UART_PRINT_CHARS] = {0};
    va_list va;
    va_start(va, format);
    int count = vsnprintf_(buffer, MAX_UART_PRINT_CHARS, format, va);
    if (count <= 0) {
        va_end(va);
        return 0;
    }
    if (count > MAX_UART_PRINT_CHARS) {
        count = MAX_UART_PRINT_CHARS;
    }
    gtsr_puts((uint8_t *)buffer, count);
    va_end(va);
    return count;
}
static inline void gtsr_puts(const uint8_t *string, uint16_t size) {
    gtsr_uart_write(&uart_handle, string, size);
    gtsr_uart_write(&uart_handle, string, size);
}

static inline void gtsr_putchar(char ch) {
    gtsr_uart_write(&uart_handle, (uint8_t *)&ch, sizeof(ch));
}

int __io_putchar(int ch) {
    gtsr_putchar(ch);
    return 1;
}

void putchar_(char character) { gtsr_putchar(character); }

#ifdef USE_FULL_ASSERT
/**
 * @brief  Reports the name of the source file and the source line number
 *         where the assert_param error has occurred.
 * @param  file: pointer to the source file name
 * @param  line: assert_param error line source number
 * @retval None
 */
void assert_failed(uint8_t *file, uint32_t line) {
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line
       number, ex: printf("Wrong parameters value: file %s on line %d\r\n", file,
       line) */
    /* USER CODE END 6 */
    (void)file;
    (void)line;
}
#endif /* USE_FULL_ASSERT */

void gtsr_assert(const char *file, int line, const char *function, const char *expression,
                 const char *message) {
    GTSR_PRINTF("%s:%d:%s - %s - %s", file, line, function, expression, message);
}
