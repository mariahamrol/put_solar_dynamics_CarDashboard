# PUT Solar Dynamics - Dashboard Pojazdu

Dashboard dla pojazdu Solar Dynamics z komunikacją CAN bus.

## Struktura Projektu

```
├── canbus_network/          # Warstwa CAN - SocketCAN
│   ├── can_receiver.h/cpp   # Odbieranie danych z CAN
│   └── can_frame_definitions.h  # Definicje ID CAN i struktur
├── network_controller/      # Warstwa pośrednicząca
│   ├── vehicle_data_model.h/cpp     # Model danych Qt
│   ├── network_controller.h/cpp     # Kontroler komunikacji
│   └── data_simulator.h/cpp         # Symulator dla testów
└── GUI/                     # Interfejs Qt/QML
    ├── main.cpp
    ├── Main.qml
    ├── *.qml                # Komponenty GUI
    └── CMakeLists.txt
```

## Wymagania

### Sprzęt
- Raspberry Pi (3B+ lub nowszy)
- CAN Hat (np. Waveshare 2-Channel)
- Wyświetlacz

### Oprogramowanie
- **Qt 5.12+** (zainstalowane na Raspberry Pi)
- Linux z SocketCAN
- CMake 3.16+
- C++17

## Kompilacja

```bash
cd GUI
mkdir build && cd build
cmake ..
cmake --build . -j4
```

## Uruchomienie

### Tryb normalny (z CAN Hat):
```bash
./appdashboard_qml --interface can0
```

### Tryb demo (bez hardware'u):
```bash
./appdashboard_qml --demo
```

## Protokół CAN

Dashboard odbiera następujące wiadomości CAN:

| ID CAN | Priorytet | Nazwa | Dane |
|--------|-----------|-------|------|
| 0x010 | KRYTYCZNY | BRAKE_FAULT | uint8_t fault_code |
| 0x020 | KRYTYCZNY | E_STOP | bool active |
| 0x030 | KRYTYCZNY | BATTERY_TEMP | float temperature |
| 0x040 | KRYTYCZNY | ENGINE_FAULT | uint8_t fault_code |
| 0x060 | KRYTYCZNY | INVERTER_FAULT | uint8_t fault_code |
| 0x250 | WYSOKI | SPEED | uint16_t speed_kmh |
| 0x310 | WYSOKI | GAS_PEDAL_FAULT | uint8_t fault_code |
| 0x420 | FUNKCJONALNY | MOTOR_TEMP | float temperature |
| 0x460 | FUNKCJONALNY | BATTERY_VOLTAGE | float voltage |
| 0x470 | FUNKCJONALNY | BATTERY_CURRENT | float current |
| 0x480 | FUNKCJONALNY | BATTERY_SOC | uint8_t soc |
| 0x500 | FUNKCJONALNY | DASHBOARD_FAULT | uint8_t fault_code |
| 0x700 | NISKI | TELEMETRY_FAULT | uint8_t fault_code |

## Konfiguracja CAN (Raspberry Pi)

```bash
# Włączenie interfejsu CAN
sudo ip link set can0 type can bitrate 500000
sudo ip link set up can0

# Weryfikacja
candump can0
```

## Dostosowanie do Qt5 vs Qt6

Projekt został dostosowany do **Qt 5** (domyślnie na Raspberry Pi OS).
- Użyto Qt5::Quick, Qt5::Qml, Qt5::Core
- Zasoby QML przez qml.qrc
- ładowanie: `qrc:/Main.qml`

## Autorzy

PUT Solar Dynamics - Koło Naukowe

## Architektura Projektu

Projekt składa się z trzech głównych warstw:

### 1. **canbus_network** - Warstwa CAN
Odpowiedzialna za niskopoziomową komunikację z CAN Hat przez SocketCAN:
- `can_receiver.h/cpp` - Klasa odbierająca dane z interfejsu CAN
- `can_frame_definitions.h` - Definicje ID wiadomości i struktur danych CAN

**Funkcje:**
- Odbieranie surowych ramek CAN z interfejsu (np. can0)
- Parsowanie ramek według protokołu projektu
- Emitowanie sygnałów Qt z odebranymi danymi

