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

#include <stdio.h>
#include <string.h>

#include "config.h"
#include "constants.h"
#include "memory.h"
#include "terminal.h"

enum {
    SCREEN_COLUMNS = 40,
    SCREEN_ROWS = 24,
    SCREEN_STRIDE = 80,
    EXPANSION_ROW = 3,
    SYSTEM_HEADER = 5,
    BANK_HEADER = 11,
    PROGRESS_ROW = 18,
    ACTIVITY_ROW = 19,
    NOTE_ROW = 20,
    FOOTER_ROW = 22,
    RESULT_COLUMN = 30,
    METER_WIDTH = CHECK_COUNT * 3,
    ACTIVITY_METER_COLUMN = 31,
    ACTIVITY_METER_WIDTH = 6
};

static const struct {
    uint8_t row;
    const char *label;
} checks[CHECK_COUNT] = {
    {6, "High RAM probe   A000-DFFF"},
    {7, "Bank register    port 94h"},
    {8, "Base RAM         7000-9EFF"},
    {9, "Fixed RAM        A000-DFFF"},
    {12, "Bank retention   bank tags"},
    {13, "Checkerboard     55h"},
    {14, "Checkerboard     AAh"},
    {15, "Stuck-at         00h"},
    {16, "Stuck-at         FFh"}
};

static char *screen_row(uint8_t row) {
    return &vidmem[(uint16_t)row * SCREEN_STRIDE];
}

static void clear_row(uint8_t row) {
    memset(screen_row(row), ' ', SCREEN_COLUMNS);
}

/* Teletext attributes occupy cells, so text is copied without the C terminator. */
static void put_text(uint8_t row, uint8_t column, const char *text) {
    char *cell = screen_row(row) + column;
    while (column < SCREEN_COLUMNS && *text) {
        *cell++ = *text++;
        ++column;
    }
}

static void band(uint8_t row, uint8_t background) {
    char *line = screen_row(row);
    clear_row(row);
    line[0] = background;
    line[1] = TEXT_NEW_BACKGROUND;
    line[2] = COL_WHITE;
    line[SCREEN_COLUMNS - 1] = TEXT_BLACK_BACKGROUND;
}

void terminal_init(void) {
    memset(vidmem, ' ', SCREEN_ROWS * SCREEN_STRIDE);

    band(0, COL_BLUE);
    put_text(0, 3, "PHILIPS P2000T");
    put_text(0, 32, "v" RAMTEST_VERSION);

    screen_row(1)[1] = COL_CYAN;
    screen_row(1)[2] = TEXT_DOUBLE;
    put_text(1, 3, "RAM TESTER");

    screen_row(EXPANSION_ROW)[1] = COL_CYAN;
    put_text(EXPANSION_ROW, 3, "EXPANSION");
    put_text(EXPANSION_ROW, 15, "Detecting RAM...");
    screen_row(EXPANSION_ROW)[14] = COL_WHITE;

    band(SYSTEM_HEADER, COL_BLUE);
    put_text(SYSTEM_HEADER, 3, "SYSTEM CHECKS");
    put_text(SYSTEM_HEADER, RESULT_COLUMN, "RESULT");
    band(BANK_HEADER, COL_BLUE);
    put_text(BANK_HEADER, 3, "BANKED RAM");
    put_text(BANK_HEADER, RESULT_COLUMN, "RESULT");

    for (uint8_t i = 0; i < CHECK_COUNT; ++i) {
        put_text(checks[i].row, 3, checks[i].label);
        terminal_result(i, CHECK_WAITING, 0);
    }

    band(FOOTER_ROW, COL_BLUE);
    put_text(FOOTER_ROW, 3, "RUNNING");
    put_text(FOOTER_ROW, 15, "RAM contents overwritten");
    terminal_progress(0, COL_CYAN);
}

