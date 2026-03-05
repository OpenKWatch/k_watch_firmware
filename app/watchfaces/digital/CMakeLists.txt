include(${PROJECT_SOURCE_DIR}/cmake/lvgl_font.cmake)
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

lvgl_add_font(
	FONT_FILE ${CMAKE_CURRENT_SOURCE_DIR}/res/font/Roboto_Condensed-Regular.ttf
	SIZE 24
	OUTPUT_NAME roboto_condensed_20
	BPP 1
	FORMAT lvgl
	RANGE ${VI_EN_CHAR_RANGE}
)

target_sources(app PRIVATE ${LVGL_FONT_SOURCES})
