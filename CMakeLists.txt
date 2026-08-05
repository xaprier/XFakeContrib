cmake_minimum_required(VERSION 3.21)

project(
    XFakeContrib
    VERSION 1.1.0
    LANGUAGES C CXX
    DESCRIPTION "Fake Contribution maker for Github Activity Graph using Git internals"
    HOMEPAGE_URL "https://github.com/xaprier/XFakeContrib"
)

set(PROJECT_ORGANIZATION "xaprier")

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

include(CMakePackageConfigHelpers)
include(GNUInstallDirs)
include(CompilerOptions)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

option(XFAKECONTRIB_BUILD_TESTS "Build tests" OFF)
option(XFAKECONTRIB_ENABLE_DEPLOYMENT "Enable deployment install hooks" ON)

find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    Sql
    Qml
    Quick
    QuickWidgets
    QuickControls2
    Multimedia
)

qt_policy(SET QTP0001 NEW)
qt_policy(SET QTP0004 NEW)

add_subdirectory(src)

set(XFAKECONTRIB_CMAKE_CONFIG_INSTALL_DIR
    "${CMAKE_INSTALL_LIBDIR}/cmake/XFakeContrib"
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/XFakeContribConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/XFakeContribConfig.cmake"
    INSTALL_DESTINATION "${XFAKECONTRIB_CMAKE_CONFIG_INSTALL_DIR}"
)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/XFakeContribConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(
    EXPORT XFakeContribTargets
    FILE XFakeContribTargets.cmake
    NAMESPACE XFakeContrib::
    DESTINATION "${XFAKECONTRIB_CMAKE_CONFIG_INSTALL_DIR}"
)

install(
    FILES
        "${CMAKE_CURRENT_BINARY_DIR}/XFakeContribConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/XFakeContribConfigVersion.cmake"
    DESTINATION "${XFAKECONTRIB_CMAKE_CONFIG_INSTALL_DIR}"
)

# compile_commands.json symlink to project root
if(CMAKE_EXPORT_COMPILE_COMMANDS)
    add_custom_target(link_compile_commands ALL
        COMMAND ${CMAKE_COMMAND} -E create_symlink
            ${CMAKE_BINARY_DIR}/compile_commands.json
            ${CMAKE_SOURCE_DIR}/compile_commands.json
        COMMENT "Linking compile_commands.json to project root"
    )
endif()
