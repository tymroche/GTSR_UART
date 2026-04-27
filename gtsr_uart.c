#include "gtsr_uart.h"
#include "gtsr_clock.h"
#include "gtsr_debug.h"
#include "gtsr_gpio.h"
#include "printf/printf.h"
#include "stm32g4xx.h"
#include <stdarg.h>
#include <stdint.h>
#include <sys/cdefs.h>
/** @brief Milliseconds in 1 second */
#define MILLIS                 1000

// UART Alternate Function Mappings
// UART Alternate Function Mappings
#define GTSR_GPIO_AF7_USART1   ((uint8_t)0x07) /* USART1 Alternate Function mapping (AF7) */
#define GTSR_GPIO_AF7_USART2   ((uint8_t)0x07) /* USART2 Alternate Function mapping (AF7) */
#define GTSR_GPIO_AF7_USART3   ((uint8_t)0x07) /* USART3 Alternate Function mapping (AF7) */
#define GTSR_GPIO_AF5_UART4    ((uint8_t)0x05) /* UART4 Alternate Function mapping (AF5) */
#define GTSR_GPIO_AF5_UART5    ((uint8_t)0x05) /* UART5 Alternate Function mapping (AF5) */
#define GTSR_GPIO_AF8_LPUART1  ((uint8_t)0x08) /* LPUART1 Alternate Function mapping (AF8)*/
#define GTSR_GPIO_AF12_LPUART1 ((uint8_t)0x0C) /* LPUART1 Alternate Function mapping (AF12) */

#define NUM_UART_MODULES       6

gtsr_uart_t *uart_objs[NUM_UART_MODULES] = {NULL};

/**
 * @brief Bounds checking function for uart_init
 * @param[in] huart USART Config. Object to check bounds of
 * @return GTSR_INVALID_ARG_ERROR if Null Input, GTSR_NOT_SUPPORTED_ERROR if feature not yet
 * supported, GTSR_OK if Valid Input
 */
gtsr_err_t uart_bounds_check(const gtsr_uart_init_t *uart_config);

