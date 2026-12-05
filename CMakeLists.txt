cmake_minimum_required(VERSION 3.20)
project(chess)

set(SOURCES
	src/app_main.cpp
 "src/free_camera_controller.cpp" "src/spawner.cpp" "src/chess_board.cpp" "src/chess_system.cpp" "src/board_entity_grid.cpp" "src/chess_processor.cpp" "src/enums.cpp" "src/piece_killing_system.cpp" "src/king_piece_system.cpp" "src/step_system.cpp" "src/chess_camera_controller.cpp")

add_executable(chess ${SOURCES} "src/free_camera_controller.h")
set_target_properties(chess PROPERTIES CXX_STANDARD 23)

set(VISUALRAY3D_ROOT "${CMAKE_SOURCE_DIR}/thirdparty/VisualRay3D")
set(VISUALRAY_HDRS "${VISUALRAY3D_ROOT}/include/")
set(VISUALRAY_DLLS "${VISUALRAY3D_ROOT}/${CMAKE_BUILD_TYPE}/bin/")
set(VISUALRAY_LIBS "${VISUALRAY3D_ROOT}/${CMAKE_BUILD_TYPE}/lib/")

message("==================" ${CMAKE_BUILD_TYPE})

target_include_directories(chess PRIVATE
	${VISUALRAY_HDRS}
)

target_link_directories(chess PRIVATE
	${VISUALRAY_LIBS}
)

target_link_libraries(chess PRIVATE
	VisualRay3D
)

add_custom_command(TARGET chess POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${VISUALRAY3D_ROOT}/$<CONFIG>/bin/"
        $<TARGET_FILE_DIR:chess>
)

add_custom_command(TARGET chess POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${VISUALRAY3D_ROOT}/$<CONFIG>/shaders/"
        $<TARGET_FILE_DIR:chess>/shaders/
)