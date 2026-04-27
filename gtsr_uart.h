#ifndef GTSR_UART_H
#define GTSR_UART_H

#ifdef __cplusplus
extern "C" {
#endif
#include "gtsr_gpio.h"
#include "stm32g4xx.h"
#include <stdint.h>

/**
 * @brief Default Initialization for USART Configuration
 * @param[in] baudrate Baudrate of USART Communication
 * @param[in] usart_module Specific USART module
 * @param[in] uart_tx_pin Transmit pin select for USART
 * @param[in] uart_rx_pin Recieve pin select for USART
 */
#define DEFAULT_UART_INITIALIZER(uart_module, uart_tx_pin, uart_rx_pin, baudrate)                  \
    (uart_init_t) {                                                                                \
        .module = uart_module, .tx_pin = uart_tx_pin, .rx_pin = uart_rx_pin,                       \
        .wordlength = GTSR_UART_WORDLENGTH_8B, .fifomode = GTSR_UART_FIFOMODE_ENABLE,              \
        .oversamplingmode = GTSR_UART_OVERSAMPLING_16, .txrx_swap = GTSR_UART_TXRX_NOSWAP,         \
        .paritybit = GTSR_UART_NOPARITY, .stopbits = GTSR_UART_STOPBITS_1, .baudRate = baudrate    \
    }

typedef void (*uart_callback_handler_t)(uint8_t data, volatile void *args);
typedef struct {
    uart_callback_handler_t callback; // fuction pointer
    void *args;                       // void pointer for arguments to be passed in
} gtsr_uart_callback_init_t;

typedef enum gtsr_uart_err {
    GTSR_UART_OVERRUN_ERR = 3,
    GTSR_UART_MOREDATA = 2,
    GTSR_UART_OK = 1,
    GTSR_UART_NODATA_ERR = -1,
    GTSR_UART_PARITY_ERR = -2,
    GTSR_UART_FRAMING_ERR = -3,
    GTSR_UART_NOISE_ERR = -4,
    GTSR_UART_INVALID_ARG_ERR = -6

} gtsr_uart_err_t;

typedef enum {
    LPUART1_C1 = GPIO_PACK_PORT_PIN(GTSR_GPIOC, GTSR_GPIO_PIN_1), /**< LPUART1, TX Pin C1 Select */
    LPUART1_A2 = GPIO_PACK_PORT_PIN(GTSR_GPIOA, GTSR_GPIO_PIN_2), /**< LPUART1, TX Pin A2 Select */
    LPUART1_B11 =
        GPIO_PACK_PORT_PIN(GTSR_GPIOB, GTSR_GPIO_PIN_11),         /**< LPUART1, TX Pin B11 Select */
    LPUART1_G7 = GPIO_PACK_PORT_PIN(GTSR_GPIOG, GTSR_GPIO_PIN_7), /**< LPUART1, TX Pin G7 Select */
    USART1_C4 = GPIO_PACK_PORT_PIN(GTSR_GPIOC, GTSR_GPIO_PIN_4),  /**< USART1, TX Pin C4 Select */
    USART1_A9 = GPIO_PACK_PORT_PIN(GTSR_GPIOA, GTSR_GPIO_PIN_9),  /**< USART1, TX Pin A9 Select */
    USART1_G9 = GPIO_PACK_PORT_PIN(GTSR_GPIOG, GTSR_GPIO_PIN_9),  /**< USART1, TX Pin G9 Select */
    USART1_B6 = GPIO_PACK_PORT_PIN(GTSR_GPIOB, GTSR_GPIO_PIN_6),  /**< USART1, TX Pin B6 Select */
    USART1_E0 = GPIO_PACK_PORT_PIN(GTSR_GPIOE, GTSR_GPIO_PIN_0),  /**< USART1, TX Pin E0 Select */
    USART2_A2 = GPIO_PACK_PORT_PIN(GTSR_GPIOA, GTSR_GPIO_PIN_2),  /**< USART2, TX Pin A2 Select */
    USART2_A14 = GPIO_PACK_PORT_PIN(GTSR_GPIOA, GTSR_GPIO_PIN_14), /**< USART2, TX Pin A14 Select */
    USART2_D5 = GPIO_PACK_PORT_PIN(GTSR_GPIOD, GTSR_GPIO_PIN_5),   /**< USART2, TX Pin D5 Select */
    USART2_B3 = GPIO_PACK_PORT_PIN(GTSR_GPIOB, GTSR_GPIO_PIN_3),   /**< USART2, TX Pin B3 Select */
    USART3_B10 = GPIO_PACK_PORT_PIN(GTSR_GPIOB, GTSR_GPIO_PIN_10), /**< USART3, TX Pin B10 Select */
    USART3_D8 = GPIO_PACK_PORT_PIN(GTSR_GPIOD, GTSR_GPIO_PIN_8),   /**< USART3, TX Pin D8 Select */
    USART3_C10 = GPIO_PACK_PORT_PIN(GTSR_GPIOC, GTSR_GPIO_PIN_10), /**< USART3, TX Pin C10 Select */
    USART3_B9 = GPIO_PACK_PORT_PIN(GTSR_GPIOB, GTSR_GPIO_PIN_9),   /**< USART3, TX Pin B9 Select */
    UART4_C10 = GPIO_PACK_PORT_PIN(GTSR_GPIOC, GTSR_GPIO_PIN_10),  /**< UART4, TX Pin C10 Select */
    UART5_C12 = GPIO_PACK_PORT_PIN(GTSR_GPIOC, GTSR_GPIO_PIN_12),  /**< UART5, TX Pin C12 Select */
} gtsr_uart_tx_pin_t;

typedef enum {
    LPUART1_C0 = GPIO_PACK_PORT_PIN(GTSR_GPIOC, GTSR_GPIO_PIN_0), /**< LPUART1, RX Pin C0 Select */
    LPUART1_A3 = GPIO_PACK_PORT_PIN(GTSR_GPIOA, GTSR_GPIO_PIN_3), /**< LPUART1, RX Pin A3 Select */
    LPUART1_B10 =
        GPIO_PACK_PORT_PIN(GTSR_GPIOB, GTSR_GPIO_PIN_10),         /**< LPUART1, RX Pin B10 Select */
    LPUART1_G8 = GPIO_PACK_PORT_PIN(GTSR_GPIOG, GTSR_GPIO_PIN_8), /**< LPUART1, RX Pin G8 Select */
    USART1_C5 = GPIO_PACK_PORT_PIN(GTSR_GPIOC, GTSR_GPIO_PIN_5),  /**< USART1, RX Pin C5 Select */
    USART1_A10 = GPIO_PACK_PORT_PIN(GTSR_GPIOA, GTSR_GPIO_PIN_10), /**< USART1, RX Pin A10 Select */
    USART1_B7 = GPIO_PACK_PORT_PIN(GTSR_GPIOB, GTSR_GPIO_PIN_7),   /**< USART1, RX Pin B7 Select */
    USART1_E1 = GPIO_PACK_PORT_PIN(GTSR_GPIOE, GTSR_GPIO_PIN_1),   /**< USART1, RX Pin E1 Select */
    USART2_A3 = GPIO_PACK_PORT_PIN(GTSR_GPIOA, GTSR_GPIO_PIN_3),   /**< USART2, RX Pin A3 Select */
    USART2_A15 = GPIO_PACK_PORT_PIN(GTSR_GPIOA, GTSR_GPIO_PIN_15), /**< USART2, RX Pin A15 Select */
    USART2_D6 = GPIO_PACK_PORT_PIN(GTSR_GPIOD, GTSR_GPIO_PIN_6),   /**< USART2, RX Pin D6 Select */
    USART2_B4 = GPIO_PACK_PORT_PIN(GTSR_GPIOB, GTSR_GPIO_PIN_4),   /**< USART2, RX Pin B4 Select */
    USART3_E15 = GPIO_PACK_PORT_PIN(GTSR_GPIOE, GTSR_GPIO_PIN_15), /**< USART3, RX Pin E15 Select */
    USART3_B11 = GPIO_PACK_PORT_PIN(GTSR_GPIOB, GTSR_GPIO_PIN_11), /**< USART3, RX Pin B11 Select */
    USART3_D9 = GPIO_PACK_PORT_PIN(GTSR_GPIOD, GTSR_GPIO_PIN_9),   /**< USART3, RX Pin D9 Select */
    USART3_C11 = GPIO_PACK_PORT_PIN(GTSR_GPIOC, GTSR_GPIO_PIN_11), /**< USART3, RX Pin C11 Select */
    UART4_C11 = GPIO_PACK_PORT_PIN(GTSR_GPIOC, GTSR_GPIO_PIN_11),  /**< UART4, RX Pin C11 Select */
    UART5_D2 = GPIO_PACK_PORT_PIN(GTSR_GPIOD, GTSR_GPIO_PIN_2),    /**< UART5, RX Pin D2 Select */
} gtsr_uart_rx_pin_t;

typedef enum {
    GTSR_USART1, /**< USART1 Selected */
    GTSR_USART2, /**< USART2 Selected */
    GTSR_USART3, /**< USART3 Selected */
    GTSR_UART4,  /**< UART4 Selected */
    GTSR_UART5,  /**< UART5 Selected */
    GTSR_LPUART1 /**< LPUART1 Sleected */
} gtsr_uart_modules_t;

typedef enum {
    GTSR_UART_WORDLENGTH_8B = 0x0000,       /**< 8-bit Character Length: M[1:0] = '00' */
    GTSR_UART_WORDLENGTH_7B = USART_CR1_M1, /**< 7-bit Character Length: M[1:0] = '10' */
    GTSR_UART_WORDLENGTH_9B = USART_CR1_M0  /**< 9-bit Character Length: M[1:0] = '01' */
} gtsr_uart_wordlength_t;

typedef enum {
    GTSR_UART_FIFOMODE_DISABLE = 0x0000,         /**< UART FIFO Mode Disabled */
    GTSR_UART_FIFOMODE_ENABLE = USART_CR1_FIFOEN /**< UART FIFO Mode Enabled */
} gtsr_uart_fifomode_t;

typedef enum {
    GTSR_UART_OVERSAMPLING_16 = 0x0000,         /**< Baud Rate Oversampling by 16 */
    GTSR_UART_OVERSAMPLING_8 = USART_CR1_OVER8, /**< Baud Rate Oversampling by 8 */
} gtsr_uart_oversamplingmode_t;

typedef enum {
    GTSR_UART_NOPARITY = 0x0000,           /**< No Parity Bit in Data Packet */
    GTSR_UART_PARITY_EVEN = USART_CR1_PCE, /**< Even Parity bit included in Data Packet */
    GTSR_UART_PARITY_ODD =
        (USART_CR1_PCE | USART_CR1_PS)     /**< ODD Parity bit included in Data Packet */
} gtsr_uart_paritycontrol_t;

typedef enum {
    GTSR_UART_TXRX_NOSWAP = 0x0000,      /**< Default Configuratin (No swap of TX/RX Pins) */
    GTSR_UART_TXRX_SWAP = USART_CR2_SWAP /**< Enable to swap TX & RX Pins */
} gtsr_uart_txrx_swap_t;

typedef enum {
    GTSR_UART_STOPBITS_0P5 =
        USART_CR2_STOP_0,          /**< Configures the USART Data Packet to have 0.5 Stop Bit */
    GTSR_UART_STOPBITS_1 = 0x0000, /**< Configures the USART Data Packet to have 1 Stop Bit */
    GTSR_UART_STOPBITS_1P5 =
        (USART_CR2_STOP_0 |
         USART_CR2_STOP_1), /**< Configures the USART Data Packet to have 1.5 Stop Bits */
    GTSR_UART_STOPBITS_2 =
        USART_CR2_STOP_1    /**< Configures the USART Data Packet to have 2 Stop Bits */
} gtsr_uart_stopbits_t;

typedef enum {
    GTSR_UART_ASYNC = 0x0000,        /**< Asynchronous UART Modules  */
    GTSR_UART_SYNC = USART_CR2_CLKEN /**< Synchronous USART Modules  */
} gtsr_uart_mode;

typedef struct {
    gtsr_uart_modules_t module;                    /**< USART Module */
    gtsr_uart_tx_pin_t tx_pin;                     /**< USART Tramsmit Pin */
    gtsr_uart_rx_pin_t rx_pin;                     /**< USART Recieve Pin */
    gtsr_uart_mode mode;                           /**< USART Clock Type */
    gtsr_uart_wordlength_t wordlength;             /**< USART Wordlength */
    gtsr_uart_fifomode_t fifomode;                 /**< USART FIFO Mode Enable */
    gtsr_uart_oversamplingmode_t oversamplingmode; /**< USART Oversampling Mode */
    gtsr_uart_txrx_swap_t txrx_swap;               /**< USART Swap TX and RX Pins */
    gtsr_uart_paritycontrol_t paritybit;           /**< USART Parity Bit Enable */
    gtsr_uart_stopbits_t stopbits;                 /**< USART Stop Bit Configuration */
    uint32_t baudRate;                             /**< USART Baud Rate */
    uart_callback_handler_t callback;              /**< USART RX Callback */
    void *args;                                    /**< USART RX Callback Arguments */
} gtsr_uart_init_t;

typedef struct {
    USART_TypeDef *base;               /**< USART Base for Register Access */
    gtsr_uart_wordlength_t wordlength; /**< USART Wordlength */
    gtsr_uart_fifomode_t fifomode;     /**< USART FIFO Mode Enable */
    uart_callback_handler_t callback;  /**< USART RX Callback */
    void *args;                        /**< USART RX Callback Arguments */
} gtsr_uart_t;

/**
 * @brief Initializes USART
 * @param[in] huart USART Configuration Object
 * @param[in] uart_handle USART Object Handle
 * @return GTSR_INVALID_ARG_ERROR if Null Input, GTSR_OK if Valid Input
 */
gtsr_err_t gtsr_uart_init(gtsr_uart_init_t *uart_config, gtsr_uart_t *uart_handle);

/**
 * @brief Writes data over USART.
 * @param[in] huart USART Object
 * @param[in] data Data to write over USART
 * @param[in] size Size of data written
 * @return GTSR_INVALID_ARG_ERROR if Null Input, GTSR_OK if Write Successful
 */
gtsr_err_t gtsr_uart_write(gtsr_uart_t *uart_handle, const void *data, uint32_t size);

/**
 * @brief Reads RX USART Line (7 or 8 Bit)
 * @param[in] huart USART Configuration Object
 * @param[in] buffer 1 Byte buffer to store data
 * @return GTSR_OK if Read Successful, GTSR_UART_NODATA_ERR if No Data to Read, GTSR_UART_PARITY_ERR
 * if Parity Read Error, GTSR_UART_FRAMING_ERR if De-Sync, GTSR_UART_NOISE_ERR if Noise Detected on
 * Frame, Excessive Noise, or Break Character
 */
gtsr_uart_err_t uart_read_8(gtsr_uart_t *uart_handle, uint8_t *buffer);

/**
 * @brief Handler for USART RX Interrupt
 * @param[in] uart USART Handle
 */
void gtsr_uart_rx_handler(gtsr_uart_t *uart);

#endif