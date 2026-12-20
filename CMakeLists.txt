cmake_minimum_required(VERSION 3.20)

project(ParkingLotManagement LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Core application library
add_library(parking_core STATIC
    src/parking/domain/User.cpp
    src/parking/domain/Vehicle.cpp
    src/parking/domain/ParkingSession.cpp

    src/parking/services/ParkingSessionService.cpp
    src/parking/services/ParkingAuthorizationService.cpp

    src/parking/repositories/ParkingSessionRepository.cpp
    src/parking/repositories/VehicleRepository.cpp
    src/parking/domain/HourlyPricingStrategy.cpp
    src/parking/services/ParkingFeeCalculationService.cpp
    src/parking/domain/Payment.cpp
)

target_include_directories(parking_core
    PUBLIC
        "${PROJECT_SOURCE_DIR}/include/parking"
    PUBLIC
        "${PROJECT_SOURCE_DIR}/deps/boost_1_93_0/boost_1_93_0"
)

# Application executable
add_executable(parking_server
    app/main.cpp
)

target_link_libraries(parking_server
    PRIVATE parking_core
)
