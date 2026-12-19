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

#ifndef RAMTESTER_MEMORY_H
#define RAMTESTER_MEMORY_H

#define LOWMEM        0x7000u  /* Below this point, RAM contains system and CRT data. */
#define STACK         0x9F00u  /* Lower boundary of the reserved stack. */
#define HIGHMEM_START 0xA000u
#define HIGHMEM_STOP  0xDFFFu
#define BANKMEM_START 0xE000u
#define BANK_BYTES    0x2000u

extern char *const memory;
extern char *const vidmem;

#endif
