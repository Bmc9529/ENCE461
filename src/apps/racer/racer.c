
#include "target.h"
#include "usb_serial.h"
#include "pacer.h"
#include "delay.h"
#include "button.h"

#include "panic.h"

#include "gpio_control.h"
#include "motor_layer.h"
#include "hat_interface.h"
#include "power.h"

#include "display.h"

#if USB_MOTOR_CONTROL
#include "direct_motor_control.h"
#endif

#define PACER_RATE 1000 // Hz eg 1ms per tickB
#define LED_FLASH_RATE 1 // Hz
#define COMM_RATE 100 // 20Hz comms but checks at 100Hz to avoid missing packets
#define COMM_CHANNEL_CHECK_TICK (PACER_RATE*5)  // Check the channel every 1 second, to allow changing channels with the dip switches without needing to reset the carhat.
#define POWER_CHECK_RATE 5 // Hz
#define MOTOR_CONTROL_RATE 50
#define LED_TAPE_TASK_RATE 5 // Hz
#define FISH_ANIMATION_RATE 4 // Hz, How fast the fish rotates

#define BUTTON_POLL_RATE 100

/* Define button configuration.  */
static const button_cfg_t button1_cfg =
{
    .pio = BUMPER_SW
};

static const button_cfg_t button1_lp_cfg =
{
    .pio = BUTTON_PIO
};

void init_hardware(void) {
    // Sets all pins to a safe active state, eg output low to save power and avoid floating inputs. 
    // Should be done before any other init. So that it can be overridden.
    ugc_pins_init();

    delay_ms(100); // Just to make sure everything is stable before we start doing things. Also gives us a chance to see the initial LED state before we start flashing them.
    led_tape_init();
    ugc_led_init();
    // Redirect stdio to USB serial, do before other inits so panic works
    ugc_set_green_led(true);
    usb_serial_stdio_init ();
    // just to make it look alive
    delay_ms(500);
    ugc_set_green_led(false);
    ugc_set_red_led(true);
    delay_ms(500);
    ugc_set_red_led(false);
    ugc_set_green_led(false);
    delay_ms(2500); // Delay for CDC enumeration.
    printf("Starting racer...\r\n");

    delay_ms(50);
    printf("Motors init...\r\n");
    uml_motors_init(MOTOR_CONTROL_RATE);
    uml_motors_start();

    delay_ms(50);
    printf("Comms Starting...\r\n");
    uhi_comms_init();

    delay_ms(50);
    printf("Battery Voltage Detection Starting...\r\n");
    up_battery_detect_init();

    delay_ms(50);
    pacer_init (PACER_RATE);
#if USB_MOTOR_CONTROL
    udmc_prompt_command ();
#endif
    panic_message("Racer initialized successfully", PANIC_LEVEL_INFO);
    delay_ms(50);
    ud_display_init();
    delay_ms(50);
    printf("Display Initialized\r\n");

    printf("Entering main loop...\r\n\n");
    delay_ms(200);
}

int main (void) {
    int flash_ticks = 0;
    int comm_ticks = 0;
    int channel_check_ticks = 0;
    int power_check_ticks = 0;
    int motor_control_ticks = 0;
    int led_tape_ticks = 0;
    int fish_animation_ticks = 0;
    bool bumper_pause = false;
    int bumper_cooldown_ticks = 0;

    bool low_power_mode = false;
    bool lp_button_pressed = false;

    button_t button1;
    button_t button1_lp;
    // Initialise hardware and peripherals. 
    //if you want any init add it in here or after this function as it sets pins to defaults states.
    init_hardware();

    /* Initialise button.  */
    button1 = button_init (&button1_cfg);
    button_poll_count_set (BUTTON_POLL_COUNT (BUTTON_POLL_RATE));
    button1_lp = button_init (&button1_lp_cfg);
    button_poll_count_set (BUTTON_POLL_COUNT (BUTTON_POLL_RATE));

    while (1) {
        pacer_wait ();
        flash_ticks++;
        power_check_ticks++;
        

        if (!low_power_mode) {
            motor_control_ticks++;
            channel_check_ticks++;
            comm_ticks++;
            led_tape_ticks++;

            if (fish_animation_ticks >= PACER_RATE / FISH_ANIMATION_RATE) {
                fish_animation_ticks = 0;
                ud_step_fish_frame();
            }

            if (bumper_pause) {
                bumper_cooldown_ticks++;
                fish_animation_ticks++;
                if (bumper_cooldown_ticks >= PACER_RATE * 5) {
                    bumper_cooldown_ticks = 0;
                    fish_animation_ticks = 0;
                    bumper_pause = false;
                    uml_motors_start();
                    ud_display_garfield();
                    led_tape_set_mode_rainbow();
                    printf("Resume Motor Ctrl\r\n");
                }
            }

            if (comm_ticks >= PACER_RATE / COMM_RATE) {
                comm_ticks = 0;
                uhi_receive_task ();
            }

            if (led_tape_ticks >= PACER_RATE / LED_TAPE_TASK_RATE) {
                led_tape_ticks = 0;
                led_tape_task();
            }

            if (motor_control_ticks >= PACER_RATE / MOTOR_CONTROL_RATE) {
                motor_control_ticks = 0;
                if (!bumper_pause) {
                    uml_motor_task ();
                }
            }

            if (channel_check_ticks >= COMM_CHANNEL_CHECK_TICK) {
                channel_check_ticks = 0;
                printf("Checking radio channel...\r\n");
                check_operating_channel();
            }

            button_poll (button1);
            if (button_pushed_p (button1)) {
                uhi_transmit_task();
                uml_motors_stop();
                led_tape_set_mode_red();
                bumper_pause = true;
                bumper_cooldown_ticks = 0;
                printf("BUMPER PRESSED\r\n");
            }
        }

        // flashing at 1Hz, so toggles at 2Hz
        if (flash_ticks >= PACER_RATE / (LED_FLASH_RATE * 2) && !lp_button_pressed) {
            flash_ticks = 0;

            ugc_toggle_green_led();

#if USB_MOTOR_CONTROL
            if (!low_power_mode) {
                udmc_process_command ();
            }
#endif
        }
        
        if (power_check_ticks >= PACER_RATE / POWER_CHECK_RATE && !lp_button_pressed) {
            power_check_ticks = 0;
            if (up_battery_detect_task() == LOW_POWER_MODE_ON) {
                low_power_mode = true;
                printf("Low Power Mode ON\r\n");
            } else {
                low_power_mode = false;
                printf("Low Power Mode OFF\r\n");
            }
        }

        if (!low_power_mode || lp_button_pressed) {
            button_poll (button1_lp);
            if (button_pushed_p (button1_lp)) {
                if (low_power_mode) {
                    lp_button_pressed = false;
                    up_low_power_mode(false);
                    low_power_mode = false;
                    printf("Low Power Mode OFF (button)\r\n");
                } else {
                    ugc_set_green_led(false);
                    ugc_set_red_led(false);

                    lp_button_pressed = true;
                    up_low_power_mode(true);
                    low_power_mode = true;
                    printf("Low Power Mode ON (button)\r\n");
                }
            }
        }
    }
}
