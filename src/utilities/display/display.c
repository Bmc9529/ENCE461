/** @file   display.c
    @author Ben McKeown
    @date   5/5/2026
    @brief  Functions for displaying information on the OLED screen.
        *   Function names follow u for utilities followed by the module
        *   initials (e.g. ud for utilities display) followed by the function name.
*/

#include "display.h"
#include "delay.h"
#include "panic.h"
#include "pio.h"
#include "target.h"
#include "twi.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* NOTE: you must define DISPLAY_ADDRESS in target.h for this to compile. */
#ifndef DISPLAY_ADDRESS
#error DISPLAY_ADDRESS must be defined
#endif

#define DISPLAY_PAGES (DISPLAY_HEIGHT / 8U)


#if DISPLAY_ADDRESS > 0x7FU
#define DISPLAY_ADDR_7BIT ((twi_slave_addr_t)(DISPLAY_ADDRESS >> 1))
#else
#define DISPLAY_ADDR_7BIT ((twi_slave_addr_t)DISPLAY_ADDRESS)
#endif

typedef struct
{
    twi_t twi;
    twi_slave_addr_t addr;
} ssd1306_t;

static twi_cfg_t display_twi_cfg =
{
    .channel = TWI_CHANNEL_0,
    .period = TWI_PERIOD_DIVISOR (1000000), /* 1 Mhz */
    .slave_addr = 0
};

static ssd1306_t display_dev;

#define UD_DISPLAY_FRAME_COUNT 5U
#define UD_DISPLAY_FRAME_GARFIELD 0U
#define UD_DISPLAY_FRAME_FISH1 1U
#define UD_DISPLAY_FRAME_FISH2 2U
#define UD_DISPLAY_FRAME_FISH3 3U
#define UD_DISPLAY_FRAME_FISH4 4U

static uint8_t display_buffers[UD_DISPLAY_FRAME_COUNT][DISPLAY_BUFFER_SIZE];
static uint8_t *display_active_buffer = display_buffers[UD_DISPLAY_FRAME_GARFIELD];


// Unused globals removed
static uint8_t updateScreenPageIndex = 0;

bool ssd1306_write_command (ssd1306_t *dev, uint8_t command)
{
    int status = twi_master_addr_write (dev->twi, dev->addr, 0x00, 1,
                                        &command, 1);
    return status == 1;
}

// Send data
bool ssd1306_WriteData(ssd1306_t *dev, uint8_t* buffer, size_t buff_size) {
    int status = twi_master_addr_write (dev->twi, dev->addr, 0x40, 1,
                                        buffer, buff_size);
    return status == 1;
}

void ssd1306_UpdatePage(uint8_t pageIndex) {
	ssd1306_write_command(&display_dev, 0xB0 + pageIndex); // Set the current RAM page address.
	ssd1306_write_command(&display_dev, 0x00);
	ssd1306_write_command(&display_dev, 0x10);
    ssd1306_WriteData(&display_dev, &display_active_buffer[DISPLAY_WIDTH * pageIndex], DISPLAY_WIDTH);
}



