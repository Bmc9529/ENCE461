
#include "target.h"
#include "usb_serial.h"
#include "pacer.h"
#include "delay.h"

#include "panic.h"

#include "gpio_control.h"
#include "motor_layer.h"
#include "hat_interface.h"

#if USB_MOTOR_CONTROL
#include "direct_motor_control.h"
#endif

#define PACER_RATE 1000 // Hz eg 1ms per tick
#define LED_FLASH_RATE 1
#define COMM_RATE 20 * 2 // 20Hz comms but checks at 40Hz to avoid missing packets
#define COMM_CHANNEL_CHECK_TICK (PACER_RATE*5)  // Check the channel every 1 second, to allow changing channels with the dip switches without needing to reset the carhat.

int main (void) {

    int flash_ticks = 0;
    int comm_ticks = 0;
    int channel_check_ticks = 0;

    ugc_led_init();
    // Redirect stdio to USB serial, do before other inits so panic works
    usb_serial_stdio_init ();
    delay_ms(1000);

    printf("Starting racer...\r\n");
    fflush(stdout); // Ensure all output is sent before we start the main loop.
    printf("Motors init...\r\n");
    fflush(stdout); // Ensure all output is sent before we start the main loop.

    uml_motors_init();
    uml_motors_start();

    printf("Comms Starting...\r\n");
    fflush(stdout); // Ensure all output is sent before we start the main loop.
    uhi_comms_init();
    pacer_init (PACER_RATE);
    
#if USB_MOTOR_CONTROL
    udmc_prompt_command ();
#endif
    printf("Entering main loop...\r\n");
    fflush(stdout); // Ensure all output is sent before we start the main loop.

    while (1) {
        pacer_wait ();
        comm_ticks++;
        flash_ticks++;
        channel_check_ticks++;

        if (comm_ticks >= PACER_RATE / COMM_RATE) {
            comm_ticks = 0;
            uhi_receive_task ();
        }

        // flashing at 1Hz, so toggles at 2Hz
        if (flash_ticks >= PACER_RATE / (LED_FLASH_RATE * 2)) {
            flash_ticks = 0;

            ugc_toggle_green_led();

#if USB_MOTOR_CONTROL
            udmc_process_command ();
#endif
        }
        
        if (channel_check_ticks >= COMM_CHANNEL_CHECK_TICK) {
            channel_check_ticks = 0;
            printf("Checking radio channel...\r\n");
            check_operating_channel();
        }
    }
}
