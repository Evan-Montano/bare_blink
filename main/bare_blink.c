#include <stdio.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

void suspend();
void setup_GPIO_0();
void toggleGPIO_0();

// NOTES:
// The GPIO matrix is configured to route a peripheral output signal to one of the GPIOs
// The signal from the peripheral is routed to the GPIO matrix, which is then routed to the IO MUX,
// which is configured to set the chosen "function". This causes the output GPIO signal to be connected to the pin.

// 1. Configure the GPIO_FUNCX_OUT_SEL_CFG register and GPIO_ENABLE_DATA[X] field corresponding to the GPIO X in the GPIO Matrix:
// 	Set the GPIO_FUNCx_OUT_SEL field in GPIO_FUNx_OUT_SEL_CFG to the numeric index (Y) of desired peripheral output signal Y.
// 	If the signal should always be enabled as output, set the GPIO_FUNCx_OEN_SEL bit in the GPIO_FUNCx_OUT_SEL_CFG register and the GPIO_ENABLE_DATA[X] field in the GPIO_ENABLE_REG register corresponding to GPIO pin X. To have the output enable signal decided by internal logic, clear the GPIO_FUNCx_OEN_SEL bit instead.
// 	The GPIO_ENABLE_DATA[X] field is a bit in either GPIO_ENABLE_REG (GPIOs 0-31) OR GPIO_ENABLE1_REG (GPIOs 32-39). Clear this bit to disable the output driver for the GPIO pin.
//
// 2. Configure the IO MUX to select the GPIO Matrix. Set the IO_MUX_x_REG register corresponding to GPIO pin X as follows:
// 	Set the function field (MCU_SEL) to the IO MUX function corresponding to GPIO X (this is Function 2-numeric value 2 for all pins.
// 	Set the FUN_DRV field to the desired value for output strength (0-3).


// === NEW INFORMATION === //
// It is not necessary for me to route a peripheral signal to the GPIO matrix because the signal is coming from the CPU, not an external hardware signal (wifi/bluetooth/etc).
// I need to control the following:
// GPIO_FUNC[x]_OUT_SEL_CFG register
// 		GPIO_FUNCx_OUT_SEL to value 256 -> selects bit n of GPIO_OUT_REG and GPIO_ENABLE_REG as the output value and output enable

// To use GPIO0, I'll set GPIO_ENABLE_REG bit 0 to 1 to enable output
// To use GPIO0, I'll set GPIO_OUT_REG bit 0 between 0 and 1 for HIGH/LOW

// Before all this: "Configure IO MUX to GPIO mode (MCU_SEL = 2)"
// IO_MUX_x_REG bit position 14-12

// === Global Variables === //

// IO_MUX_GPIO0_REG					0x3FF49044		(14-12: 2, 010)
volatile uint32_t *IO_MUX_GPIO0_REG = (volatile uint32_t *)0x3FF49044;

// GPIO_FUNC0_OUT_SEL_CFG_REG		0x3FF44530		(256)
volatile uint32_t *GPIO_FUNC0_OUT_SEL_CFG_REG = (volatile uint32_t *)0x3FF44530;

// GPIO_ENABLE_REG					0x3FF44020		(0: 1)
volatile uint32_t *GPIO_ENABLE_REG = (volatile uint32_t *)0x3FF44020;

// GPIO_OUT_REG						0x3FF44004		(0: 0/1 toggle)
volatile uint32_t *GPIO_OUT_REG = (volatile uint32_t *)0x3FF44004;

void app_main(void)
{
	printf("Beginning GPIO_0 configuration...\n");
	setup_GPIO_0();

	while (1) {
		printf("Fire LED toggle...\n");
		toggleGPIO_0();
		suspend();
	}
}

void setup_GPIO_0() {
	*IO_MUX_GPIO0_REG |=(2 << 12); // Set bits 14-12 as 010
	*GPIO_FUNC0_OUT_SEL_CFG_REG = 256; // Signal from CPU register
	*GPIO_ENABLE_REG |= 1; // Set gpio0 to output mode
	*GPIO_OUT_REG &= ~(1 << 0); // Set the output value to low initially
}

void toggleGPIO_0() {
	*GPIO_OUT_REG ^= (1 << 0);
}

void suspend() {
	vTaskDelay(pdMS_TO_TICKS(5000));
}
