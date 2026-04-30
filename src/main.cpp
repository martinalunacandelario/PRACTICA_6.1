// Incluye las librerías necesarias
#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>

// ================= CONFIGURACIÓN DE PINES =================
#define RST_PIN  4   // Pin de RESET del RC522
#define SS_PIN   5   // Pin SDA (Chip Select) para RFID
// ==========================================================

// Instancia del objeto MFRC522
MFRC522 mfrc522(SS_PIN, RST_PIN);

// Clave por defecto de fábrica (6 bytes con valor 0xFF)
MFRC522::MIFARE_Key key;

// ================= IDENTIFICACIÓN DEL CHIP =================
String identificarChip(byte versionRegisterValue) {
    switch (versionRegisterValue) {
        case 0x88: return "FM17522 (clone de Fudan Semiconductor)";
        case 0x90: return "MFRC522 v0.0";
        case 0x91: return "MFRC522 v1.0";
        case 0x92: return "MFRC522 v2.0";
        default:   return "Desconocido (posiblemente un clon no soportado)";
    }
}

// ===== FUNCIÓN: mostrar estado del integrado =====
void mostrarEstadoIntegrado() {
    byte version = mfrc522.PCD_ReadRegister(mfrc522.VersionReg);
    Serial.print("Estado del integrado -> Registro Versión: 0x");
    Serial.println(version, HEX);
    
    if (version == 0x00 || version == 0xFF) {
        Serial.println("ERROR: El módulo RFID NO está conectado correctamente.");
        Serial.println("Revisa las conexiones (VCC, GND, MOSI, MISO, SCK, SDA, RST).");
    } else {
        Serial.print("Chip identificado: ");
        Serial.println(identificarChip(version));
        Serial.println("El módulo RFID está conectado y funcionando.");
    }
}

// ===== FUNCIÓN: leer un bloque de memoria (16 bytes) y mostrar su contenido como texto =====
void leerBloqueMemoria(byte bloqueAddr) {
    byte buffer[18];          // Buffer para lectura (máximo 18 bytes, pero solo 16 son datos)
    byte tam = sizeof(buffer);
    
    // Autenticación con la Key A del sector correspondiente (bloqueAddr / 4 = sector)
    MFRC522::StatusCode status = (MFRC522::StatusCode) mfrc522.PCD_Authenticate(
        MFRC522::PICC_CMD_MF_AUTH_KEY_A, bloqueAddr, &key, &(mfrc522.uid));
    if (status != MFRC522::STATUS_OK) {
        Serial.print("Error de autenticación para lectura del bloque: ");
        Serial.println(mfrc522.GetStatusCodeName(status));
        return;
    }
    
    // Leer el bloque
    status = (MFRC522::StatusCode) mfrc522.MIFARE_Read(bloqueAddr, buffer, &tam);
    if (status != MFRC522::STATUS_OK) {
        Serial.print("Error de lectura: ");
        Serial.println(mfrc522.GetStatusCodeName(status));
        return;
    }
    
    // Mostrar el contenido como caracteres ASCII (solo los imprimibles)
    Serial.print("Contenido del bloque ");
    Serial.print(bloqueAddr);
    Serial.print(" (como texto): \"");
    for (byte i = 0; i < 16; i++) {
        if (buffer[i] >= 32 && buffer[i] <= 126) {
            Serial.write(buffer[i]);   // Imprime el carácter
        } else {
            Serial.print(".");          // Carácter no imprimible
        }
    }
    Serial.println("\"");
    
    // Opcional: mostrar en hexadecimal
    Serial.print("(hex): ");
    for (byte i = 0; i < 16; i++) {
        if (buffer[i] < 0x10) Serial.print("0");
        Serial.print(buffer[i], HEX);
        Serial.print(" ");
    }
    Serial.println();
}

// ================= SETUP =================
void setup() {
    Serial.begin(115200);
    while (!Serial);
    SPI.begin();
    mfrc522.PCD_Init();
    delay(4);
    
    // Inicializar la clave por defecto (6 bytes a 0xFF)
    for (byte i = 0; i < 6; i++) {
        key.keyByte[i] = 0xFF;
    }
    
    // Diagnóstico inicial
    Serial.println("\n=== Iniciando Diagnóstico del Módulo RFID ===");
    byte version = mfrc522.PCD_ReadRegister(mfrc522.VersionReg);
    Serial.print("Valor del registro de versión: 0x");
    Serial.println(version, HEX);
    if (version == 0x00 || version == 0xFF) {
        Serial.println("ERROR CRÍTICO: No se puede comunicar con el módulo.");
        while (1) delay(1000);
    }
    Serial.print("Chip identificado: ");
    Serial.println(identificarChip(version));
    mfrc522.PCD_DumpVersionToSerial();
    Serial.println("=== Diagnóstico Completado. El módulo está listo. ===\n");
    Serial.println("Acerca una tarjeta o llavero al lector...");
}

// ================= LOOP =================
void loop() {
    // Verificar si hay una nueva tarjeta/llavero
    if (!mfrc522.PICC_IsNewCardPresent()) return;
    if (!mfrc522.PICC_ReadCardSerial()) return;
    
    // ---- 1. Mostrar estado del integrado ----
    Serial.println("\n--- Comprobación del lector ---");
    mostrarEstadoIntegrado();
    
    // ---- 2. Mostrar UID ----
    Serial.print("UID: ");
    for (byte i = 0; i < mfrc522.uid.size; i++) {
        if (mfrc522.uid.uidByte[i] < 0x10) Serial.print(" 0");
        else Serial.print(" ");
        Serial.print(mfrc522.uid.uidByte[i], HEX);
    }
    Serial.println();
    
    // ---- 3. Mostrar tipo de tarjeta ----
    MFRC522::PICC_Type piccType = mfrc522.PICC_GetType(mfrc522.uid.sak);
    Serial.print("Tipo: ");
    Serial.println(mfrc522.PICC_GetTypeName(piccType));
    
    // ---- 4. Mostrar el nombre "Martina Luna" por pantalla ----
    Serial.println("Martina Luna");
    
    // ---- 5. Leer el bloque 4 (sector 1, bloque 0) y mostrar su contenido ----
    // Dirección absoluta del bloque = sector*4 + bloqueEnSector = 1*4 + 0 = 4
    byte bloqueALeer = 4;
    Serial.println("Leyendo memoria de la tarjeta/llavero...");
    leerBloqueMemoria(bloqueALeer);
    
    // Separador visual final
    Serial.println("---");
    
    // Detener comunicación con la tarjeta actual
    mfrc522.PICC_HaltA();
    // No es necesario PCD_StopCrypto1() porque no se quedó encriptado
}