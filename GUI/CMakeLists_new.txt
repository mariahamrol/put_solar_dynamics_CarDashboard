cmake_minimum_required(VERSION 3.16)

project(dashboard_qml VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt 5 Configuration
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

find_package(Qt5 5.12 REQUIRED COMPONENTS Quick Qml Core)

# Executable
add_executable(appdashboard_qml
    main.cpp
    qml.qrc
    ../network_controller/vehicle_data_model.h
    ../network_controller/vehicle_data_model.cpp
    ../network_controller/network_controller.h
    ../network_controller/network_controller.cpp
    ../network_controller/data_simulator.h
    ../network_controller/data_simulator.cpp
    ../canbus_network/can_receiver.h
    ../canbus_network/can_receiver.cpp
    ../canbus_network/can_frame_definitions.h
)

target_link_libraries(appdashboard_qml
    PRIVATE 
    Qt5::Quick
    Qt5::Qml
    Qt5::Core
)

# Dla Raspberry Pi/Linux - SocketCAN
if(UNIX AND NOT APPLE)
    target_compile_definitions(appdashboard_qml PRIVATE LINUX_SOCKETCAN_ENABLED)
endif()

# Instalacja
include(GNUInstallDirs)
install(TARGETS appdashboard_qml
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
