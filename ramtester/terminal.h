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

#ifndef RAMTESTER_TERMINAL_H
#define RAMTESTER_TERMINAL_H

#include <stdint.h>

enum check {
    CHECK_HIGH_PROBE,
    CHECK_REGISTER,
    CHECK_BASE_RAM,
    CHECK_FIXED_RAM,
    CHECK_RETENTION,
    CHECK_PATTERN_55,
    CHECK_PATTERN_AA,
    CHECK_PATTERN_00,
    CHECK_PATTERN_FF,
    CHECK_COUNT
};

enum check_status {
    CHECK_WAITING,
    CHECK_RUNNING,
    CHECK_PASSED,
    CHECK_FAILED,
    CHECK_SKIPPED,
    CHECK_ABSENT
};

void terminal_init(void);
void terminal_expansion(uint16_t banks, uint16_t kib);
void terminal_result(uint8_t check, uint8_t status, uint16_t bad_banks);
void terminal_activity(const char *text, uint16_t position, uint16_t total);
void terminal_note(const char *text);
void terminal_progress(uint8_t completed, uint8_t color);
void terminal_finish(uint8_t passed, uint8_t failed, uint8_t skipped, uint8_t expansion);

#endif