void terminal_expansion(uint16_t banks, uint16_t kib) {
    char description[26];
    if (kib == 0) {
        strcpy(description, "None detected");
    } else if (banks == 0) {
        sprintf(description, "%u KiB / unbanked", kib);
    } else {
        sprintf(description, "%u KiB / %u x 8 KiB", kib, banks);
    }
    memset(screen_row(EXPANSION_ROW) + 15, ' ', SCREEN_COLUMNS - 15);
    put_text(EXPANSION_ROW, 15, description);
}

void terminal_result(uint8_t check, uint8_t status, uint16_t bad_banks) {
    static const char *const labels[] = {"--", "RUN", "PASS", "FAIL", "SKIP", "NONE"};
    static const uint8_t colors[] = {COL_WHITE, COL_YELLOW, COL_GREEN, COL_RED,
                                    COL_WHITE, COL_YELLOW};
    char result[8];
    uint8_t row = checks[check].row;
    char *line = screen_row(row);

    memset(line + RESULT_COLUMN, ' ', SCREEN_COLUMNS - RESULT_COLUMN);
    line[RESULT_COLUMN - 1] = colors[status];
    if (status == CHECK_FAILED && bad_banks) {
        sprintf(result, "%u BAD", bad_banks);
        put_text(row, RESULT_COLUMN, result);
    } else {
        put_text(row, RESULT_COLUMN, labels[status]);
    }
}

/* A zero total shows activity while the number of banks is still unknown. */
void terminal_activity(const char *text, uint16_t position, uint16_t total) {
    char *meter = screen_row(ACTIVITY_ROW) + ACTIVITY_METER_COLUMN;
    clear_row(ACTIVITY_ROW);
    put_text(ACTIVITY_ROW, 3, text);

    meter[0] = TEXT_MOSAIC + COL_YELLOW;
    meter[1] = TEXT_SEPARATED;
    uint8_t mark = total ? position * ACTIVITY_METER_WIDTH / total
                         : position % ACTIVITY_METER_WIDTH;
    for (uint8_t i = 0; i < ACTIVITY_METER_WIDTH; ++i) {
        uint8_t lit = total ? i < mark : i == mark;
        meter[2 + i] = lit ? GRAPH_BLOCK : GRAPH_BOTTOM;
    }
}

void terminal_note(const char *text) {
    clear_row(NOTE_ROW);
    screen_row(NOTE_ROW)[1] = COL_YELLOW;
    put_text(NOTE_ROW, 3, text);
}

void terminal_progress(uint8_t completed, uint8_t color) {
    char *line = screen_row(PROGRESS_ROW);
    uint8_t filled = completed * 3;
    line[1] = TEXT_MOSAIC + color;
    line[2] = TEXT_SEPARATED;
    for (uint8_t i = 0; i < METER_WIDTH; ++i)
        line[3 + i] = i < filled ? GRAPH_BLOCK : GRAPH_BOTTOM;
    line[3 + METER_WIDTH] = COL_WHITE;
    line[5 + METER_WIDTH] = '0' + completed;
    line[6 + METER_WIDTH] = '/';
    line[7 + METER_WIDTH] = '0' + CHECK_COUNT;
}

void terminal_finish(uint8_t passed, uint8_t failed, uint8_t skipped, uint8_t expansion) {
    const char *verdict;
    uint8_t color;
    char summary[36];

    if (failed) {
        verdict = "CHECKS FAILED";
        color = COL_RED;
    } else if (!expansion) {
        verdict = "NO RAM EXPANSION";
        color = COL_YELLOW;
    } else {
        verdict = skipped ? "CHECKS PASSED" : "ALL CHECKS PASSED";
        color = COL_GREEN;
    }

    terminal_progress(CHECK_COUNT, color);
    if (expansion)
        sprintf(summary, "%u passed / %u failed / %u skipped", passed, failed, skipped);
    else
        sprintf(summary, "%u checks skipped after RAM probe", skipped);
    clear_row(ACTIVITY_ROW);
    put_text(ACTIVITY_ROW, 3, summary);
    band(FOOTER_ROW, COL_BLUE);
    put_text(FOOTER_ROW, 3, verdict);
    put_text(FOOTER_ROW, 25, "RESET TO RERUN");
}
