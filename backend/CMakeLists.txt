cmake_minimum_required(VERSION 3.16)

project(HotelManagementSystem)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(HotelManagementSystem

    src/main.cpp
    src/HotelEntity.cpp
    src/Room.cpp
    src/Customer.cpp
    src/Booking.cpp
    src/Invoice.cpp
    src/BookingCollection.cpp
    src/HotelManager.cpp
    src/Database.cpp
    src/PasswordUtils.cpp

)

target_include_directories(HotelManagementSystem PRIVATE include)

# SQLite Integration
find_package(SQLite3 REQUIRED)
find_package(OpenSSL REQUIRED)

target_link_libraries(HotelManagementSystem PRIVATE
    SQLite3::SQLite3
    OpenSSL::Crypto
)

# Windows Socket Library
if(WIN32)
    target_link_libraries(HotelManagementSystem PRIVATE ws2_32)
endif()