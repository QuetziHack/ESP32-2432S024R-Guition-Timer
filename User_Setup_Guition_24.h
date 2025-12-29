/*
 * User_Setup_Guition_24.h - CONFIGURACIÓN PARA QUETZIHACK TIMER
 * Específico para placa: ESP32-2432S024R (Guition 2.4" USB-C)
 * -------------------------------------------------------------------------
 */

// --- SECCIÓN 1: DRIVER ---
#define ILI9341_DRIVER
#define TFT_WIDTH  240
#define TFT_HEIGHT 320

// --- SECCIÓN 2: PINES DE LA PANTALLA ---
// Estos pines son fijos en el hardware de la Guition 2.4
#define TFT_MISO 12
#define TFT_MOSI 13
#define TFT_SCLK 14
#define TFT_CS   15  // Chip Select de la Pantalla
#define TFT_DC    2  // Data/Command
#define TFT_RST  -1  // Reset (conectado al botón físico del ESP32)
#define TFT_BL   27  // Backlight (Coincide con tu código)

// --- SECCIÓN 3: NOTA SOBRE EL TOUCH ---
/* * IMPORTANTE: No definimos TOUCH_CS aquí. 
 * El proyecto de QuetziHack maneja el Touch de forma manual mediante 
 * el bus HSPI y los pines 33 (CS) y 36 (IRQ) directamente en el sketch.
 */

// --- SECCIÓN 4: FUENTES ---
// Habilitamos solo las necesarias para optimizar memoria
#define LOAD_GLCD  // Fuente para el botón RESET
#define LOAD_FONT2 // Fuente para textos secundarios
#define LOAD_FONT7 // FUENTE DIGITAL GIGANTE (Indispensable para el cronómetro)

// --- SECCIÓN 5: VELOCIDAD Y PROTOCOLO ---
#define SPI_FREQUENCY  40000000
#define SUPPORT_TRANSACTIONS // Permite que la pantalla y el touch compartan el bus sin errores