static bool ssd1306_init (ssd1306_t *dev, twi_t twi, twi_slave_addr_t addr) {
    dev->twi = twi;
    dev->addr = addr;

    delay_ms (50);
    bool status = true;

    status &= ssd1306_write_command(dev,0xAE);

    // set mux ratio for a 128x64 display
    status &= ssd1306_write_command(dev, 0x20); //Set Memory Addressing Mode
    status &= ssd1306_write_command(dev, 0x00); // 00b,Horizontal Addressing Mode; 01b,Vertical Addressing Mode;
                                // 10b,Page Addressing Mode (RESET); 11b,Invalid

    status &= ssd1306_write_command(dev, 0xB0); //Set Page Start Address for Page Addressing Mode,0-7

    // if else
    status &= ssd1306_write_command(dev, 0xC0); // Mirror vertically
    // status &= ssd1306_write_command(dev, 0xC8);

    status &= ssd1306_write_command(dev, 0x00); //---set low column address
    status &= ssd1306_write_command(dev, 0x10); //---set high column address

    status &= ssd1306_write_command(dev, 0x40); //--set start line address - CHECK

    // set contrast
    const uint8_t kSetContrastControlRegister = 0x81;
    status &= ssd1306_write_command(&display_dev, kSetContrastControlRegister);
    status &= ssd1306_write_command(&display_dev, 0xFF);


    status &= ssd1306_write_command(&display_dev,0xA0); // Mirror horizontally
    // else
    // status &= ssd1306_write_command(&display_dev, 0xA1); //--set segment re-map 0 to 127 - CHECK


    status &= ssd1306_write_command(&display_dev, 0xA7); //--set inverse color
    //else
    // status &= ssd1306_write_command(&display_dev, 0xA6); //--set normal color


    status &= ssd1306_write_command(&display_dev, 0xA8); //--set multiplex ratio(1 to 64) - CHECK

    status &= ssd1306_write_command(&display_dev, 0x3F); // for 64px height

    status &= ssd1306_write_command(&display_dev, 0xA4); //0xa4,Output follows RAM content;0xa5,Output ignores RAM content

    status &= ssd1306_write_command(&display_dev, 0xD3); //-set display offset - CHECK
    status &= ssd1306_write_command(&display_dev, 0x00); //-not offset

    status &= ssd1306_write_command(&display_dev, 0xD5); //--set display clock divide ratio/oscillator frequency
    status &= ssd1306_write_command(&display_dev, 0xF0); //--set divide ratio

    status &= ssd1306_write_command(&display_dev, 0xD9); //--set pre-charge period
    status &= ssd1306_write_command(&display_dev, 0x22); //

    status &= ssd1306_write_command(&display_dev, 0xDA); //--set com pins hardware configuration - CHECK

    status &= ssd1306_write_command(&display_dev, 0x12);

    status &= ssd1306_write_command(&display_dev, 0xDB); //--set vcomh
    status &= ssd1306_write_command(&display_dev, 0x20); //0x20,0.77xVcc

    status &= ssd1306_write_command(&display_dev, 0x8D); //--set DC-DC enable
    status &= ssd1306_write_command(&display_dev, 0x14); //


    // turn display on
    status &= ssd1306_write_command(dev, 0xAF);
    return status;
}

static void ud_display_set_active_buffer(uint8_t index)
{
    if (index < UD_DISPLAY_FRAME_COUNT) {
        display_active_buffer = display_buffers[index];
    }
}

static void ud_display_fill_color_buffer(uint8_t *buffer, ud_display_color_t color)
{
    memset(buffer, (color == UD_DISPLAY_BLACK) ? 0x00 : 0xFF, DISPLAY_BUFFER_SIZE);
}

static void ud_display_set_pixel_in_buffer(uint8_t *buffer, uint8_t x, uint8_t y,
                                           ud_display_color_t color)
{
    if (x >= DISPLAY_WIDTH || y >= DISPLAY_HEIGHT) {
        return;
    }

    if (color == UD_DISPLAY_WHITE) {
        buffer[x + (y / 8U) * DISPLAY_WIDTH] |= 1 << (y % 8U);
    } else {
        buffer[x + (y / 8U) * DISPLAY_WIDTH] &= ~(1 << (y % 8U));
    }
}

static void ud_display_render_bitmap_to_buffer(uint8_t *buffer, uint8_t x, uint8_t y,
                                               const uint8_t *bitmap, uint8_t w,
                                               uint8_t h, ud_display_color_t color)
{
    int16_t byteWidth = (w + 7) / 8; // Bitmap scanline pad = whole byte
    uint8_t byte = 0;

    ud_display_fill_color_buffer(buffer, UD_DISPLAY_BLACK);
    if (x >= DISPLAY_WIDTH || y >= DISPLAY_HEIGHT) {
        return;
    }

    for (uint8_t j = 0; j < h; j++, y++) {
        for (uint8_t i = 0; i < w; i++) {
            if (i & 7U) {
                byte <<= 1;
            } else {
                byte = (*(const unsigned char *)(&bitmap[j * byteWidth + i / 8]));
            }

            if (byte & 0x80) {
                ud_display_set_pixel_in_buffer(buffer, x + i, y, color);
            }
        }
    }
}

static void ud_display_init_buffers(void)
{
    ud_display_render_bitmap_to_buffer(display_buffers[UD_DISPLAY_FRAME_GARFIELD], 0, 0,
                                       garfield_128x64, 128, 64, UD_DISPLAY_WHITE);
    ud_display_render_bitmap_to_buffer(display_buffers[UD_DISPLAY_FRAME_FISH1], 0, 0,
                                       fish1, 128, 64, UD_DISPLAY_WHITE);
    ud_display_render_bitmap_to_buffer(display_buffers[UD_DISPLAY_FRAME_FISH2], 0, 0,
                                       fish2, 128, 64, UD_DISPLAY_WHITE);
    ud_display_render_bitmap_to_buffer(display_buffers[UD_DISPLAY_FRAME_FISH3], 0, 0,
                                       fish3, 128, 64, UD_DISPLAY_WHITE);
    ud_display_render_bitmap_to_buffer(display_buffers[UD_DISPLAY_FRAME_FISH4], 0, 0,
                                       fish4, 128, 64, UD_DISPLAY_WHITE);
}



