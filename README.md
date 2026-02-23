
# Bare Metal Blinker

This project serves as an introduction for myself to get familiar with embedded projects, beginning with a basic blinker. The goal is to reduce as much abstraction as possible to allow for a deeper understanding on how the MCU works. What this means for me is to take away the tools which makes simple embedded projects easy to follow. At first my objective was to build a blinker project which runs start-to-finish with entirely manual configuration: Code, compilation, linking, and flashing.

However the MCU which is available to me currently is an ESP32. The ESP32 boot process involves a secure, multi-stage sequence: first, a ROM-based bootloader initializes hardware, then a second-stage bootloader in flash reads the partition table to load the application image. Finally, the system initializes FreeRTOS, memory, and calls the user app_main function.

This entire process would be very overwhelming to start with, it was decided that I would begin by utilizing the Espressif toolchain, and push a more detailed project out to a later date.

Where it becomes possible for me to reduce abstraction is to work within the MCU's memory. Instead of relying on pre-made macros, definitions and methods, I took my task to the ESP32 Datasheet and Technical Reference Manual in order to figure out what needs to be true for a blinker to be possible.

## ESP32 Pins and Setup

"The ESP32 chip features 34 physcial GPIO pins. Each pin can be used as general-purpose I/O, or be connected to an internal peripheral signal" (ESP32 TRM). It was this line I wish I had paid attention to more when starting this project. For most of my research, I had failed to consider where the signal I was outputting was coming from. This came from a lack of understanding of what peripherals were and the purpose that they served. I had fallen into a rabbit hole of learning the setup of routing a peripheral signal to a PIN: Peripheral Signal -> I/O Multiplexer -> GPIO Matrix -> Physical Pin. However the key distinction was that the "signal" was comming from the processor itself, from a register I was controlling. This simplified the process greately.

The TRM tells us how to set up basic I/O. "Setting a bit in the GPIO_OUT_DATA register will write to the corresponding pin. To configure a pin as simple GPIO output, the GPIO Matrix GPIO_FUNCx_OUT_SEL register is configured with a special peripheral index value (0x100)." The TRM also tells us that GPIOs can either be used for output, input, or both. When we are using a GPIO that supports r/w, we must tell the MCU whether to receive input or to produce output, done through IO_MUX_x_REG, by setting bits 14-12 with a value indicating the desired function: output in this case.

We must also modify bits 0-8 on register GPIO_FUNCn_OUT_SEL_CFG_REG:
"Selection control for GPIO output n.
    connects peripheral output s to GPIO output n.
    A value of s (0<=s<256)
    A value of 256 selects bit n of
    GPIO_OUT_REG/GPIO_OUT1_REG and GPIO_ENABLE_REG/GPIO_ENABLE1_REG as the output
    value and output enable. (R/W)"
If desired, we could also force this GPIO to enable output signal by manipulating bit 10.

## Toggling Output

For simple GPIO output, we are able to set the source of the signal to the corresponding bit(s) from GPIO_OUT_REG (0-32).

## Bit Manipulation

This project did give me an introduction to bit manipulation, which was necessary for performing the above functions. I had to first identify the regions of memory which I would need to access. Once I had done this I would create a variable as such:

volatile uint32_t *GPIO_OUT_REG = (volatile uint32_t*)0x3FF44004;

I am initializing a pointer to this region in memory, casting as a uint32_t, which is the precise amount of bits I need. The volatile keyword here is also necessary, because this ensures that the resulting instructions are not optimized, or moved, so I may access the correct location in memory every time.

## Creating the Blink Behavior

Once the pin can be driven high and low, the remaining requirement for a blinker is simply timing. In my implementation, I am required to suspend my task due to RTOS watchdogs to allocate time for background processes to run (if any). If this doesn't occur, then errors will throw. A simple one-line suspend is called:
vTaskDelay(pdMS_TO_TICKS(5000));

## Takeaways

This project highlighted several important realizations.

The first is that microcontrollers are fundamentally configured through memory, not through “functions.” Libraries merely provide structured ways to write specific values into specific addresses.

The second is that peripherals are not separate physical components but logical hardware blocks inside the chip that generate or consume signals. Understanding where a signal originates is essential to understanding how to route it.

The third is that abstraction layers, while extremely useful in practice, can obscure the simple underlying model: configure routing, enable direction, write state.

Most importantly, this exercise demonstrated that even a very simple task like blinking an LED requires a precise chain of hardware conditions to be true. Building that chain manually provides a much deeper mental model of how the MCU actually operates beneath the framework level.
