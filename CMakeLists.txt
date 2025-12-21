cmake_minimum_required(VERSION 3.10)

project(MyProject VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(ZLIB REQUIRED)

add_executable(GARDA_test_task main.cpp)
add_executable(EchoServer EchoServer.cpp)
add_executable(Calculator calculator.cpp)
add_executable(CalculatorServer CalculatorServer.cpp)

target_link_libraries(EchoServer PRIVATE Threads::Threads)

target_link_libraries(CalculatorServer PRIVATE 
    Threads::Threads 
    OpenSSL::SSL 
    OpenSSL::Crypto
    ZLIB::ZLIB
)