#include <stdint.h>

// VGA text buffer lives at memory address 0xB8000
volatile uint16_t* vga_buffer = (uint16_t*)0xB8000;
const int VGA_COLS = 80;
const int VGA_ROWS = 25;

// Helper function to combine a character and a color
uint16_t vga_entry(char c, uint8_t color) {
    return (uint16_t)c | ((uint16_t)color << 8);
}

// Color codes: (Background << 4) | Foreground
const uint8_t BLUE_DESKTOP = (1 << 4) | 15; // Blue background, White text
const uint8_t TITLE_BAR    = (7 << 4) | 0;  // Light Gray bar, Black text
const uint8_t TASKBAR      = (8 << 4) | 15; // Dark Gray bar, White text
const uint8_t START_BTN    = (2 << 4) | 15; // Green button, White text

void fill_row(int row, char c, uint8_t color) {
    for (int col = 0; col < VGA_COLS; col++) {
        vga_buffer[row * VGA_COLS + col] = vga_entry(c, color);
    }
}

void print_at(int row, int col, const char* str, uint8_t color) {
    for (int i = 0; str[i] != '\0'; i++) {
        vga_buffer[row * VGA_COLS + (col + i)] = vga_entry(str[i], color);
    }
}

extern "C" void kernel_main() {
    // 1. Paint the whole screen blue like a desktop
    for (int r = 0; r < VGA_ROWS; r++) {
        fill_row(r, ' ', BLUE_DESKTOP);
    }

    // 2. Draw a top window bar
    fill_row(2, ' ', TITLE_BAR);
    print_at(2, 4, "Welcome to macaroniOS v1.0", TITLE_BAR);

    // 3. Draw a message box inside the desktop
    print_at(5, 6, "System Status: Online", BLUE_DESKTOP);
    print_at(7, 6, "Running inside GitHub Codespaces!", BLUE_DESKTOP);

    // 4. Draw a Windows-style taskbar at the very bottom (Row 24)
    fill_row(24, ' ', TASKBAR);
    print_at(24, 0, " [Start] ", START_BTN);
    print_at(24, 11, "macaroniOS Desktop", TASKBAR);

    // Keep the OS running forever
    while (true) {
        __asm__ volatile ("hlt");
    }
}
