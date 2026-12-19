cmake_minimum_required(VERSION 3.20)

project(c_jas_cwe_sample VERSION 1.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(OpenSSL REQUIRED)

add_library(jas_cwe STATIC
    src/cwe_cases.c
    src/cwe_crypto.c
)

target_include_directories(jas_cwe
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(jas_cwe PUBLIC OpenSSL::SSL OpenSSL::Crypto)

add_executable(jas_cwe_demo src/main.c)
target_link_libraries(jas_cwe_demo PRIVATE jas_cwe)

include(CTest)
if(BUILD_TESTING)
    add_test(NAME jas_cwe_demo_usage COMMAND jas_cwe_demo)
    set_tests_properties(jas_cwe_demo_usage PROPERTIES WILL_FAIL FALSE)
endif()
