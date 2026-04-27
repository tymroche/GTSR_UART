#ifndef GTSR_DEBUG_H
#define GTSR_DEBUG_H

#ifdef __cplusplus
extern "C" {
#endif

#include "gtsr_uart.h"
#include "stm32g4xx.h"
#include "stm32g4xx_hal.h"
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>

#define DEBUG_BAUD_RATE      921600
#define MAX_UART_PRINT_CHARS 256

#define LOG_COLOR_BLACK      "30"
#define LOG_COLOR_RED        "31"
#define LOG_COLOR_GREEN      "32"
#define LOG_COLOR_YELLOW     "33"
#define LOG_COLOR_BLUE       "34"
#define LOG_COLOR_PURPLE     "35"
#define LOG_COLOR_CYAN       "36"
#define LOG_COLOR_WHITE      "37"
#define LOG_COLOR(COLOR)     "\033[0;" COLOR "m"
#define LOG_BOLD(COLOR)      "\033[1;" COLOR "m"
#define LOG_RESET_COLOR      "\033[0m"

#define ATTR_PRINTF(one_based_format_index, first_arg)                                             \
    __attribute__((format(printf, (one_based_format_index), (first_arg))))

/**
 * @brief Log level
 *
 */
typedef enum {
    GTSR_LOG_NONE,   /*!< No log output */
    GTSR_LOG_ERROR,  /*!< Critical errors, software module can not recover on its own */
    GTSR_LOG_WARN,   /*!< Error conditions from which recovery measures have been taken */
    GTSR_LOG_INFO,   /*!< Information messages which describe normal flow of events */
    GTSR_LOG_DEBUG,  /*!< Extra information which is not necessary for normal use (values, pointers,
                        sizes, etc). */
    GTSR_LOG_VERBOSE /*!< Bigger chunks of debugging information, or frequent messages which can
                        potentially flood the output. */
} gtsr_log_level_t;

#define STRINGIFY(x)  #x
#define XSTRINGIFY(x) STRINGIFY(x)

#ifndef GTSR_LOG_LEVEL
#define GTSR_LOG_LEVEL GTSR_LOG_INFO
#endif

#define GTSR_DEBUG_INIT(module, tx_pin, rx_pin, swap_en)                                           \
    do {                                                                                           \
        if (GTSR_LOG_LEVEL >= GTSR_LOG_ERROR) {                                                    \
            gtsr_debug_init(module, tx_pin, rx_pin, swap_en);                                      \
        }                                                                                          \
    } while (0)

/**
 * macro to print out strings over UART. Use the same as printf
 * GTSR_DEBUG_PRINTFS is defined when compiled using "make debug"
 */
#define GTSR_LOGGER(level, color, fmt, ...)                                                        \
    do {                                                                                           \
        if (GTSR_LOG_LEVEL >= level) {                                                             \
            gtsr_printf("%s%s:%s:%s " fmt "%s\n", LOG_BOLD(color), __FILE__, XSTRINGIFY(__LINE__), \
                        LOG_COLOR(color), ##__VA_ARGS__, LOG_RESET_COLOR);                         \
        }                                                                                          \
    } while (0)

#define GTSR_LOGE(fmt, ...) GTSR_LOGGER(GTSR_LOG_ERROR, LOG_COLOR_RED, fmt, ##__VA_ARGS__)
#define GTSR_LOGW(fmt, ...) GTSR_LOGGER(GTSR_LOG_WARN, LOG_COLOR_YELLOW, fmt, ##__VA_ARGS__)
#define GTSR_LOGI(fmt, ...) GTSR_LOGGER(GTSR_LOG_INFO, LOG_COLOR_GREEN, fmt, ##__VA_ARGS__)
#define GTSR_LOGD(fmt, ...) GTSR_LOGGER(GTSR_LOG_DEBUG, LOG_COLOR_PURPLE, fmt, ##__VA_ARGS__)
#define GTSR_LOGV(fmt, ...) GTSR_LOGGER(GTSR_LOG_VERBOSE, LOG_COLOR_WHITE, fmt, ##__VA_ARGS__)

#define GTSR_PRINTF(fmt, ...)                                                                      \
    do {                                                                                           \
        if (GTSR_LOG_LEVEL >= GTSR_LOG_INFO) {                                                     \
            gtsr_printf(fmt, ##__VA_ARGS__);                                                       \
        }                                                                                          \
    } while (0)

/**
 * Initializes UART
 */
void gtsr_debug_init(gtsr_uart_modules_t module, gtsr_uart_tx_pin_t tx_pin,
                     gtsr_uart_rx_pin_t rx_pin, gtsr_uart_txrx_swap_t swap_en);

/**
 * Used in macro GTSR_PRINTF to print out a string over uart
 * NOTE: do not use this to print over UART, use GTSR_PRINTF macro instead
 */
int gtsr_printf(const char *format, ...) ATTR_PRINTF(1, 2);

// Undef to make sure it doesn't affect other files especially printf.h
#undef ATTR_PRINTF

#if defined(DEBUG)
#define ASSERT_UNREACHABLE() assert(false)
#elif defined(NDEBUG)
#define ASSERT_UNREACHABLE() __unreachable()
#else
#error "Unknown macro expansion of ASSERT_UNREACHABLE"
#endif

#ifdef __cplusplus
}
#endif

#endif // GTSR_DEBUG_H
