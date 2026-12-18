cmake_minimum_required(VERSION 3.20)

project(NRXTemplate LANGUAGES CXX)

if(NOT MSVC)
  message(FATAL_ERROR "nanoCAD NRX SDK requires MSVC.")
endif()

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
  message(FATAL_ERROR "nanoCAD NRX SDK supports only 64-bit (x64) builds. Configure with -A x64.")
endif()

# --- nanoCAD SDK ---

set(NCadSDK "$ENV{NCadSDK}" CACHE PATH "Path to nanoCAD SDK directory")
file(TO_CMAKE_PATH "${NCadSDK}" NCAD_SDK_DIR)

if(NOT EXISTS "${NCAD_SDK_DIR}/include/arxgate/arxHeaders.h" OR
   NOT EXISTS "${NCAD_SDK_DIR}/lib-x64/nrxdbgate.lib")
  message(FATAL_ERROR
    "Valid nanoCAD SDK not found at: '${NCAD_SDK_DIR}'\n"
    "Set the NCadSDK environment variable or pass -DNCadSDK=\"C:/Program Files/Nanosoft/nanoCAD x64 26.0/SDK\"."
  )
endif()

# --- C++ & MFC ---

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 2 = Use MFC in a Shared DLL (must be set before add_library)
set(CMAKE_MFC_FLAG 2)

# --- Target ---

set(sources
  src/stdafx.h
  src/HelloNRX.cpp
)

add_library(${PROJECT_NAME} SHARED ${sources})

target_precompile_headers(${PROJECT_NAME} PRIVATE src/stdafx.h)

set_target_properties(${PROJECT_NAME} PROPERTIES
  PREFIX ""
  SUFFIX ".nrx"
  # nanoCAD is linked against the Release dynamic CRT (/MD), even for Debug plugins
  MSVC_RUNTIME_LIBRARY "MultiThreadedDLL"
)

target_include_directories(${PROJECT_NAME} PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}/src"
  "${NCAD_SDK_DIR}/include"
  "${NCAD_SDK_DIR}/include/arxgate"
  "${NCAD_SDK_DIR}/include/nrxgate"
  "${NCAD_SDK_DIR}/include/nrxdbgate"
  "${NCAD_SDK_DIR}/include/nrxhostgate"
  "${NCAD_SDK_DIR}/include/nrxuigate"
  "${NCAD_SDK_DIR}/include/nrxmvgate"
  "${NCAD_SDK_DIR}/include/nrxpropsgate"
  "${NCAD_SDK_DIR}/include/nrxqtgate"
  "${NCAD_SDK_DIR}/include/nrxswiggate"
  "${NCAD_SDK_DIR}/include/MAPI"
  "${NCAD_SDK_DIR}/include-x64"
  "${NCAD_SDK_DIR}/include-x64/Drawing/ActiveX"
  "${NCAD_SDK_DIR}/include-x64/Drawing/ActiveX/OdaX"
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
  TEMPLATE_NRX_LIB
  NCAD
  WIN
  WIN32
  _WIN64
  _WINDOWS
  _WINDLL
  _USRDLL
  _UNICODE
  UNICODE
  _WIN32_IE=0x0600
  _CRT_SECURE_CPP_OVERLOAD_STANDARD_NAMES=1
  _CRT_SECURE_CPP_OVERLOAD_STANDARD_NAMES_COUNT=1
  _MCS_CORE_ONLY
  # Avoid C++17 std::byte vs Windows SDK rpcndr.h byte ambiguity in nanoCAD headers
  _HAS_STD_BYTE=0
  $<$<CONFIG:Debug>:_DEBUG>
  $<$<NOT:$<CONFIG:Debug>>:NDEBUG>
  $<$<NOT:$<CONFIG:Debug>>:_NDEBUG=1>
)

target_compile_options(${PROJECT_NAME} PRIVATE
  /GR
  /GF
  /GS
  /Gy
  /MP
  /Zc:wchar_t
  /Zc:forScope
  /permissive
  /sdl
)

target_link_directories(${PROJECT_NAME} PRIVATE
  "${NCAD_SDK_DIR}/lib-x64"
)

target_link_options(${PROJECT_NAME} PRIVATE
  /SUBSYSTEM:WINDOWS
)

target_link_libraries(${PROJECT_NAME} PRIVATE
  nrxdbgate
  nrxhostgate
  nrxuigate
  nrxqtgate
  nrxgatemgd
  nrxpropsgate
  McGeL
  hostopm
  kernel32
  user32
)
