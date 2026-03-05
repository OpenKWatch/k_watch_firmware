function(watch_app)
  get_filename_component(apps_or_watchfaces_dir "${CMAKE_CURRENT_SOURCE_DIR}" DIRECTORY)

  file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS src/*.cpp src/*.c)
  if(NOT APP_SOURCES)
    message(FATAL_ERROR "watch_app: no source files found under ${CMAKE_CURRENT_SOURCE_DIR}/src")
  endif()

  target_sources(app PRIVATE ${APP_SOURCES})
  target_include_directories(app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

  file(GLOB SIBLING_SRC_DIRS CONFIGURE_DEPENDS ${apps_or_watchfaces_dir}/*/src)
  if(SIBLING_SRC_DIRS)
    target_include_directories(app PRIVATE ${SIBLING_SRC_DIRS})
  endif()
endfunction()
