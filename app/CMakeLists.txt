cmake_minimum_required(VERSION 3.20.0)

set(NO_BUILD_TYPE_WARNING ON)
list(APPEND BOARD_ROOT ${CMAKE_CURRENT_SOURCE_DIR})

if(KEYBOARD STREQUAL "dongle")
  set(KBD_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/dongle/dongle.h")
  list(APPEND EXTRA_CONF_FILE "src/dongle/dongle.conf")
else()
  set(KBD_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/keyboards/${KEYBOARD}/keyboard.h")
endif()

set(BOARD_PINS "${CMAKE_CURRENT_SOURCE_DIR}/boards/arm/${BOARD}/pro_micro.h")
set(_board_pins "")
if(EXISTS ${BOARD_PINS})
  file(READ ${BOARD_PINS} _board_pins)
endif()

if(EXISTS ${KBD_HEADER})
  file(READ ${KBD_HEADER} _kbd_h)

  if(_kbd_h MATCHES "#define[ \t]+RGB[ \t]+true")
    file(READ "${CMAKE_CURRENT_SOURCE_DIR}/keyboards/${KEYBOARD}/keyboard.c" _kbd_c)
    set(RGB_PORT "")
    set(RGB_PIN "")
    string(REGEX MATCH "pin_rgb[ \t]*=[ \t]*(PRO_MICRO_D[0-9]+)" _rgb_name "${_kbd_c}")
    if(_rgb_name)
      string(REGEX MATCH "#define[ \t]+${CMAKE_MATCH_1}[ \t]+P([01])\\(([0-9]+)\\)" _rgb_pin "${_board_pins}")
    else()
      string(REGEX MATCH "pin_rgb[ \t]*=[ \t]*P([01])\\(([0-9]+)\\)" _rgb_pin "${_kbd_c}")
    endif()
    if(_rgb_pin)
      set(RGB_PORT ${CMAKE_MATCH_1})
      set(RGB_PIN  ${CMAKE_MATCH_2})
    endif()
    string(REGEX MATCH "#define[ \t]+RGB_LEDS[ \t]+([0-9]+)" _ "${_kbd_h}")
    set(RGB_LEDS ${CMAKE_MATCH_1})

    if(RGB_PORT STREQUAL "" OR RGB_PIN STREQUAL "" OR RGB_LEDS STREQUAL "")
      message(FATAL_ERROR "RGB enabled for ${KEYBOARD} but pin_rgb not resolved from keyboard.c or RGB_LEDS not defined in keyboard.h")
    endif()

    message(STATUS "RGB enabled for ${KEYBOARD}: port=${RGB_PORT} pin=${RGB_PIN} leds=${RGB_LEDS}")
    list(APPEND EXTRA_CONF_FILE "boards/arm/common/rgb.conf")
    list(APPEND DTC_OVERLAY_FILE "boards/arm/common/rgb.overlay")
    list(APPEND DTS_EXTRA_CPPFLAGS
      "-DRGB_PORT=${RGB_PORT}"
      "-DRGB_PIN=${RGB_PIN}"
      "-DRGB_LEDS=${RGB_LEDS}")
    string(REGEX MATCH "#define[ \t]+BOARD_RGB_SCK_PIN[ \t]+([0-9]+)" _rgb_sck "${_board_pins}")
    if(_rgb_sck)
      list(APPEND DTS_EXTRA_CPPFLAGS "-DRGB_SCK_PIN=${CMAKE_MATCH_1}")
    endif()
  endif()

  if(_kbd_h MATCHES "#define[ \t]+LOGS[ \t]+true")
    list(APPEND EXTRA_CONF_FILE "boards/arm/common/logs.conf")
    list(APPEND DTC_OVERLAY_FILE "boards/arm/common/logs.overlay")
  endif()
endif()

list(APPEND DTC_OVERLAY_FILE "boards/arm/common/battery.overlay")

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(keyboard-firmware)

if(NOT DEFINED KEYBOARD)
  message(FATAL_ERROR "KEYBOARD not defined. Example: -DKEYBOARD=miguelio/mk60v1")
endif()

target_include_directories(app PRIVATE src)

if(KEYBOARD STREQUAL "dongle")
  target_include_directories(app PRIVATE src/dongle)
  target_sources(app PRIVATE src/dongle/main.c)
else()
  target_include_directories(app PRIVATE keyboards/${KEYBOARD})
  if(EXISTS ${BOARD_PINS})
    target_include_directories(app PRIVATE boards/arm/${BOARD})
  endif()

  target_sources(app PRIVATE
    keyboards/${KEYBOARD}/keyboard.c
    keyboards/${KEYBOARD}/keymap.c
    src/battery/battery.c
    src/main.c
  )
endif()
