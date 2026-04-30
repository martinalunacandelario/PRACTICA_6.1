# README - Lector RFID con MFRC522 y ESP32

Este proyecto permite leer tarjetas o llaveros RFID (13.56 MHz) utilizando el módulo **MFRC522** conectado a una placa ESP32. El código identifica el chip del lector, muestra información de la tarjeta detectada, lee un bloque de memoria específico (bloque 4) e imprime el nombre "Martina Luna" por el puerto serie.

## Contenido

- [Requisitos](#requisitos)
- [Esquema de conexión](#esquema-de-conexión)
- [Explicación del código](#explicación-del-código)
  - [Configuración de pines y librerías](#configuración-de-pines-y-librerías)
  - [Identificación del chip](#identificación-del-chip)
  - [Función `mostrarEstadoIntegrado()`](#función-mostrarestadointegrado)
  - [Función `leerBloqueMemoria()`](#función-leerbloquememoria)
  - [Setup](#setup)
  - [Loop](#loop)
- [Salida esperada en el monitor serie](#salida-esperada-en-el-monitor-serie)
- [Notas importantes](#notas-importantes)
- [Fotos realizadas del ejercicio](#fotos-realizadas-del-ejercicio)

## Requisitos

- Placa ESP32 
- Módulo RFID RC522 (o compatible como FM17522)
- Tarjeta o llavero RFID (13.56 MHz, tipo Mifare Classic)
- Librerías Arduino:
  - `SPI.h` (incluida en el IDE)
  - `MFRC522.h` (instalar desde el Gestor de Librerías)

## Esquema de conexión

Conecta el módulo RC522 al ESP32 de la siguiente manera:

| RC522 | ESP32         |
|-------|---------------|
| SDA   | D5 (SS_PIN)   |
| SCK   | D13 (SCK)     |
| MOSI  | D11 (MOSI)    |
| MISO  | D12 (MISO)    |
| IRQ   | No conectado  |
| GND   | GND           |
| RST   | D4 (RST_PIN)  |
| 3.3V  | 3.3V          |

> **Nota:** El RC522 funciona a 3.3V, no conectes a 5V directamente. En algunos módulos se puede usar 5V con divisor de tensión, pero lo recomendado es 3.3V.

## Explicación del código

El código se divide en varias secciones clave:

### Configuración de pines y librerías

```cpp
#define RST_PIN  4
#define SS_PIN   5
MFRC522 mfrc522(SS_PIN, RST_PIN);
```

### Identificación del chip

```cpp
String identificarChip(byte versionRegisterValue) { ... }
```

Lee el registro de versión del chip y devuelve una cadena con el modelo real:

- `0x88` → FM17522 (clon chino)

- `0x90` → MFRC522 v0.0

- `0x91` → MFRC522 v1.0

- `0x92` → MFRC522 v2.0

### Función `mostrarEstadoIntegrado()`

Lee el registro de versión y comprueba si el módulo está correctamente conectado. Si el valor es `0x00` o `0xFF`, indica error de comunicación.

### Función `leerBloqueMemoria(byte bloqueAddr)`

Realiza los siguientes pasos:

1. `Autenticación` – usa la clave A por defecto (0xFF x6) para el sector correspondiente (cada sector tiene 4 bloques).

2. `Lectura` – lee 16 bytes del bloque especificado.

3. `Visualización` – muestra el contenido en ASCII (caracteres imprimibles) y en hexadecimal.

El bloque leído por defecto es el bloque 4 (sector 1, bloque 0). Se puede cambiar fácilmente modificando la variable bloqueALeer.

### Setup

- Inicializa Serial a 115200 baudios.

- Inicia SPI y el módulo RC522.

- Configura la clave por defecto (seis bytes a 0xFF).

- Realiza un diagnóstico inicial y muestra el tipo de chip detectado.

- Si no hay comunicación con el módulo, el programa se detiene indefinidamente.

### Loop

Espera a que se acerque una tarjeta. Cuando se detecta una:

1. Llama a mostrarEstadoIntegrado() (refresca el estado del lector).

2. Muestra el UID de la tarjeta.

3. Muestra el tipo de tarjeta (Mifare Classic, Mifare Ultralight, etc.).

4. Imprime el texto "Martina Luna" por el puerto serie.

5. Lee el bloque 4 (leerBloqueMemoria(4)) y muestra su contenido.

6. Finaliza la comunicación con la tarjeta.

## Salida esperada en el monitor serie

```cpp
=== Iniciando Diagnóstico del Módulo RFID ===
Valor del registro de versión: 0x92
Chip identificado: MFRC522 v2.0
=== Diagnóstico Completado. El módulo está listo. ===

Acerca una tarjeta o llavero al lector...

--- Comprobación del lector ---
Estado del integrado -> Registro Versión: 0x92
Chip identificado: MFRC522 v2.0
El módulo RFID está conectado y funcionando.
UID:  AA BB CC DD
Tipo: MIFARE 1KB
Martina Luna
Leyendo memoria de la tarjeta/llavero...
Contenido del bloque 4 (como texto): "Hola mundo!...."
(hex): 48 6F 6C 61 20 6D 75 6E 64 6F 21 00 00 00 00 00 
---

```

## Fotos realizadas del ejercicio

![Circuito Lector RFID](./images/circuito1.png)
