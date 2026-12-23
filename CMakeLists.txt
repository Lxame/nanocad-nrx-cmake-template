cmake_minimum_required(VERSION 3.20)

project(NRXTemplate LANGUAGES CXX)

if(NOT MSVC)
  message(FATAL_ERROR "nanoCAD NRX SDK requires MSVC.")
endif()

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
  message(FATAL_ERROR "nanoCAD NRX SDK supports only 64-bit (x64) builds. Configure with -A x64.")
endif()

# --- Options ---

option(NRX_USE_QT "Enable Qt5 support (matching nanoCAD SDK qt.props)" ON)
option(NRX_USE_MFC "Enable MFC support (disable for pure-Qt plugins without MFC)" ON)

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

# --- Qt5 (optional, ON by default) ---

if(NRX_USE_QT)
  set(QtRoot "$ENV{QtRoot}" CACHE PATH "Path to Qt5 x64 directory (e.g. C:/Qt/5.15.18/msvc2019_64)")
  if(NOT QtRoot AND EXISTS "C:/Qt/5.15.18/msvc2019_64")
    set(QtRoot "C:/Qt/5.15.18/msvc2019_64" CACHE PATH "Path to Qt5 x64 directory" FORCE)
  endif()
  file(TO_CMAKE_PATH "${QtRoot}" QT_ROOT_DIR)

  if(NOT EXISTS "${QT_ROOT_DIR}/lib/cmake/Qt5/Qt5Config.cmake")
    message(FATAL_ERROR
      "Valid Qt5 installation not found at: '${QT_ROOT_DIR}'\n"
      "Set the QtRoot environment variable, pass -DQtRoot=\".../msvc2019_64\", "
      "or disable Qt with -DNRX_USE_QT=OFF."
    )
  endif()

  list(PREPEND CMAKE_PREFIX_PATH "${QT_ROOT_DIR}")
  find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets Xml WinExtras)

  # nanoCAD ships only Release Qt5 DLLs (/MD) — force Release Qt5 libs even in Debug builds
  foreach(_qt_comp Core Gui Widgets Xml WinExtras)
    set_target_properties(Qt5::${_qt_comp} PROPERTIES
      MAP_IMPORTED_CONFIG_DEBUG RELEASE
      MAP_IMPORTED_CONFIG_RELWITHDEBINFO RELEASE
      MAP_IMPORTED_CONFIG_MINSIZEREL RELEASE
    )
  endforeach()

  set(CMAKE_AUTOMOC ON)
  set(CMAKE_AUTORCC ON)
  set(CMAKE_AUTOUIC ON)
endif()

# --- C++ & MFC ---

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NRX_USE_MFC)
  # 2 = Use MFC in a Shared DLL (must be set before add_library)
  set(CMAKE_MFC_FLAG 2)
endif()

# --- Target ---

set(sources
  src/stdafx.h
  src/HelloNRX.cpp
)

if(NRX_USE_QT)
  list(APPEND sources
    src/HelloQtChild.h
    src/HelloQtChild.cpp
    src/HelloQtChild.ui
    src/MyFirstDialog.h
    src/MyFirstDialog.cpp
  )
endif()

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
  $<$<NOT:$<BOOL:${NRX_USE_MFC}>>:HOST_NO_MFC>
  $<$<BOOL:${NRX_USE_QT}>:NRX_USE_QT>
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

if(NRX_USE_QT)
  if(EXISTS "${QT_ROOT_DIR}/include/QtANGLE")
    target_include_directories(${PROJECT_NAME} PRIVATE "${QT_ROOT_DIR}/include/QtANGLE")
  endif()

  target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
    Qt5::Xml
    Qt5::WinExtras
    hostQt
  )
endif()

