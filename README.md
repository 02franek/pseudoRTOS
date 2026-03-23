# Custom Preemptive Task Scheduler (Pseudo-RTOS) for STM32

A custom, bare-metal preemptive task scheduler built from scratch for the ARM Cortex-M4 architecture (STM32F446RE). This project was developed without any external RTOS libraries or code generators (like STM32CubeMX) to gain an understanding of operating system kernel mechanics, memory layout, and the ARM exception model.

## ⚙️ Key Features & Kernel Mechanics
* **Hardware Context Switching:** Implemented strictly using `PendSV` and `SysTick` exceptions.
* **Inline Assembly:** Direct manipulation of Core Registers (R4-R11, PSP, LR) inside the interrupt handlers to save and restore task states.
* **Custom TCB & Stack Management:** Designed a Task Control Block (TCB) structure and manually allocated private stack spaces for multiple concurrent tasks in SRAM.
* **Power Optimization:** Developed an Idle Task that utilizes the ARM `__WFI()` instruction to halt the CPU clock during idle cycles, significantly reducing power consumption.
* **Full Bare-Metal Boot Sequence:** Written entirely from scratch, bypassing standard ST libraries.

## 📂 Project Structure (`/src`)

* **`main.c` / `main.o`**: Contains the core scheduler logic, task definitions (including the Idle Task), TCB initialization, and inline assembly for the context switch (`PendSV_Handler`).
* **`stm32_startup.c`**: Custom bare-metal startup code. Defines the Vector Table, initializes the `.data` and `.bss` sections in RAM, and calls the `main()` function.
* **`stm32_ls.ld`**: Custom Linker Script. Defines the exact memory map of the STM32F446RE (Flash and SRAM boundaries) and directs the compiler on where to place specific code and data sections.
* **`syscalls.c`**: Low-level system calls implementation (e.g., mapping `printf` to a custom bare-metal UART driver).
* **`led.c` / `led.h`**: Hardware-specific GPIO drivers used as physical indicators to visually verify successful context switching and task preemption.
* **`Makefile`**: Custom build automation script invoking the `arm-none-eabi-gcc` toolchain to compile the source code into the final `.elf` binary.

## 🛠️ Tech Stack & Hardware
* **Hardware:** STM32F446RE (Nucleo-F446RE Board), ARM Cortex-M4.
* **Software:** C, ARM Assembly, GNU Make, GCC ARM Toolchain (`arm-none-eabi`).
* **Concepts:** Preemptive Scheduling, Exception Handling (NVIC), Linker Scripts, Boot Sequence, Memory Mapped I/O.

