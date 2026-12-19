/**************************************************************************
 *                                                                        *
 *   Author: Ivo Filot <ivo@ivofilot.nl>                                  *
 *                                                                        *
 *   P2000T-RAMTESTER is free software:                                   *
 *   you can redistribute it and/or modify it under the terms of the      *
 *   GNU General Public License as published by the Free Software         *
 *   Foundation, either version 3 of the License, or (at your option)     *
 *   any later version.                                                   *
 *                                                                        *
 *   P2000T-RAMTESTER software is distributed in the hope that it will    *
 *   be useful, but WITHOUT ANY WARRANTY; without even the implied        *
 *   warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.     *
 *   See the GNU General Public License for more details.                 *
 *                                                                        *
 *   You should have received a copy of the GNU General Public License    *
 *   along with this program.  If not, see http://www.gnu.org/licenses/.  *
 *                                                                        *
 **************************************************************************/

#include <z80.h>

#include "bankcounting.h"
#include "memory.h"

#define BANK_REGISTER 0x94
#define MAX_SELECTORS 256

static const uint16_t sentinels[] = {BANKMEM_START, BANKMEM_START + 0x1000};

void set_bank(uint8_t bank) {
    z80_outp(BANK_REGISTER, bank);
}

uint8_t read_bank(void) {
    return z80_inp(BANK_REGISTER);
}

/* The odd multiplier gives each of the 256 byte indices a unique value. */
uint8_t tag_byte(uint8_t selector, uint8_t index) {
    return (uint8_t)((0x5Au + 0x13u * index) ^ selector);
}

static void write_signature(uint8_t selector) {
    for (uint8_t i = 0; i < sizeof(sentinels) / sizeof(*sentinels); ++i) {
        volatile uint8_t *window = (volatile uint8_t *)sentinels[i];
        uint8_t tag = tag_byte(selector, i);
        window[0] = tag;
        window[1] = (uint8_t)~tag;
    }
}

static uint8_t verify_signature(uint8_t selector) {
    for (uint8_t i = 0; i < sizeof(sentinels) / sizeof(*sentinels); ++i) {
        const volatile uint8_t *window = (const volatile uint8_t *)sentinels[i];
        uint8_t tag = tag_byte(selector, i);
        if (window[0] != tag || window[1] != (uint8_t)~tag)
            return 0;
    }
    return 1;
}

static void clear_shadow_tags(uint8_t selector) {
    for (uint8_t i = 0; i < sizeof(sentinels) / sizeof(*sentinels); ++i) {
        uint16_t offset = sentinels[i] - BANKMEM_START;
        uint8_t marker = (uint8_t)~tag_byte(selector, i);
        *(volatile uint8_t *)(0xA000 + offset) = marker;
        *(volatile uint8_t *)(0xC000 + offset) = marker;
    }
}

static uint8_t shadows_fixed_ram(uint8_t selector) {
    for (uint8_t i = 0; i < sizeof(sentinels) / sizeof(*sentinels); ++i) {
        uint16_t offset = sentinels[i] - BANKMEM_START;
        const volatile uint8_t *a = (const volatile uint8_t *)(0xA000 + offset);
        const volatile uint8_t *c = (const volatile uint8_t *)(0xC000 + offset);
        uint8_t tag = tag_byte(selector, i);
        uint8_t complement = (uint8_t)~tag;
        if ((a[0] == tag && a[1] == complement) || (c[0] == tag && c[1] == complement))
            return 1;
    }
    return 0;
}

/* Supported boards number distinct banks consecutively from selector zero. */
uint16_t count_banks(void (*show_candidate)(uint16_t)) {
    uint16_t candidate, previous;
    set_bank(0);

    for (candidate = 0; candidate < MAX_SELECTORS; ++candidate) {
        show_candidate(candidate);
        clear_shadow_tags((uint8_t)candidate);
        set_bank((uint8_t)candidate);
        write_signature((uint8_t)candidate);
        if (!verify_signature((uint8_t)candidate) || shadows_fixed_ram((uint8_t)candidate))
            break;

        for (previous = 0; previous < candidate; ++previous) {
            set_bank((uint8_t)previous);
            if (!verify_signature((uint8_t)previous)) {
                write_signature((uint8_t)previous);
                break;
            }
        }
        if (previous != candidate)
            break;
    }

    set_bank(0);
    return candidate;
}
