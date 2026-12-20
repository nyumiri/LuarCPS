/*
 * CPS Kernel - Early UART Serial Implementation - i386
 * 
 * Copyright (c) 2026, CPS Kernel Contributors.
 * All rights reserved.
 * 
 * SPDX-License-Identifier: BSD-2-Clause
 * 
 * This software is licensed under the BSD 2-Clause License.
 * See the LICENSE file in the root directory for details.
 *
 */

#include <kern/sio.h>
#include <arch/io.h>

#include <cps/str.h>

/* Macros */

#define SERIAL_COM1             0x3F8
#define SERIAL_COM2             0x2F8

#define SERIAL_IER(port)        ((port) + 1)
#define SERIAL_IE_DISABLE       0x00

#define SERIAL_FCR(port)        ((port) + 2)
#define SERIAL_FC_FIFO_14c      (0x03 << 6)
#define SERIAL_FC_FIFO_RxTx     0x01
#define SERIAL_FC_RxReset       0x02
#define SERIAL_FC_TxReset       0x04

#define SERIAL_LCR(port)        ((port) + 3)
#define SERIAL_LC_DLAB          (1 << 7)
#define SERIAL_LC_WL_BYTE       0x03

#define SERIAL_MCR(port)        ((port) + 4)
#define SERIAL_MC_DTR           0x01
#define SERIAL_MC_RTS           0x02
#define SERIAL_MC_OUT1          0x04
#define SERIAL_MC_INT_ENABLE    0x08
#define SERIAL_MC_LOOPBACK      0x10

#define SERIAL_LSR(port)        ((port) + 5)
#define SERIAL_LS_DATA          0x01
#define SERIAL_LS_TH_EMPTY      0x20

/* Global Data */

static uint16_t port = 0;

/* Internal Functions */

static void uart_g_ier_set(uint16_t port, uint8_t flags) {
    cps_outb(SERIAL_IER(port), flags);
}

static void uart_g_fcr_set(uint16_t port, uint8_t flags) {
    cps_outb(SERIAL_FCR(port), flags);
}

static void uart_g_lcr_set(uint16_t port, uint8_t flags) {
    cps_outb(SERIAL_LCR(port), flags);
}

static void uart_g_mcr_set(uint16_t port, uint8_t flags) {
    cps_outb(SERIAL_MCR(port), flags);
}

static uint8_t uart_g_lsr_get(uint16_t port) {
    return cps_inb(SERIAL_LSR(port));
}

static void uart_g_dlatch_set(uint16_t port, uint16_t value) {
    uint8_t valueL = value & 0xFF;
    uint8_t valueH = (value >> 8) & 0xFF;

    cps_outb(port, valueL);
    cps_outb(port + 1, valueH);
}

static int uart_init(uint16_t port) {
    uart_g_ier_set(port, SERIAL_IE_DISABLE);
    uart_g_lcr_set(port, SERIAL_LC_DLAB);
    uart_g_dlatch_set(port, 0x03);

    uart_g_lcr_set(port, SERIAL_LC_WL_BYTE);
    uart_g_fcr_set(port, 
        SERIAL_FC_FIFO_RxTx |
        SERIAL_FC_RxReset   |
        SERIAL_FC_TxReset   |
        SERIAL_FC_FIFO_14c
    );

    uart_g_mcr_set(port, SERIAL_MC_LOOPBACK);
    cps_outb(port, 0xAE);
    if (cps_inb(port) != 0xAE) return -1;

    uart_g_mcr_set(port, SERIAL_MC_RTS | SERIAL_MC_DTR);
    return 0;
}

/* HAL Interface */

int cps_early_serial_init(void) {
    uint16_t current = SERIAL_COM1;
    if (uart_init(current) == 0) { port = current; return 0; }

    current = SERIAL_COM2;
    if (uart_init(current) == 0) { port = current; return 0; }

    return -1;
}

SSIZE cps_early_serial_write(const uint8_t *buf, size_t len) {
    if (!port) return -1;

    size_t count = 0;

    for (const uint8_t *i = buf; i < buf + len; i++) {
        size_t trys = 100000;
        while ((uart_g_lsr_get(port) & SERIAL_LS_TH_EMPTY) == 0) {
            trys--;
            if (!trys) return -1;
        }

        cps_outb(port, *i);
        count++;
    }

    return (SSIZE) count;
}

SSIZE cps_early_serial_putc(char c) {
    if (c == '\n') {
        if (cps_early_serial_write((const uint8_t *)"\r", 1) < 0) return -1;
    }
    return cps_early_serial_write((const uint8_t *)&c, 1);
}

SSIZE cps_early_serial_puts(const char *str) {
    if (!str) return -1;
    
    size_t len = 0;
    while (*str) {
        if (cps_early_serial_putc(*(str++)) < 0) return -1;
        len++;
    }

    return (SSIZE)len;
}