# Embedded Systems Architecture: Bare-Metal STM32 UART Driver Learning Progress

## Project Overview & Hardware Specification
* **MCU**: STM32F407VG (Cortex-M4 @ 16 MHz HSI Base Clock)
* **Target Peripheral**: USART2 (APB1 Bus @ 16 MHz)
* **Pin Configuration**:
  * **PA2**: USART2_TX (Connect to USB-TTL Dongle RXD)
  * **PA3**: USART2_RX (Connect to USB-TTL Dongle TXD)
  * **GND**: Common Ground with USB-TTL Dongle
* **Baud Rate**: 115200 (8N1)
* **Goal**: Terminal Loopback (Tera Term $\leftrightarrow$ STM32) with character/string modification & deep dive into Polling, Interrupts, Circular Buffers, and Ping-Pong Buffers.

---

## Task Progress Checklist

- [x] **Phase 1: Hardware Connection & Bare-Metal Polling Driver (Blocking I/O)**
  - [x] 1.1 Create [`drivers/inc/uart.h`](file:///C:/Users/chaud/OneDrive/Desktop/Bare_metal_UART/drivers/inc/uart.h) & [`drivers/src/uart.c`](file:///C:/Users/chaud/OneDrive/Desktop/Bare_metal_UART/drivers/src/uart.c) register definitions
  - [x] 1.2 Enable RCC peripheral clocks for GPIOA & USART2
  - [x] 1.3 Configure PA2 and PA3 as Alternate Function (AF7)
  - [x] 1.4 Calculate & configure Baud Rate Register (`BRR = 0x8B` for 115200 baud @ 16MHz)
  - [x] 1.5 Enable Transmitter (`TE`), Receiver (`RE`), and USART (`UE`) in `CR1`
  - [x] 1.6 Implement `uart_write_char()` and `uart_read_char()` polling functions
  - [x] 1.7 Implement basic echo in `main.c` with LED toggle indicator

- [x] **Phase 2: Interrupt-Driven UART Driver (Non-Blocking I/O)**
  - [x] 2.1 Enable `RXNEIE` in `USART2_CR1`
  - [x] 2.2 Enable NVIC IRQ #38 (`USART2_IRQn`) in `NVIC_ISER1`
  - [x] 2.3 Implement `USART2_IRQHandler()` in `src/main.c` (override default weak handler in `stm32_startup.c`)
  - [x] 2.4 Verify background execution: LED blinks in `main()` while UART receives and echos characters asynchronously

- [x] **Phase 3: Data Buffering Architectures (Ring Buffer vs. Ping-Pong Buffer)**
  - [x] 3.1 Implement **Circular (Ring) Buffer** for byte-by-byte streaming
    - Implement SPSC lock-free FIFO (`ring_buf_put`, `ring_buf_get`)
    - Store incoming RX bytes inside ISR into Ring Buffer
    - Process and echo bytes in main background loop
  - [x] 3.2 Implement **Ping-Pong (Double) Buffer** for block/frame processing
    - Dual buffer scheme (Bank 0 & Bank 1)
    - ISR fills Active Bank until line ending (`\r` or `\n`) or max length
    - Swap Active/Passive buffers & set ready flag for main app processing
  - [x] 3.3 Comparative Analysis & Benchmarking (Latency, Memory Footprint, Overrun Prevention)

- [x] **Phase 4: Advanced Terminal Interface & Command Processing**
  - [x] 4.1 Implement string modification loopback (e.g., input `echo hello stm32` -> output `HELLO STM32`)
  - [x] 4.2 Add interactive LED control commands via UART (e.g. `led green on`, `led red off`)
  - [x] 4.3 Comprehensive review of embedded systems design patterns

---

## Log / Progress Notes
* **2026-08-08**: Created `progress.md` roadmap and workspace skill `.agents/skills/stm32-baremetal-uart/SKILL.md`. Fixed Makefile pattern rule for driver source directory. Completed Phase 1 (Bare-metal polling UART driver with `uart_init`, `uart_write_char`, `uart_read_char`, `uart_write_string`, and loopback echo in `main.c`). Build verified cleanly (0 errors, 0 warnings). Next step tomorrow: Phase 2 (Interrupt-driven driver with NVIC IRQ #38).
* **2026-08-09**: Completed Phase 2 (Interrupt-Driven UART Driver). Added `USART_CR1_RXNEIE` & `NVIC_ISER1` definitions in `uart.h`, enabled IRQ 38 in `uart_init()`, and implemented `USART2_IRQHandler()` in `main.c` with `USART_SR_RXNE` flag check. Green LED blinks continuously in background loop while UART handles I/O asynchronously in ISR. Compilation verified (0 errors, 0 warnings).
* **2026-08-10**: Completed Phase 3.1 Circular (Ring) Buffer. Implemented SPSC lock-free FIFO queue (`ring_buf_put`, `ring_buf_get`) with 1-slot-unused pattern (`((head + 1) & (size - 1)) == tail`). Integrated with `USART2_IRQHandler()` and `main()` loop. Clean compilation verified (0 errors, 0 warnings). Next session: Phase 3.2 (Ping-Pong / Double Buffering for frame/block processing).
* **2026-08-11**: Completed Phase 3.2 Ping-Pong (Double) Buffer. Created `inc/ping_pong_buffer.h` and `src/ping_pong_buffer.c` with dual 32-byte banks (`buf[2][32]`), atomic state flags, and frame delimiter check (`\r`, `\n`, buffer full). Updated `main.c` and `Makefile`. Build clean (0 errors, 0 warnings).
* **2026-08-13**: Completed Phase 4 & full project verification. Implemented CLI command parser (`cmd_parser.c` & `cmd_parser.h`) using `strtok_r` for reentrant parsing. Added interactive `help`, `echo <text>` (uppercase string transformation), and `led <green|orange|red|blue> <on|off>` commands. Refined `pingpong_put_char()` to handle `\r\n` line endings gracefully without duplicate prompts. Full build verified cleanly with `arm-none-eabi-gcc` (`text: 4132 bytes`, `data: 116 bytes`, `bss: 116 bytes`). All project roadmap phases 1 through 4 fully complete!