### 2. **network_controller** - Warstwa Pośrednicząca
Kontroler łączący warstwę CAN z GUI:
- `vehicle_data_model.h/cpp` - Model danych pojazdu (Q_PROPERTY based)
- `network_controller.h/cpp` - Główny kontroler zarządzający przepływem danych

**Funkcje:**
- Odbieranie sygnałów z CANReceiver
- Walidacja i filtrowanie danych
- Aktualizacja modelu danych dla GUI
- Zarządzanie cyklem życia komunikacji

### 3. **GUI** - Warstwa Prezentacji
Interfejs użytkownika w Qt/QML:
- `Main.qml` - Główny widok dashboardu
- `Speedometer.qml` - Prędkościomierz
- `Battery.qml` - Wskaźnik baterii
- `TemperatureGauge.qml` - Wskaźnik temperatury
- `ComponentInfo.qml` - Informacje o komponentach
- `WarningIndicator.qml` - Wskaźniki ostrzegawcze

## Wymagania

### Sprzęt
- Raspberry Pi (zalecane 3B+ lub nowszy)
- CAN Hat (np. Waveshare 2-Channel CAN Hat)
- Wyświetlacz kompatybilny z Raspberry Pi

**💡 Uwaga**: Możesz testować projekt bez hardware'u używając **trybu demo**! Zobacz [DEMO_MODE.md](DEMO_MODE.md)

### Oprogramowanie
- Linux (Raspberry Pi OS) lub WSL2 (dla rozwoju)
- Qt 6.8 lub nowszy
- CMake 3.16 lub nowszy
- Sterowniki SocketCAN (wbudowane w jądro Linux)

## Konfiguracja CAN Bus na Raspberry Pi

### 1. Instalacja sterowników MCP2515 (dla większości CAN Hat)

Edytuj `/boot/config.txt`:
```bash
sudo nano /boot/config.txt
```

Dodaj na końcu pliku:
```
dtparam=spi=on
dtoverlay=mcp2515-can0,oscillator=12000000,interrupt=25
dtoverlay=spi-bcm2835
```

### 2. Konfiguracja interfejsu CAN

Po restarcie, skonfiguruj interfejs:
```bash
sudo ip link set can0 type can bitrate 500000
sudo ip link set can0 up
```

Aby interfejs uruchamiał się automatycznie, utwórz `/etc/systemd/network/80-can.network`:
```
[Match]
Name=can0

[CAN]
BitRate=500000
```

### 3. Testowanie (opcjonalne)

Instalacja narzędzi testowych:
```bash
sudo apt-get install can-utils
```

Nasłuchiwanie na CAN:
```bash
candump can0
```

Wysyłanie testowej ramki:
```bash
cansend can0 100#0032
```

## Kompilacja Projektu

### Na Raspberry Pi:

1. Instalacja Qt:
```bash
sudo apt-get update
sudo apt-get install qt6-base-dev qt6-declarative-dev cmake build-essential
```

2. Kompilacja:
```bash
cd put_solar_dynamics_CarDashboard
mkdir build
cd build
cmake ../GUI
cmake --build .
```

3. Uruchomienie:
```bash
./appdashboard_qml
```

### Cross-compilation (opcjonalnie)

Dla developerów pracujących na PC, można skonfigurować cross-compilation dla Raspberry Pi.

## Testowanie Projektu

### 🎮 Tryb Demo (Bez Hardware'u) - ZALECANE dla Rozwoju

**Najłatwiejszy sposób na testowanie bez Raspberry Pi i CAN Hat!**

```bash
cd GUI/build
./appdashboard_qml --demo
```

Tryb demo symuluje wszystkie dane pojazdu lokalnie:
- ✅ Działa na Windows/Linux/WSL
- ✅ Nie wymaga CAN Hat ani vcan
- ✅ Realistyczne wzorce danych (prędkość, bateria, usterki)
- ✅ Częstotliwość 10 Hz

**Szczegóły**: Zobacz [DEMO_MODE.md](DEMO_MODE.md)

### 🔧 Virtual CAN (vcan0) - Dla Zaawansowanych

Do testowania komunikacji CAN bez hardware'u:

