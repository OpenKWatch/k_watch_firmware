include(${PROJECT_SOURCE_DIR}/cmake/watch_app.cmake)
include(${PROJECT_SOURCE_DIR}/cmake/lvgl_image.cmake)

watch_app()

set(LVGL_IMAGE_SOURCES)
lvgl_add_image(
    IMAGE_FILE ${CMAKE_CURRENT_SOURCE_DIR}/res/drawable/image.png
    OUTPUT_NAME hello_image
)
lvgl_add_image(
    IMAGE_FILE ${CMAKE_CURRENT_SOURCE_DIR}/res/drawable/app_icon.png
    OUTPUT_NAME hello_app_icon
)
lvgl_add_image(
    IMAGE_FILE ${CMAKE_CURRENT_SOURCE_DIR}/res/drawable/icons8-hello-kitty-48.png
    BACKGROUND 0xFFFFFF
    OUTPUT_NAME hello_kitty_icon
)

target_sources(app PRIVATE ${LVGL_IMAGE_SOURCES})
add_dependencies(app ${LVGL_IMAGE_TARGETS})