void ud_display_init (void) {
    twi_t display_twi;

    pio_config_set (ACC_POWER_EN, PIO_OUTPUT_HIGH);
    delay_ms (100);
    display_twi = twi_init (&display_twi_cfg);

    if (! display_twi)
        panic_message("Failed to initialize TWI for display", PANIC_LEVEL_ERROR);

    if (! ssd1306_init (&display_dev, display_twi, DISPLAY_ADDR_7BIT))
        panic_message("Failed to initialize SSD1306 display", PANIC_LEVEL_ERROR);

    ud_display_init_buffers();
    ud_display_set_active_buffer(UD_DISPLAY_FRAME_GARFIELD);
    ud_display_update();

    delay_ms(50);
    ud_display_garfield();
    delay_ms(2000);

    ud_rotate_fish();
}

void ud_display_update (void) {
    // Address the full screen and stream all bytes in one transfer.
    ssd1306_write_command(&display_dev, 0x21); // Set column address
    ssd1306_write_command(&display_dev, 0x00); // Column start
    ssd1306_write_command(&display_dev, DISPLAY_WIDTH - 1U); // Column end
    ssd1306_write_command(&display_dev, 0x22); // Set page address
    ssd1306_write_command(&display_dev, 0x00); // Page start
    ssd1306_write_command(&display_dev, DISPLAY_PAGES - 1U); // Page end

    ssd1306_WriteData(&display_dev, display_active_buffer, DISPLAY_BUFFER_SIZE);
}



/* Fill the whole screen with the given color */
void ud_display_fill_color(ud_display_color_t color) {
    ud_display_fill_color_buffer(display_active_buffer, color);
}

void ud_display_draw_pixel (uint8_t x, uint8_t y, ud_display_color_t color)
{
    ud_display_set_pixel_in_buffer(display_active_buffer, x, y, color);

        
}


void ud_display_draw_bitmap (uint8_t x, uint8_t y, const uint8_t *bitmap,
                             uint8_t w, uint8_t h, ud_display_color_t color)
{
    ud_display_render_bitmap_to_buffer(display_active_buffer, x, y, bitmap, w, h, color);
}


void ud_display_garfield(void) {
    ud_display_set_active_buffer(UD_DISPLAY_FRAME_GARFIELD);
    ud_display_update();
}

void ud_rotate_fish(void) {
    ud_display_set_active_buffer(UD_DISPLAY_FRAME_FISH1);
    ud_display_update();
    delay_ms(500);

    ud_display_set_active_buffer(UD_DISPLAY_FRAME_FISH2);
    ud_display_update();
    delay_ms(500);

    ud_display_set_active_buffer(UD_DISPLAY_FRAME_FISH3);
    ud_display_update();
    delay_ms(500);

    ud_display_set_active_buffer(UD_DISPLAY_FRAME_FISH4);
    ud_display_update();
    delay_ms(500);
}

void ud_step_fish_frame(void)
{
    static uint8_t fish_frame_index = 0;
    static const uint8_t fish_frames[] = {
        UD_DISPLAY_FRAME_FISH1,
        UD_DISPLAY_FRAME_FISH2,
        UD_DISPLAY_FRAME_FISH3,
        UD_DISPLAY_FRAME_FISH4
    };

    ud_display_set_active_buffer(fish_frames[fish_frame_index]);
    ud_display_update();

    fish_frame_index = (fish_frame_index + 1U) % (sizeof(fish_frames) / sizeof(fish_frames[0]));
}


void ud_profile_display(void) {
    pio_config_set (LED_STATUS_PIO, PIO_OUTPUT_LOW);
    pio_config_set (LED_ERROR_PIO, PIO_OUTPUT_LOW);

    for (int i = 0; i < 50; i++) {
        pio_config_set (PWMH3, PIO_OUTPUT_HIGH);
        ud_display_garfield();
        ud_display_update();
        pio_config_set (PWMH3, PIO_OUTPUT_LOW);
        delay_ms(20);
    }
}