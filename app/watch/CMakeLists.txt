file(GLOB_RECURSE WATCH_SOURCES CONFIGURE_DEPENDS *.c *.cpp)

if(TARGET zephyr_interface)
  list(REMOVE_ITEM WATCH_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/hal/sim.cpp)
endif()

target_sources(app PRIVATE ${WATCH_SOURCES})
target_include_directories(app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

include(${PROJECT_SOURCE_DIR}/cmake/lvgl_font.cmake)

lvgl_add_font(
  FONT_FILE ${CMAKE_CURRENT_SOURCE_DIR}/res/font/Roboto_Condensed-Regular.ttf
  SIZE 14
  OUTPUT_NAME roboto_condensed_14
  BPP 1
  FORMAT lvgl
  RANGE ${VI_EN_CHAR_RANGE}
)
lvgl_add_font(
  FONT_FILE ${CMAKE_CURRENT_SOURCE_DIR}/res/font/Roboto_Condensed-Regular.ttf
  SIZE 20
  OUTPUT_NAME roboto_condensed_20
  BPP 1
  FORMAT lvgl
  RANGE ${VI_EN_CHAR_RANGE}
)

target_sources(app PRIVATE ${LVGL_FONT_SOURCES})
add_dependencies(app ${LVGL_FONT_TARGETS})