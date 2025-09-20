cmake_minimum_required(VERSION 3.16)

project(vtk_demo VERSION 0.1 LANGUAGES CXX)

# set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置为 VTK 安装的 lib/cmake 目录
set(VTK_DIR "G:/0_self_develop_project/3rdparty_lib_install/VTK/lib/cmake/vtk-9.4")

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

find_package(VTK REQUIRED COMPONENTS
    ChartsCore
    CommonColor
    CommonCore
    CommonDataModel
    InteractionStyle
    RenderingContextOpenGL2
    RenderingCore
    RenderingFreeType
    RenderingGL2PSOpenGL2
    RenderingOpenGL2
    ViewsContext2D
    GUISupportQt
    RenderingQt
)

# 防止 Windows 命令行中出现  command line is too long
set(CMAKE_NINJA_FORCE_RESPONSE_FILE "ON" CACHE BOOL "Force Ninja to use response files.")

if(VTK_FOUND)
    message("VTK found: ${VTK_VERSION}")
    message("VTK QT Version: ${VTK_QT_VERSION}")
    message("VTK include dirs: ${VTK_INCLUDE_DIRS}")  # 验证头文件路径是否存在
    message("VTK libraries: ${VTK_LIBRARIES}")        # 验证是否包含 GUISupportQt
    set(HAVE_VTK TRUE)
else()
    message(STATUS "VTK not found, building without VTK support")
    set(HAVE_VTK FALSE)
endif()

set(PROJECT_SOURCES
        main.cpp
        Widget.cpp
        Widget.h

)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(vtk_demo
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET vtk_demo APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(vtk_demo SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(vtk_demo
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(vtk_demo PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

if(HAVE_VTK)
    target_link_libraries(vtk_demo PRIVATE ${VTK_LIBRARIES})
    target_include_directories(vtk_demo PRIVATE ${VTK_INCLUDE_DIRS})
    if (VTK_VERSION VERSION_GREATER_EQUAL "9.0.0")
        vtk_module_autoinit(
                TARGETS ${PROJECT_NAME}
                MODULES ${VTK_LIBRARIES} # 依赖的 VTK 模块
        )
    endif()
endif()

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.vtk_demo)
endif()
set_target_properties(vtk_demo PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS vtk_demo
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(vtk_demo)
endif()
