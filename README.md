# Philips P2000T RAM expansion boards

[![GitHub tag (latest SemVer)](https://img.shields.io/github/v/tag/ifilot/p2000t-ram-expansion-board?label=version)](https://github.com/ifilot/p2000t-ram-expansion-board/releases)
[![Build](https://github.com/ifilot/p2000t-ram-expansion-board/actions/workflows/build.yml/badge.svg)](https://github.com/ifilot/p2000t-ram-expansion-board/actions/workflows/build.yml)
[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)
[![License: CC-BY-NC-SA-4.0](https://img.shields.io/badge/license-CC--BY--NC--SA--4.0-lightgrey)](https://creativecommons.org/licenses/by-nc-sa/4.0/deed.en)
[![discord](https://img.shields.io/discord/1167925678868541451?logo=discord&logoColor=white)](https://discord.gg/YtzJTWYAxy)

These six boards add 64 KiB to 2080 KiB of RAM to a Philips P2000T. They plug
into the same expansion connector behind the cartridge slots. The main choices
are how much memory you need, which packages you want to solder, and whether
you have a CPLD programmer.

[Choose a board](#choose-a-board) · [Build](#board-designs) · [Install](#installation) · [Test](#testing-the-expansion-board) · [Memory map and bank switching](#memory-map-and-bank-switching) · [License](#license)

## Choose a board

Select a board name to jump to its design files and assembly notes. Capacities
refer to the expansion alone. The computer's built-in 16 KiB is separate.

| Board | Assembly | SRAM chips | CPLD programmer |
| --- | --- | --- | --- |
| [64 KiB](#64-kib-through-hole) | Through-hole | 2 × 32 KiB | No |
| [128 KiB SMD](#128-kib-smd) | Surface-mount | 1 × 128 KiB | No |
| [128 KiB CPLD](#128-kib-cpld) | Surface-mount | 1 × 128 KiB | Yes |
| [128–512 KiB CPLD](#128-to-512-kib-cpld) | Surface-mount | 1–4 × 128 KiB | Yes |
| [1056 KiB](#1056-kib-through-hole) | Through-hole | 1 × 32 KiB + 2 × 512 KiB | No |
| [2080 KiB](#2080-kib-through-hole) | Through-hole | 1 × 32 KiB + 4 × 512 KiB | No |

- **For a first through-hole build**, the 64 KiB board uses two SRAM chips
  and standard logic. The 1056 and 2080 KiB boards also use through-hole parts.
- **For 128 KiB**, the SMD board uses standard logic. The smaller CPLD board
  replaces those logic chips with one programmable ATF1502.
- **For room to add RAM later**, the four-position CPLD board starts at
  128 KiB and takes up to four SRAM chips. It uses a different SRAM package
  from the two single-chip boards.

## Board designs

Each [board directory](pcb/) contains a KiCad project, schematic, PCB layout
and a `GERBERS` folder with fabrication and drill files. Use the files from
the same directory throughout your build.

On all six boards, **fit the screw terminal at J3 and leave J2 empty**.
The images below are Blender renders. Select one to see it at full resolution,
or expand the panel beneath it for additional views.

### 64 KiB through-hole

[KiCad project](pcb/p2000t-ram-expansion-board/) · [Gerbers and drill files](pcb/p2000t-ram-expansion-board/GERBERS/) · [Compare boards](#choose-a-board)

Two 32 KiB SRAM chips provide 16 KiB of fixed memory and six switchable
8 KiB banks. The 74HC173 stores the bank selection.

<details>
<summary>64 KiB schematic and bill of materials</summary>

![64 KiB board schematic with two 62256 SRAMs and a 74HC173 bank register](pcb/p2000t-ram-expansion-board/p2000t-ram-expansion-board.svg)

| Reference | Qty | Part |
| --- | ---: | --- |
| U1 | 1 | 74HC04 hex inverter |
| U2, U4 | 2 | CY62256-70PC, 32 KiB SRAM |
| U3 | 1 | 74HC00 quad NAND gate |
| U5 | 1 | 74HC688 8-bit comparator |
| U6 | 1 | 74HC32 quad OR gate |
| U7 | 1 | 74HC173 4-bit register |
| U8 | 1 | 74HC245 octal bus transceiver |
| U9 | 1 | 74HC157 quad 2-to-1 multiplexer |
| C1, C2, C4–C10 | 9 | 100 nF (0.1 µF) capacitor |
| C3 | 1 | 220 µF electrolytic capacitor (100 µF also works) |
| D1 | 1 | 1N4148 diode |
| J1 | 1 | 2 × 20 female connector, 2.54 mm pitch |
| J3 | 1 | Two-position screw terminal, 5.08 mm pitch |

</details>

[![Two socketed SRAM chips and through-hole logic ICs](img/previews/p2000t-64kb.webp)](img/renders/p2000t-64kb.png)

<details>
<summary>Bare and assembled boards</summary>

**Unpopulated PCB**

[![Unpopulated RAM board](img/previews/ram_expansion_board_01.webp)](img/ram_expansion_board_01.jpg)

**Populated PCB**

[![Populated RAM board](img/previews/ram_expansion_board_02.webp)](img/ram_expansion_board_02.jpg)

</details>

### 128 KiB SMD

[KiCad project](pcb/p2000t-ram-expansion-board-128kb-smd/) · [Gerbers and drill files](pcb/p2000t-ram-expansion-board-128kb-smd/GERBERS/) · [Compare boards](#choose-a-board)

This board pairs one `CY62128ELL-45SX` SRAM with 74HC logic. It provides
16 KiB of fixed memory and fourteen 8 KiB banks. You can read back the
selected bank from I/O port `0x94`.

[![One SRAM chip and surface-mount logic ICs](img/previews/p2000t-128kb-smd.webp)](img/renders/p2000t-128kb-smd.png)

<details>
<summary>Bare, assembled and installed boards</summary>

**Unpopulated PCB**

[![Unpopulated RAM board](img/previews/ram_expansion_board_128_01.webp)](img/ram_expansion_board_128_01.jpg)

**Populated PCB**

[![Populated RAM board](img/previews/ram_expansion_board_128_02.webp)](img/ram_expansion_board_128_02.jpg)

**Installed PCB**

[![Installed 128 KiB SMD RAM board](img/previews/ram_expansion_board_128_03.webp)](img/ram_expansion_board_128_03.jpg)

</details>

### 128 KiB CPLD

[KiCad project](pcb/p2000t-ram-expansion-board-128kb-smd-cpld/) · [Gerbers and drill files](pcb/p2000t-ram-expansion-board-128kb-smd-cpld/GERBERS/) · [CPLD source and build script](pcb/p2000t-ram-expansion-board-128kb-smd-cpld/cupl/) · [Compare boards](#choose-a-board)

This compact board pairs one `CY62128ELL-45SX` SRAM with an ATF1502 CPLD.
It has the same memory map as the 128 KiB SMD board.

**Identify the revision before programming.** Revision 1 has six ISP holes at
J4. The earlier 10-pin board uses a different CPLD pinout. Revision 1 keeps
the P2000T connector pinout and all 86 solder paste openings, so you can reuse
the original stencil.

For revision 1, use the [CPLD programming instructions](#programming-the-cpld)
and leave J4 unpopulated. Viewed from the component side with J1 at the bottom,
the square pad is pin 1. Pin 2 connects to the board's +5 V rail.

| J4 | Left | Centre | Right |
| --- | --- | --- | --- |
| Top | 1 TDI | 3 TMS | 5 TCK |
| Bottom | 2 +5 V | 4 TDO | 6 GND |

[![One SRAM chip, a CPLD and six empty ISP holes at J4](img/previews/p2000t-128kb-smd-cpld.webp)](img/renders/p2000t-128kb-smd-cpld.png)

<details>
<summary>Earlier 10-pin version — bare and assembled boards</summary>

**Unpopulated PCB**

[![Unpopulated RAM board](img/previews/ram_expansion_board_128_cpld-01.webp)](img/ram_expansion_board_128_cpld-01.jpg)

**Populated PCB**

[![Populated RAM board](img/previews/ram_expansion_board_128_cpld-02.webp)](img/ram_expansion_board_128_cpld-02.jpg)

</details>

### 128 to 512 KiB CPLD

[KiCad project](pcb/p2000t-ram-expansion-board-128-512-smd-cpld/) · [Gerbers and drill files](pcb/p2000t-ram-expansion-board-128-512-smd-cpld/GERBERS/) · [CPLD source and build script](pcb/p2000t-ram-expansion-board-128-512-smd-cpld/cupl/) · [Compare boards](#choose-a-board)

This board has four 128 KiB SRAM positions and a 10-pin JTAG connector.
Use the TSOP-I-32 footprint with 0.5 mm pin pitch. The single-chip boards
use a wider 1.27 mm pitch.

Fit U2 first, then add U3, U4 and U5 in order. Each additional chip adds
sixteen 8 KiB banks. The render shows all four positions populated.
Use the [CPLD programming instructions](#programming-the-cpld) with this board's
own source files.

[![All four 128 KiB SRAM positions populated](img/previews/p2000t-128-512-smd-cpld.webp)](img/renders/p2000t-128-512-smd-cpld.png)

<details>
<summary>Assembled and installed boards</summary>

**Installed PCB**

[![Installed RAM board](img/previews/ram_expansion_board_512_01.webp)](img/ram_expansion_board_512_01.jpg)

**Populated PCB**

[![Populated RAM board](img/previews/ram_expansion_board_512_02.webp)](img/ram_expansion_board_512_02.jpg)

</details>

### 1056 KiB through-hole

[KiCad project](pcb/p2000t-ram-expansion-board-1056kb/) · [Gerbers and drill files](pcb/p2000t-ram-expansion-board-1056kb/GERBERS/) · [Compare boards](#choose-a-board)

One 32 KiB SRAM provides two selectable 16 KiB banks. Two 512 KiB SRAMs
provide another 128 banks of 8 KiB each. Both selections share port `0x94`,
so changing the upper bank can also change the lower bank if you change bit 7.

[![Two 512 KiB SRAM chips and one 32 KiB SRAM chip](img/previews/p2000t-1056kb.webp)](img/renders/p2000t-1056kb.png)

<details>
<summary>Bare, assembled and installed boards</summary>

**Unpopulated PCB**

[![Unpopulated RAM board](img/previews/ram_expansion_board_1056_04.webp)](img/ram_expansion_board_1056_04.png)

**Populated PCB**

[![Populated RAM board](img/previews/ram_expansion_board_1056_05.webp)](img/ram_expansion_board_1056_05.png)

**Installed PCB**

[![Installed 1056 KiB RAM board](img/previews/ram_expansion_board_1056_01.webp)](img/ram_expansion_board_1056_01.jpg)

</details>

### 2080 KiB through-hole

[KiCad project](pcb/p2000t-ram-expansion-board-2080kb/) · [Gerbers and drill files](pcb/p2000t-ram-expansion-board-2080kb/GERBERS/) · [Compare boards](#choose-a-board)

This is the largest expansion. One 32 KiB SRAM provides two selectable 16 KiB
banks, and four 512 KiB SRAMs provide 256 banks of 8 KiB each. Separate ports
let you switch the two memory regions independently.

[![Four 512 KiB SRAM chips and one 32 KiB SRAM chip](img/previews/p2000t-2080kb.webp)](img/renders/p2000t-2080kb.png)

<details>
<summary>Assembled and installed boards</summary>

**Populated PCB**

[![Populated RAM board](img/previews/ram_expansion_board_2080_01.webp)](img/ram_expansion_board_2080_01.jpg)

**Installed PCB**

[![Installed 2080 KiB RAM board](img/previews/ram_expansion_board_2080_02.webp)](img/ram_expansion_board_2080_02.jpg)

</details>

## Programming the CPLD

Only the two CPLD designs need this step. They use **the same source filename
but different pin assignments**. Choose the directory that matches the PCB.

- [128 KiB CPLD, revision 1 with six ISP holes](pcb/p2000t-ram-expansion-board-128kb-smd-cpld/cupl/)
- [128–512 KiB CPLD with four SRAM positions](pcb/p2000t-ram-expansion-board-128-512-smd-cpld/cupl/)

With WinCUPL installed, open a Windows command prompt in the selected
`cupl` directory and run

```bat
cupl.bat p2k-ramexp-smd-cpld.pld
```

Check that the fitter reports success. Load the resulting
`p2k-ramexp-smd-cpld.jed` into your programmer and program the ATF1502 via J4.

## Installation

The following steps apply to all six boards.

> [!WARNING]
> Disconnect the P2000T from power before fitting the board or soldering.
> A short between power rails can permanently damage the computer.

1. Locate the 2 × 20 pin header on the mainboard directly behind the cartridge
   slots. Align J1 with both rows of pins and seat the expansion board.

   [![Expansion board fitted behind the P2000T cartridge slots](img/previews/ram_expansion_placement_02.webp)](img/ram_expansion_placement_02.jpg)

2. Identify ground and +5 V on the power supply board using the diagram.

   ![Power supply pin voltages and ground connections](img/voltage_indicator_power_rail.png)

3. Solder one wire to ground and one to +5 V. The example uses black for
   ground and red for +5 V.

   [![Black ground wire and red +5 V wire soldered to the power supply board](img/previews/ram_expansion_power.webp)](img/ram_expansion_power.jpg)

4. Verify the wiring with a multimeter before connecting the leads to J3.
   Connect ground to **−** and +5 V to **+**. Leave J2 empty.
5. Before powering on, double-check polarity and use the multimeter to check
   for shorts between the supply rails.

## Testing the expansion board

### RAM tester cartridge

The [RAM tester](ramtester/) counts distinct 8 KiB banks, checks the bank
register and writes test patterns to RAM. The dashboard shows how many banks
it has found, which bank or pattern it is testing, and the first failure.
Save your work before booting the cartridge. The tests overwrite memory.

1. Download `RAMTEST.BIN` from the [project releases](https://github.com/ifilot/p2000t-ram-expansion-board/releases).
2. Write the binary to a SLOT1 cartridge, insert it in SLOT1 and boot the P2000T.
3. Compare the detected bank count with the [bank table](#bank-selection).
   Check the register readback and memory results as well as the final summary.

To build with z88dk, run `make -C ramtester`. The build produces a 16 KiB
cartridge image at `ramtester/RAMTEST.BIN`.

![RAM tester 1.0.0 dashboard with all checks passed on a 128 KiB expansion](img/ramtester.webp)

[Original PNG](img/ramtester.png)

### Testing bank switching in BASIC

This quick check writes two different values to the same address in two banks.
Start a fresh BASIC session and enter the following command to keep BASIC's
stack below the expansion memory.

```basic
CLEAR 50,&H9000
```

Enter the program and type `RUN`. It selects bank 0 explicitly, switches to
bank 1, then returns to bank 0.

```basic
10 OUT &H94,0
20 POKE &HE000,42
30 PRINT PEEK(&HE000)
40 OUT &H94,1
50 POKE &HE000,43
60 PRINT PEEK(&HE000)
70 OUT &H94,0
80 PRINT PEEK(&HE000)
```

The expected output is

```text
42
43
42
```

The last `42` shows that bank 0 retained its value when you wrote `43` to
bank 1. Use the cartridge tester to check the remaining banks.

## Memory map and bank switching

The P2000T can access 24 KiB of expansion RAM at a time. Bank switching
changes which part of the expansion appears at a given address.

| Address range | Size | Contents |
| --- | ---: | --- |
| `0x0000–0x0FFF` | 4 KiB | Monitor ROM |
| `0x1000–0x4FFF` | 16 KiB | Cartridge |
| `0x5000–0x5FFF` | 4 KiB | Video memory |
| `0x6000–0x9FFF` | 16 KiB | Built-in RAM |
| `0xA000–0xDFFF` | 16 KiB | Lower expansion window |
| `0xE000–0xFFFF` | 8 KiB | Upper expansion window |

### Bank selection

Write to I/O port `0x94` to select the upper bank. Bank numbers start at zero.
For example, the 64 KiB board reserves 16 KiB for the lower window. The
remaining 48 KiB gives six upper banks, numbered 0 through 5.

| Expansion | Lower 16 KiB window | Upper 8 KiB banks | Upper bank numbers |
| --- | --- | ---: | --- |
| 64 KiB | Fixed | 6 | 0–5 |
| 128 KiB, any design | Fixed | 14 | 0–13 |
| 256 KiB | Fixed | 30 | 0–29 |
| 384 KiB | Fixed | 46 | 0–45 |
| 512 KiB | Fixed | 62 | 0–61 |
| 1056 KiB | Bit 7 of `0x94` | 128 | 0–127 |
| 2080 KiB | Bit 0 of `0x95` | 256 | 0–255 |

On the **1056 KiB** board, bits 0–6 of `0x94` select the upper bank.
For example, `0x03` and `0x83` both select upper bank 3 but select different
lower banks. On the **2080 KiB** board, all eight bits of `0x94` select the
upper bank. Write 0 or 1 to `0x95` to select the lower bank.

## Support

For build questions, join the [P2000T discussion on Discord](https://discord.gg/YtzJTWYAxy).
Include the board capacity and revision so others can identify your design.

## License

- All source code, including the [RAM tester](ramtester/), is released under the
  [GNU GPL v3](https://www.gnu.org/licenses/gpl-3.0.html).
- The hardware files (KiCad schematics) are released under
  [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/).
