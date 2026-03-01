cmake_minimum_required(VERSION 3.10)
project(AstraEmulator)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 源文件
set(SOURCES
    src/main.cpp
    src/win_hal.cpp
    # astra core
    ../astra/ui/launcher.cpp
    ../astra/ui/element/page/item.cpp
    ../astra/ui/element/widget/widget.cpp
    ../astra/astra_logo.cpp
    # ../astra/astra_rocket.cpp  # STM32专用，模拟器不需要
    ../hal/hal.cpp
    # u8g2 fonts
    ../hal/hal_dreamCore/components/oled/graph_lib/u8g2/u8g2_fonts.c
)

# 头文件路径
include_directories(
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/../astra
    ${CMAKE_SOURCE_DIR}/../hal
)

# 可执行文件
add_executable(AstraEmulator ${SOURCES})

# Windows平台设置
if(WIN32)
    # 链接Windows库
    target_link_libraries(AstraEmulator 
        PRIVATE
        user32
        gdi32
        winmm  # for Beep
    )
    
    # 设置子系统为Windows（可选，保留控制台输出）
    # set_target_properties(AstraEmulator PROPERTIES LINK_FLAGS "/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup")
endif()

# 输出目录
set_target_properties(AstraEmulator PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# 打印信息
message(STATUS "Astra Emulator 配置完成")
message(STATUS "源文件: ${SOURCES}")