gtsr_err_t gtsr_uart_init(gtsr_uart_init_t *uart_config, gtsr_uart_t *uart_handle) {

    gtsr_err_t returnVal = uart_bounds_check(uart_config);
    if (returnVal != GTSR_OK) {
        return returnVal;
    }

    // GPIO TX Config
    gtsr_gpio_init_t tx_init = {
        .type = GTSR_GPIO_ALTERNATE_FUNCTION,
        .pull = PULLUP,
        .switching_speed = GPIO_HIGH_SPEED,
        .output_type = PUSH_PULL,
    };

    // GPIO RX Config
    gtsr_gpio_init_t rx_init = {
        .type = GTSR_GPIO_ALTERNATE_FUNCTION,
        .pull = PULLUP,
        .switching_speed = GPIO_HIGH_SPEED,
        .output_type = PUSH_PULL,
    };

    // Enable Interrupts,,Select alternate functions, Set module base, Enable UART Clk
    switch (uart_config->module) {
        case (GTSR_USART1):
            NVIC_EnableIRQ(USART1_IRQn);
            SET_BIT(RCC->APB2ENR, RCC_APB2ENR_USART1EN);
            tx_init.alternate_function = GTSR_GPIO_AF7_USART1;
            rx_init.alternate_function = GTSR_GPIO_AF7_USART1;
            uart_handle->base = USART1;
            uart_config->mode = GTSR_UART_SYNC;
            uart_objs[0] = uart_handle;
            break;
        case (GTSR_USART2):
            NVIC_EnableIRQ(USART2_IRQn);
            SET_BIT(RCC->APB1ENR1, RCC_APB1ENR1_USART2EN);
            tx_init.alternate_function = GTSR_GPIO_AF7_USART2;
            rx_init.alternate_function = GTSR_GPIO_AF7_USART2;
            uart_handle->base = USART2;
            uart_config->mode = GTSR_UART_SYNC;
            uart_objs[1] = uart_handle;
            break;
        case (GTSR_USART3):
            NVIC_EnableIRQ(USART3_IRQn);
            SET_BIT(RCC->APB1ENR1, RCC_APB1ENR1_USART3EN);
            tx_init.alternate_function = GTSR_GPIO_AF7_USART3;
            rx_init.alternate_function = GTSR_GPIO_AF7_USART3;
            uart_handle->base = USART3;
            uart_config->mode = GTSR_UART_SYNC;
            uart_objs[2] = uart_handle;
            break;
        case (GTSR_UART4):
            NVIC_EnableIRQ(UART4_IRQn);
            SET_BIT(RCC->APB1ENR1, RCC_APB1ENR1_UART4EN);
            tx_init.alternate_function = GTSR_GPIO_AF5_UART4;
            rx_init.alternate_function = GTSR_GPIO_AF5_UART4;
            uart_handle->base = UART4;
            uart_config->mode = GTSR_UART_ASYNC;
            uart_objs[3] = uart_handle;
            break;
        case (GTSR_UART5):
            NVIC_EnableIRQ(UART5_IRQn);
            SET_BIT(RCC->APB1ENR1, RCC_APB1ENR1_UART5EN);
            tx_init.alternate_function = GTSR_GPIO_AF5_UART5;
            rx_init.alternate_function = GTSR_GPIO_AF5_UART5;
            uart_handle->base = UART5;
            uart_config->mode = GTSR_UART_ASYNC;
            uart_objs[4] = uart_handle;
            break;
        case (GTSR_LPUART1):
            NVIC_EnableIRQ(LPUART1_IRQn);
            SET_BIT(RCC->APB1ENR2, RCC_APB1ENR2_LPUART1EN);
            tx_init.alternate_function = GTSR_GPIO_AF8_LPUART1;
            rx_init.alternate_function = GTSR_GPIO_AF8_LPUART1;
            uart_handle->base = LPUART1;
            uart_config->mode = GTSR_UART_ASYNC;
            uart_objs[5] = uart_handle;
            break;
        default:
            ASSERT_UNREACHABLE();
    }

    // Set GPIO TX pin
    tx_init.base_port = gpio_port_arr[GPIO_UNPACK_PORT_IDX(uart_config->tx_pin)];
    tx_init.pin = (gtsr_gpio_pin_t)GPIO_UNPACK_PIN(uart_config->tx_pin);
    gpio_pin_init(&tx_init);

    // Set GPIO RX Pin
    rx_init.base_port = gpio_port_arr[GPIO_UNPACK_PORT_IDX(uart_config->rx_pin)];
    rx_init.pin = (gtsr_gpio_pin_t)GPIO_UNPACK_PIN(uart_config->rx_pin);
    gpio_pin_init(&rx_init);

    // Copy Values to Handler
    uart_handle->args = uart_config->args;
    uart_handle->fifomode = uart_config->fifomode;
    uart_handle->wordlength = uart_config->wordlength;
    uart_handle->callback = uart_config->callback;
    uart_handle->args = uart_config->args;

    // ~~~~ CONFIG REGISTERS ~~~~
    CLEAR_REG(uart_handle->base->CR1);
    CLEAR_REG(uart_handle->base->CR2);
    CLEAR_REG(uart_handle->base->CR3);

    // ~~~~ CR1 ~~~~
    // Sets FIFO mode, Word Length, Parity Bit, RX & TX Enable, Oversampling Mode
    SET_BIT(uart_handle->base->CR1, (uart_config->fifomode | uart_config->wordlength |
                                     uart_config->paritybit | uart_config->oversamplingmode |
                                     USART_CR1_RXNEIE_RXFNEIE | USART_CR1_RE | USART_CR1_TE));

    // ~~~~ CR2 ~~~~
    // Sets TX/RX Swap, Num of Stop Bits, Sync / Asynch mode
    SET_BIT(uart_handle->base->CR2,
            uart_config->txrx_swap | uart_config->stopbits | uart_config->mode);

    // ~~~~ SET BAUD RATE ~~~~
    // Note: Possibly Use Low Power Source Clock so hardware can run on LPUART1
    if (uart_config->module == GTSR_LPUART1) {
        WRITE_REG(uart_handle->base->BRR, ((256 * get_APB1_clock_speed()) / uart_config->baudRate));
    } else {
        if (uart_config->module == GTSR_USART1) {
            WRITE_REG(uart_handle->base->BRR, ((get_APB2_clock_speed()) / uart_config->baudRate));
        } else {
            WRITE_REG(uart_handle->base->BRR, ((get_APB1_clock_speed()) / uart_config->baudRate));
        }
    }

    // ~~~~ ENABLE UART ~~~~
    SET_BIT(uart_handle->base->CR1, USART_CR1_RE | USART_CR1_TE);
    SET_BIT(uart_handle->base->CR1, USART_CR1_UE);
    while (!(uart_handle->base->ISR & USART_ISR_TC))
        ;

    return GTSR_OK;
}

