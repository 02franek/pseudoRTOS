CC=arm-none-eabi-gcc
CFLAGS= -mcpu=cortex-m4 -mthumb -std=gnu11 -O0 -Wall
LDFLAGS= -mcpu=cortex-m4 -mthumb -mfloat-abi=soft --specs=nano.specs -T stm32_ls.ld -Wl,-Map=final.map
LDFLAGS_SH= -mcpu=cortex-m4 -mthumb -mfloat-abi=soft --specs=rdimon.specs -T stm32_ls.ld -Wl,-Map=final.map

all: final.elf final_sh.elf

stm32_startup.o: stm32_startup.c
	$(CC) $(CFLAGS) -c $^ -o $@

main.o: main.c
	$(CC) $(CFLAGS) -c $^ -o $@

led.o: led.c
	$(CC) $(CFLAGS) -c $^ -o $@

syscalls.o: syscalls.c
	$(CC) $(CFLAGS) -c $^ -o $@

final.elf: main.o led.o stm32_startup.o syscalls.o
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

final_sh.elf: main.o led.o stm32_startup.o
	$(CC) $(CFLAGS) $(LDFLAGS_SH) $^ -o $@

clean:
	rm -rf *.s *.o *.elf *.map

load:
	openocd -f board/st_nucleo_f4.cfg -c "program final.elf verify reset exit"

load_sh:
	openocd -f board/st_nucleo_f4.cfg -c "program final_sh.elf verify reset exit"

