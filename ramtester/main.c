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

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "bankcounting.h"
#include "constants.h"
#include "memory.h"
#include "ramtest.h"
#include "terminal.h"

#define PROBE_ADDRESS(page) (HIGHMEM_START + (uint16_t)(page) * 0x1000u)
#define HIGH_RAM_PAGES 4

static const uint8_t patterns[] = {0x55, 0xAA, 0x00, 0xFF};
static uint8_t completed, failed, skipped;

static void report_result(uint8_t check, uint8_t status, uint16_t bad_banks) {
    terminal_result(check, status, bad_banks);
    if (status == CHECK_FAILED)
        ++failed;
    if (status == CHECK_SKIPPED)
        ++skipped;
    terminal_progress(++completed, failed ? COL_RED : COL_CYAN);
}

/* The other pages are cleared so a mirrored address cannot pass the probe. */
static uint8_t probe_high_ram(void) {
    char message[36];
    uint8_t found = 0;
    for (uint8_t page = 0; page < HIGH_RAM_PAGES; ++page) {
        uint16_t address = PROBE_ADDRESS(page);
        volatile uint8_t *probe = (volatile uint8_t *)&memory[address];
        sprintf(message, "Probing %04Xh  (%u/%u)", address, page + 1u, HIGH_RAM_PAGES);
        terminal_activity(message, page + 1u, HIGH_RAM_PAGES);
        *probe = 0x55;
        for (uint8_t other = 0; other < HIGH_RAM_PAGES; ++other) {
            if (page != other)
                *(volatile uint8_t *)&memory[PROBE_ADDRESS(other)] = 0;
        }
        if (*probe == 0x55)
            ++found;
    }
    return found;
}

static void show_candidate(uint16_t candidate) {
    if (candidate & 3)
        return;

    char message[36];
    sprintf(message, "Probe bank %02Xh / %u found", candidate, candidate);
    terminal_activity(message, candidate / 4, 0);
}

static void bank_activity(const char *phase, uint16_t bank, uint16_t total) {
    char message[36];
    sprintf(message, "%s bank %02Xh  (%u/%u)", phase, bank, bank + 1u, total);
    terminal_activity(message, bank + 1u, total);
}

static void check_bank_register(uint16_t banks) {
    char message[36];
    uint8_t status = CHECK_PASSED;
    terminal_result(CHECK_REGISTER, CHECK_RUNNING, 0);
    for (uint16_t bank = 0; bank < banks; ++bank) {
        if (!(bank & 15) || bank + 1 == banks)
            bank_activity("Register", bank, banks);
        set_bank((uint8_t)bank);
        uint8_t actual = read_bank();
        if (actual != bank && status == CHECK_PASSED) {
            if (!failed) {
                sprintf(message, "Register %02Xh returned %02Xh", (unsigned)bank, (unsigned)actual);
                terminal_note(message);
            }
            status = CHECK_FAILED;
        }
    }
    set_bank(0);
    report_result(CHECK_REGISTER, status, 0);
}

static void fixed_activity(const char *name, const char *phase, uint8_t pattern, uint8_t step) {
    char message[36];
    sprintf(message, "%s  %s %02Xh  %u/%u", name, phase, (unsigned)patterns[pattern],
            pattern + 1u, (unsigned)sizeof(patterns));
    terminal_activity(message, pattern * 2 + step + 1, sizeof(patterns) * 2);
}

static void check_fixed_ram(uint8_t check, uint16_t address, uint16_t length, const char *name) {
    uint8_t status = CHECK_PASSED;
    char *start = &memory[address];
    char message[36];

    terminal_result(check, CHECK_RUNNING, 0);
    for (uint8_t i = 0; i < sizeof(patterns); ++i) {
        fixed_activity(name, "Write", i, 0);
        memset(start, patterns[i], length);
        fixed_activity(name, "Read", i, 1);
        uint16_t errors = count_ram_bytes(start, patterns[i], length);
        if (errors && status == CHECK_PASSED) {
            if (!failed) {
                sprintf(message, "%04Xh / %02Xh: %u bad byte%s", address, (unsigned)patterns[i],
                        errors, errors == 1 ? "" : "s");
                terminal_note(message);
            }
            status = CHECK_FAILED;
        }
    }
    report_result(check, status, 0);
}

