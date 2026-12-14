cmake_minimum_required(VERSION 3.20)
project(litert_app VERSION 0.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

SET(LITERT_CC_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/litert_cc_sdk")

add_executable(litert_app src/main.cpp)

target_include_directories(litert_app PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${LITERT_CC_SDK_DIR}/include"
)

find_library(LITERT_LIB
    NAMES LiteRt
    PATHS "${LITERT_CC_SDK_DIR}"
    NO_DEFAULT_PATH # Искать строго в указанной папке, игнорируя системные каталоги (/usr/lib и др.)
    REQUIRED
)

target_link_libraries(litert_app PRIVATE
    "${LITERT_LIB}"
)