gtsr_err_t gtsr_uart_write(gtsr_uart_t *uart_handle, const void *data, uint32_t size) {
    if ((uart_handle == NULL) || data == NULL) {
        return GTSR_INVALID_ARG_ERROR;
    }

    const uint8_t *bytes = (const uint8_t *)data;

    for (uint32_t i = 0; i < size; i++) {
        while (!READ_BIT(uart_handle->base->ISR, USART_ISR_TXE_TXFNF))
            ;
        WRITE_REG(uart_handle->base->TDR, bytes[i]);
    }
    while (!(uart_handle->base->ISR & USART_ISR_TC))
        ;
    return GTSR_OK;
}

gtsr_uart_err_t uart_read_8(gtsr_uart_t *uart_handle, uint8_t *buffer) {
    GTSR_LOGV("Reading...");
    if ((uart_handle == NULL) || buffer == NULL) {
        return GTSR_UART_INVALID_ARG_ERR;
    }

    uint32_t status = uart_handle->base->ISR;

    // Check for Errors
    if (!READ_BIT(status, USART_ISR_RXNE_RXFNE)) {
        return GTSR_UART_NODATA_ERR;
    }
    if (READ_BIT(status, USART_ISR_PE | USART_ISR_FE | USART_ISR_NE | USART_ISR_ORE)) {
        if (READ_BIT(status, USART_ISR_PE)) {
            SET_BIT(uart_handle->base->ICR, USART_ICR_PECF);
            return GTSR_UART_PARITY_ERR;
        }
        if (READ_BIT(status, USART_ISR_FE)) {
            SET_BIT(uart_handle->base->ICR, USART_ICR_FECF);
            return GTSR_UART_FRAMING_ERR;
        }
        if (READ_BIT(status, USART_ISR_NE)) {
            SET_BIT(uart_handle->base->ICR, USART_ICR_NECF);
            return GTSR_UART_NOISE_ERR;
        }
    }

    // Copy data into Buffer
    *buffer = (uint8_t)READ_BIT(uart_handle->base->RDR, 0xFF);

    // Check if still Data to Read
    if (READ_BIT(uart_handle->base->ISR, USART_ISR_RXNE_RXFNE)) {
        return GTSR_UART_MOREDATA;
    }

    return GTSR_UART_OK;
}

void gtsr_uart_rx_handler(gtsr_uart_t *uart) {
    if ((uart == NULL) ||
        (uart->callback == NULL) | !READ_BIT(uart->base->ISR, USART_ISR_RXNE_RXFNE)) {
        return;
    }
    uint8_t data = 0;

    gtsr_uart_err_t status = uart_read_8(uart, &data);
    if (status == GTSR_UART_OK || status == GTSR_UART_MOREDATA) {
        uart->callback(data, uart->args);
    }
}

void USART1_IRQHandler(void) { gtsr_uart_rx_handler(uart_objs[0]); }
void USART2_IRQHandler(void) { gtsr_uart_rx_handler(uart_objs[1]); }
void USART3_IRQHandler(void) { gtsr_uart_rx_handler(uart_objs[2]); }
void UART4_IRQHandler(void) { gtsr_uart_rx_handler(uart_objs[3]); }
void UART5_IRQHandler(void) { gtsr_uart_rx_handler(uart_objs[4]); }
void LPUART1_IRQHandler(void) { gtsr_uart_rx_handler(uart_objs[5]); }