```bash
# Załadowanie modułu vcan
sudo modprobe vcan

# Utworzenie wirtualnego interfejsu
sudo ip link add dev vcan0 type vcan
sudo ip link set up vcan0

# Uruchomienie aplikacji z vcan0
./appdashboard_qml --interface vcan0
```

Następnie w innym terminalu możesz wysyłać ramki testowe:
```bash
# Skrypt testowy
bash ../test_can_communication.sh vcan0
```

Symulacja danych:
```bash
# Prędkość 50 km/h
cansend vcan0 250#0032

# Temperatura baterii 35.5°C
cansend vcan0 030#00000E42

# Stan baterii 75%
cansend vcan0 480#4B

# Błąd hamulca
cansend vcan0 010#01

# E-Stop
cansend vcan0 020#01
```

## Protokół CAN

### ID Wiadomości (zgodnie z dokumentacją projektu ECO SHELL MARATHON):

**Wiadomości krytyczne:**
- `0x010` - Błędy hamulca
- `0x020` - E-stop
- `0x030` - Temperatura baterii
- `0x040` - Błędy silnika
- `0x060` - Błędy falownika

**Wiadomości wysokiego priorytetu:**
- `0x250` - Prędkość pojazdu
- `0x310` - Błędy pedału gazu

**Wiadomości funkcjonalne:**
- `0x420` - Temperatura silnika
- `0x460` - Napięcie baterii
- `0x470` - Prąd baterii
- `0x480` - Poziom naładowania (SOC)

**Wiadomości niskiego priorytetu:**
- `0x610` - Kierunek jazdy
- `0x700` - Błędy telemetrii

Pełna dokumentacja w [CAN_PROTOCOL.md](CAN_PROTOCOL.md) i [CAN_ID_MAP.md](CAN_ID_MAP.md).

## Struktura Przepływu Danych

```
CAN Bus (Interfejs can0)
    ↓
CANReceiver (canbus_network)
    ↓ (Qt Signals)
NetworkController (network_controller)
    ↓
VehicleDataModel (network_controller)
    ↓ (Q_PROPERTY bindings)
GUI/QML (Main.qml + komponenty)
```

## Rozwój Projektu

### Dodawanie nowych wiadomości CAN:

1. Dodaj ID w `can_frame_definitions.h`:
```cpp
constexpr uint32_t NEW_MESSAGE = 0x400;
```

2. Dodaj strukturę danych:
```cpp
struct CANNewMessage {
    float value;
};
```

3. Dodaj sygnał w `can_receiver.h`:
```cpp
void newMessageReceived(float value);
```

4. Dodaj parsowanie w `can_receiver.cpp`:
```cpp
case CANMessageIDs::NEW_MESSAGE:
    // parsowanie...
    emit newMessageReceived(value);
    break;
```

5. Dodaj property w `vehicle_data_model.h`:
```cpp
Q_PROPERTY(qreal newValue READ newValue WRITE setNewValue NOTIFY newValueChanged)
```

6. Połącz w `network_controller.cpp`:
```cpp
connect(m_canReceiver, &CANReceiver::newMessageReceived,
        this, &NetworkController::onNewMessageReceived);
```

7. Użyj w QML:
```qml
Text {
    text: vehicleData.newValue
}
```

## Rozwiązywanie Problemów

### CAN interface nie działa:
```bash
# Sprawdź czy interfejs jest widoczny
ip link show can0

# Sprawdź logi kernela
dmesg | grep -i can

# Sprawdź czy moduł jest załadowany
lsmod | grep can
```

### Brak komunikacji:
- Sprawdź okablowanie CAN Hat
- Zweryfikuj bitrate (musi być zgodny z innymi urządzeniami)
- Sprawdź terminatory CAN (120Ω na końcach magistrali)

### GUI nie pokazuje danych:
- Włącz debug w kodzie: ustaw `QT_LOGGING_RULES="*.debug=true"`
- Sprawdź połączenie sygnałów/slotów
- Zweryfikuj czy `networkController->startCANCommunication()` zwraca true

## Autorzy

Projekt koła naukowego PUT Solar Dynamics

## Licencja

[Określ licencję projektu]
