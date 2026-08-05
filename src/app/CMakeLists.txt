set(XFAKECONTRIB_APP_TARGET xfakecontrib_app)

set(XFAKECONTRIB_WINDOWS_ICON_RESOURCE)

if(WIN32)
    set(XFAKECONTRIB_WINDOWS_ICON_RESOURCE
        ${CMAKE_CURRENT_BINARY_DIR}/xfakecontrib_icon.rc
    )

    configure_file(
        ${PROJECT_SOURCE_DIR}/assets/icon.rc
        ${XFAKECONTRIB_WINDOWS_ICON_RESOURCE}
        COPYONLY
    )

    configure_file(
        ${PROJECT_SOURCE_DIR}/assets/XFakeContrib.ico
        ${CMAKE_CURRENT_BINARY_DIR}/XFakeContrib.ico
        COPYONLY
    )
endif()

file(GLOB_RECURSE CPP_FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE HPP_FILES "${CMAKE_CURRENT_SOURCE_DIR}/include/app/*.hpp")

add_executable(${XFAKECONTRIB_APP_TARGET}
    ${CPP_FILES}
    ${HPP_FILES}
)

qt_add_qml_module(${XFAKECONTRIB_APP_TARGET}
    URI XFakeContrib
    VERSION 1.0
    OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/qml/XFakeContrib
    QML_FILES
        ${XFAKECONTRIB_QML_FILES}
)

if(WIN32)
    target_sources(${XFAKECONTRIB_APP_TARGET}
        PRIVATE
            ${XFAKECONTRIB_WINDOWS_ICON_RESOURCE}
    )
    set_target_properties(${XFAKECONTRIB_APP_TARGET}
        PROPERTIES
            WIN32_EXECUTABLE ON
    )
endif()

target_include_directories(${XFAKECONTRIB_APP_TARGET}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(${XFAKECONTRIB_APP_TARGET}
    PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Qml
        Qt6::Quick
        Qt6::QuickControls2
)

xfakecontrib_apply_compiler_options(${XFAKECONTRIB_APP_TARGET})

set_target_properties(${XFAKECONTRIB_APP_TARGET}
    PROPERTIES
        OUTPUT_NAME XFakeContrib
    )

if(WIN32)
    set_target_properties(${XFAKECONTRIB_APP_TARGET}
        PROPERTIES
            WIN32_EXECUTABLE ON
    )
endif()

if(UNIX AND NOT APPLE)
    set_target_properties(${XFAKECONTRIB_APP_TARGET}
        PROPERTIES
            INSTALL_RPATH "$ORIGIN/../${CMAKE_INSTALL_LIBDIR}"
    )
endif()

install(
    TARGETS ${XFAKECONTRIB_APP_TARGET}
    EXPORT XFakeContribTargets
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(UNIX AND NOT APPLE)
    install(
        FILES
            ${PROJECT_SOURCE_DIR}/assets/XFakeContrib.desktop
        DESTINATION ${CMAKE_INSTALL_DATADIR}/applications
    )

    install(
        FILES
            ${PROJECT_SOURCE_DIR}/assets/XFakeContrib.png
        DESTINATION ${CMAKE_INSTALL_DATADIR}/pixmaps
    )
endif()

if(WIN32)
    install(
        FILES
            ${PROJECT_SOURCE_DIR}/assets/XFakeContrib.ico
        DESTINATION ${CMAKE_INSTALL_BINDIR}
    )
endif()