gtsr_err_t uart_bounds_check(const gtsr_uart_init_t *uart_config) {
    if (!uart_config) {
        return GTSR_INVALID_ARG_ERROR;
    }

    // Check module
    if (uart_config->module != GTSR_USART1 && uart_config->module != GTSR_USART2 &&
        uart_config->module != GTSR_USART3 && uart_config->module != GTSR_UART4 &&
        uart_config->module != GTSR_UART5 && uart_config->module != GTSR_LPUART1) {
        return GTSR_INVALID_ARG_ERROR;
    }

    // Check TX pin
    if (uart_config->tx_pin != LPUART1_C1 && uart_config->tx_pin != LPUART1_A2 &&
        uart_config->tx_pin != LPUART1_B11 && uart_config->tx_pin != LPUART1_G7 &&
        uart_config->tx_pin != USART1_C4 && uart_config->tx_pin != USART1_A9 &&
        uart_config->tx_pin != USART1_G9 && uart_config->tx_pin != USART1_B6 &&
        uart_config->tx_pin != USART1_E0 && uart_config->tx_pin != USART2_A2 &&
        uart_config->tx_pin != USART2_A14 && uart_config->tx_pin != USART2_D5 &&
        uart_config->tx_pin != USART2_B3 && uart_config->tx_pin != USART3_B10 &&
        uart_config->tx_pin != USART3_D8 && uart_config->tx_pin != USART3_C10 &&
        uart_config->tx_pin != USART3_B9 && uart_config->tx_pin != UART4_C10 &&
        uart_config->tx_pin != UART5_C12) {
        return GTSR_INVALID_ARG_ERROR;
    }

    // Check RX pin
    if (uart_config->rx_pin != LPUART1_C0 && uart_config->rx_pin != LPUART1_A3 &&
        uart_config->rx_pin != LPUART1_B10 && uart_config->rx_pin != LPUART1_G8 &&
        uart_config->rx_pin != USART1_C5 && uart_config->rx_pin != USART1_A10 &&
        uart_config->rx_pin != USART1_B7 && uart_config->rx_pin != USART1_E1 &&
        uart_config->rx_pin != USART2_A3 && uart_config->rx_pin != USART2_A15 &&
        uart_config->rx_pin != USART2_D6 && uart_config->rx_pin != USART2_B4 &&
        uart_config->rx_pin != USART3_E15 && uart_config->rx_pin != USART3_B11 &&
        uart_config->rx_pin != USART3_D9 && uart_config->rx_pin != USART3_C11 &&
        uart_config->rx_pin != UART4_C11 && uart_config->rx_pin != UART5_D2) {
        return GTSR_INVALID_ARG_ERROR;
    }
    // Check word length
    if (uart_config->wordlength != GTSR_UART_WORDLENGTH_8B &&
        uart_config->wordlength != GTSR_UART_WORDLENGTH_7B) {
        return GTSR_INVALID_ARG_ERROR;
    }

    // Check FIFO mode
    if (uart_config->fifomode != GTSR_UART_FIFOMODE_DISABLE &&
        uart_config->fifomode != GTSR_UART_FIFOMODE_ENABLE) {
        return GTSR_INVALID_ARG_ERROR;
    }

    // Check oversampling mode
    if (uart_config->oversamplingmode != GTSR_UART_OVERSAMPLING_16 &&
        uart_config->oversamplingmode != GTSR_UART_OVERSAMPLING_8) {
        return GTSR_INVALID_ARG_ERROR;
    }

    // Check TX/RX swap
    if (uart_config->txrx_swap != GTSR_UART_TXRX_NOSWAP &&
        uart_config->txrx_swap != GTSR_UART_TXRX_SWAP) {
        return GTSR_INVALID_ARG_ERROR;
    }

    // Check parity
    if (uart_config->paritybit != GTSR_UART_NOPARITY &&
        uart_config->paritybit != GTSR_UART_PARITY_EVEN &&
        uart_config->paritybit != GTSR_UART_PARITY_ODD) {
        return GTSR_INVALID_ARG_ERROR;
    }

    // Check stop bits
    if (uart_config->stopbits != GTSR_UART_STOPBITS_0P5 &&
        uart_config->stopbits != GTSR_UART_STOPBITS_1 &&
        uart_config->stopbits != GTSR_UART_STOPBITS_1P5 &&
        uart_config->stopbits != GTSR_UART_STOPBITS_2) {
        return GTSR_INVALID_ARG_ERROR;
    }

    // Check baud rate
    if (uart_config->baudRate == 0) {
        return GTSR_INVALID_ARG_ERROR;
    }

    // Check for Unsupported Function
    if (uart_config->wordlength == GTSR_UART_WORDLENGTH_9B) {
        return GTSR_NOT_SUPPORTED_ERROR;
    }

    return GTSR_OK;
}