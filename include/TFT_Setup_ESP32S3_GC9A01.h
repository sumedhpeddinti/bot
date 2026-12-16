// TFT_eSPI setup for 1.28-inch Circular TFT V1.0 (240x240 GC9A01, 7-pin SPI, no BLK pin)
// Wired to conflict-free GPIOs on ESP32-S3 N16R8 (avoids OPI PSRAM pins GPIO26-37)

#define GC9A01_DRIVER
#define TFT_WIDTH  240
#define TFT_HEIGHT 240

#define TFT_MISO -1
#define TFT_MOSI 11
#define TFT_SCLK 12
#define TFT_CS   10
#define TFT_DC   9
#define TFT_RST  14

#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_GFXFF

// 27 MHz is super reliable over DuPont jumper wires (~29 FPS).
// If using very short connections, you can raise this to 40000000 or 80000000.
#define SPI_FREQUENCY  27000000
