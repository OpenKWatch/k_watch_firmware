file(GLOB_RECURSE WATCH_SOURCES CONFIGURE_DEPENDS *.c *.cpp)

if(TARGET zephyr_interface)
  list(REMOVE_ITEM WATCH_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/hal/sim.cpp)
endif()

target_sources(app PRIVATE ${WATCH_SOURCES})
target_include_directories(app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