static uint8_t pattern_for_bank(uint8_t check, uint8_t bank) {
    if (check == CHECK_RETENTION)
        return tag_byte(0, bank);
    return patterns[check - CHECK_PATTERN_55];
}

/* Write all banks before reading any back, so aliases can corrupt earlier data. */
static void check_banked_ram(uint8_t check, uint16_t banks) {
    char *window = &memory[BANKMEM_START];
    uint16_t bad_banks = 0;
    char message[36];

    terminal_result(check, CHECK_RUNNING, 0);
    for (uint16_t bank = 0; bank < banks; ++bank) {
        if (!(bank & 3) || bank + 1 == banks)
            bank_activity("Writing", bank, banks);
        set_bank((uint8_t)bank);
        memset(window, pattern_for_bank(check, (uint8_t)bank), BANK_BYTES);
    }

    for (uint16_t bank = 0; bank < banks; ++bank) {
        bank_activity("Reading", bank, banks);
        set_bank((uint8_t)bank);
        uint16_t errors = count_ram_bytes(window, pattern_for_bank(check, (uint8_t)bank), BANK_BYTES);
        if (errors) {
            if (!failed && !bad_banks) {
                sprintf(message, "Bank %02Xh: %u bad byte%s", bank, errors, errors == 1 ? "" : "s");
                terminal_note(message);
            }
            ++bad_banks;
        }
    }
    report_result(check, bad_banks ? CHECK_FAILED : CHECK_PASSED, bad_banks);
}

static void check_expansion(uint8_t pages) {
    uint16_t banks = count_banks(show_candidate);
    uint16_t kib = (uint16_t)pages * 4 + banks * 8;
    /* The 1056 and 2080 KiB boards have a second fixed window at port 95h. */
    if (banks == 128 || banks == 256)
        kib += 16;
    terminal_expansion(banks, kib);

    if (banks)
        check_bank_register(banks);
    else
        report_result(CHECK_REGISTER, CHECK_SKIPPED, 0);

    check_fixed_ram(CHECK_BASE_RAM, LOWMEM, STACK - LOWMEM, "Base RAM");
    check_fixed_ram(CHECK_FIXED_RAM, HIGHMEM_START, HIGHMEM_STOP - HIGHMEM_START + 1, "Fixed RAM");

    for (uint8_t check = CHECK_RETENTION; check < CHECK_COUNT; ++check) {
        if (banks)
            check_banked_ram(check, banks);
        else
            report_result(check, CHECK_SKIPPED, 0);
    }
}

int main(void) {
    uint8_t pages;
    set_bank(0);
    terminal_init();
    terminal_result(CHECK_HIGH_PROBE, CHECK_RUNNING, 0);
    pages = probe_high_ram();

    if (!pages) {
        terminal_expansion(0, 0);
        report_result(CHECK_HIGH_PROBE, CHECK_ABSENT, 0);
        for (uint8_t check = CHECK_REGISTER; check < CHECK_COUNT; ++check)
            report_result(check, CHECK_SKIPPED, 0);
    } else {
        if (pages != HIGH_RAM_PAGES) {
            char message[36];
            sprintf(message, "High RAM probe: %u of 4 pages", (unsigned)pages);
            terminal_note(message);
        }
        report_result(CHECK_HIGH_PROBE, pages == HIGH_RAM_PAGES ? CHECK_PASSED : CHECK_FAILED, 0);
        check_expansion(pages);
    }

    set_bank(0);
    uint8_t passed = pages ? completed - failed - skipped : 0;
    terminal_finish(passed, failed, skipped, pages);
    for (;;) {}
}
