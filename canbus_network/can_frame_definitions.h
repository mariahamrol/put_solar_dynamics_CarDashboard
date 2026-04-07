#ifndef CAN_FRAME_DEFINITIONS_H
#define CAN_FRAME_DEFINITIONS_H

#include <cstdint>

// CAN Message IDs - zgodnie z dokumentacją projektu ECO SHELL MARATHON
namespace CANMessageIDs {
    // Wiadomości krytyczne
    constexpr uint32_t BRAKE_FAULT = 0x010;        // Błędy hamulca (KRYTYCZNY)
    constexpr uint32_t E_STOP = 0x020;             // E-stop (KRYTYCZNY)
    constexpr uint32_t BATTERY_TEMP = 0x030;       // Temperatura baterii (KRYTYCZNY)
    constexpr uint32_t ENGINE_FAULT = 0x040;       // Błędy silnika (KRYTYCZNY)
    constexpr uint32_t INVERTER_FAULT = 0x060;     // Błędy falownika (KRYTYCZNY)
    
    // Wiadomości wysokiego priorytetu
    constexpr uint32_t SPEED = 0x250;              // Odczyt prędkości (WYSOKI)
    constexpr uint32_t GAS_PEDAL_FAULT = 0x310;    // Błędy pedału gazu (WYSOKI)
    
    // Wiadomości funkcjonalne
    constexpr uint32_t ENCODER_READ = 0x410;       // Odczyt z enkodera (FUNKCJONALNY)
    constexpr uint32_t MOTOR_TEMP = 0x420;         // Pomiar temperatury silnika (FUNKCJONALNY)
    constexpr uint32_t POWER_TEMP = 0x450;         // Temperatura sekcji mocy (FUNKCJONALNY)
    constexpr uint32_t BATTERY_VOLTAGE = 0x460;    // Pomiar napięcia baterii (FUNKCJONALNY)
    constexpr uint32_t BATTERY_CURRENT = 0x470;    // Pomiary prądu baterii (FUNKCJONALNY)
    constexpr uint32_t BATTERY_SOC = 0x480;        // Poziom naładowania (FUNKCJONALNY)
    constexpr uint32_t DASHBOARD_FAULT = 0x500;    // Błędy dashboardu (FUNKCJONALNY)
    
    // Wiadomości niskiego priorytetu
    constexpr uint32_t TELEMETRY_FAULT = 0x700;    // Błędy telemetrii (NISKI)
}

// Struktury danych CAN

// Prędkość pojazdu
struct CANSpeed {
    uint16_t speed_kmh;  // Prędkość w km/h
};

// Napięcie baterii
struct CANBatteryVoltage {
    float voltage;  // Napięcie w V
};

// Prąd baterii
struct CANBatteryCurrent {
    float current;  // Prąd w A
};

// Temperatura baterii
struct CANBatteryTemp {
    float temperature;  // Temperatura w °C
};

// Stan naładowania baterii
struct CANBatterySOC {
    uint8_t soc;  // Stan naładowania w %
};

// Temperatura silnika
struct CANMotorTemp {
    float temperature;  // Temperatura w °C
};

// Błędy - każdy jako osobna wiadomość z flagami
struct CANFaultStatus {
    uint8_t fault_code;  // Kod błędu lub flagi
};

// E-Stop
struct CANEStop {
    bool active;  // true = e-stop aktywny
};

// Kierunek jazdy
struct CANDirection {
    uint8_t direction;  // 0 = neutral, 1 = forward, 2 = reverse
};

// Enkoder
struct CANEncoder {
    uint32_t count;  // Liczba impulsów
};

#endif // CAN_FRAME_DEFINITIONS_H
