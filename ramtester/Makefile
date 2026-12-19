ZCC ?= zcc
SOURCES = main.c memory.c ramtest.asm terminal.c bankcounting.c
CARTRIDGE_SIZE = 16384

RAMTEST.BIN: $(SOURCES) $(wildcard *.h) crt_preamble.asm Makefile
	$(ZCC) +embedded -clib=sdcc_iy $(SOURCES) \
		-startup=1 \
		-pragma-define:CRT_ORG_CODE=0x1000 \
		-pragma-define:CRT_ORG_DATA=0x6100 \
		-pragma-define:REGISTER_SP=0x9FFF \
		-pragma-define:CRT_STACK_SIZE=256 \
		-pragma-define:CRT_INCLUDE_PREAMBLE=1 \
		-pragma-define:CLIB_FOPEN_MAX=0 \
		--max-allocs-per-node2000 \
		-SO3 -o ramtest-cartridge.rom -create-app -m
	test -s ramtest-cartridge.bin
	test "$$(wc -c < ramtest-cartridge.bin)" -le $(CARTRIDGE_SIZE)
	truncate -s $(CARTRIDGE_SIZE) ramtest-cartridge.bin
	mv ramtest-cartridge.bin $@
