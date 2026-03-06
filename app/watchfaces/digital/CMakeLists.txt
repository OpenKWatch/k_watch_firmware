include(${PROJECT_SOURCE_DIR}/cmake/lvgl_font.cmake)
include(${PROJECT_SOURCE_DIR}/cmake/lvgl_image.cmake)
include(${PROJECT_SOURCE_DIR}/cmake/watch_app.cmake)

watch_app()

lvgl_add_font(
	FONT_FILE ${CMAKE_CURRENT_SOURCE_DIR}/res/font/MrDafoe-Regular.ttf
	SIZE 48
	OUTPUT_NAME mr_dafoe_48
	BPP 1
	FORMAT lvgl
	RANGE ${NUMBER_CHAR_RANGE}
)

lvgl_add_font(
	FONT_FILE ${CMAKE_CURRENT_SOURCE_DIR}/res/font/Fz_thu_phap_dai_tuFontzin.ttf
	SIZE 64
	OUTPUT_NAME thu_phap_dai_tu_64
	BPP 1
	FORMAT lvgl
	RANGE ${NUMBER_CHAR_RANGE}
)

set(LVGL_IMAGE_SOURCES)
lvgl_add_image(
	IMAGE_FILE ${CMAKE_CURRENT_SOURCE_DIR}/res/drawable/battery-1.png
	BACKGROUND 0xffffff
	OUTPUT_NAME digital_battery_1_icon
)

lvgl_add_image(
	IMAGE_FILE ${CMAKE_CURRENT_SOURCE_DIR}/res/drawable/battery-2.png
	BACKGROUND 0xffffff
	OUTPUT_NAME digital_battery_2_icon
)

lvgl_add_image(
	IMAGE_FILE ${CMAKE_CURRENT_SOURCE_DIR}/res/drawable/battery-3.png
	BACKGROUND 0xffffff
	OUTPUT_NAME digital_battery_3_icon
)

lvgl_add_image(
	IMAGE_FILE ${CMAKE_CURRENT_SOURCE_DIR}/res/drawable/battery-4.png
	BACKGROUND 0xffffff
	OUTPUT_NAME digital_battery_4_icon
)

target_sources(app PRIVATE ${LVGL_FONT_SOURCES})
target_sources(app PRIVATE ${LVGL_IMAGE_SOURCES})
add_dependencies(app ${LVGL_FONT_TARGETS})
add_dependencies(app ${LVGL_IMAGE_TARGETS})
