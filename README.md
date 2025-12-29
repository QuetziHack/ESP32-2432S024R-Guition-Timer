# ESP32-2432S024R-Guition-Timer ⏱️

### Por QuetziHack

Este repositorio contiene un cronómetro de alta precisión optimizado para la placa **ESP32-2432S024R (Guition 2.4" CYD)**.

## 🔍 El Origen: Ingeniería Inversa

Este software no nació de un manual, sino de un análisis profundo de hardware. La placa **Guition 2.4"** es conocida en la comunidad por ser un "clon" difícil de configurar, ya que sus pines no coinciden con los esquemáticos estándar de las pantallas CYD de 2.8".

**Logros del análisis técnico:**

* **Descubrimiento del Bus:** Identificación del bus **HSPI** como el canal correcto para el Touch.
* **Mapeo de Pines:** Localización del pin **IRQ 36** (Interrupción) y **CS 33**, esenciales para una respuesta táctil inmediata.
* **Sincronización de Bus:** Implementación de un sistema de transacciones para que el controlador **ILI9341** (pantalla) y el **XPT2046** (touch) compartan líneas de datos sin colisiones ni latencia.

## ✨ Características de Competición

Diseñado bajo el estándar de **Speed-Stacking**, este timer ofrece una respuesta profesional:

* **Lógica Inversa de Inicio:** El conteo no empieza al presionar, sino al **soltar** la pantalla (Start on Release), eliminando el tiempo de arrastre del dedo.
* **Parada de Emergencia:** Detención por interrupción de hardware al contacto más leve.
* **Visualización Digital:** Formato `00:00.00` con centésimas de segundo reales, usando fuentes digitales de alto contraste.

## 🛠️ Especificaciones de Hardware

Para replicar este proyecto, se determinó el siguiente pinout mediante pruebas de señal:

| Periférico | Pin | Función |
| --- | --- | --- |
| **TOUCH_CS** | 33 | Chip Select del Touch |
| **TOUCH_IRQ** | 36 | Interrupción de presión (Crítico para latencia) |
| **TFT_BL** | 27 | Control PWM de Retroiluminación |
| **SPI_SCLK** | 14 | Clock compartido |
| **SPI_MISO** | 12 | Master In Slave Out |
| **SPI_MOSI** | 13 | Master Out Slave In |

## 📦 Instalación

1. **Librerías:** Necesitas `TFT_eSPI` y `XPT2046_Touchscreen`.
2. **Configuración:** En la raíz del repo encontrarás el archivo `User_Setup_Guition_24.h`. Úsalo para configurar tu librería `TFT_eSPI`.
3. **Código:** Carga el Sketch contenido en la carpeta principal.

## ⚖️ Licencia (GNU GPL v3)

Este proyecto es **Software Libre**. Elegí la licencia **GNU GPL v3** para asegurar que este conocimiento de ingeniería inversa permanezca abierto. Si mejoras el código o lo integras en otro proyecto, **debes compartir tus mejoras bajo esta misma licencia**.

---

**Desarrollado con pasión por QuetziHack.** 🚀

*Si este análisis te ahorró horas de frustración con tu placa Guition, ¡regálame una estrella ⭐!*


