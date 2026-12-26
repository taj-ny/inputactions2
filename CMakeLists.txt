cmake_minimum_required(VERSION 3.23)

project(inputactions VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Choose Release or Debug" FORCE)
endif()
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O2 -DQT_NO_DEBUG_OUTPUT")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Bsymbolic-functions -Wall -Wextra -Wpedantic -Wno-unused-parameter -Wno-missing-field-initializers -Wno-switch -Wl,--no-undefined")

find_package(ECM REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${ECM_MODULE_PATH} ${ECM_KDE_MODULE_DIR})

include(KDEInstallDirs)
include(KDECMakeSettings)

find_package(Qt6 CONFIG REQUIRED COMPONENTS
    Core
    DBus
)
find_package(PkgConfig REQUIRED)
pkg_search_module(XKB REQUIRED xkbcommon)
if(NOT TARGET Andromeda::Andromeda)
    find_package(Andromeda CONFIG REQUIRED)
endif()

# The following is AI-generated with minor changes
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
include(GenerateExportHeader)

option(BUILD_SHARED_LIBS "Build as a shared library" ON)

set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)
set(CMAKE_INSTALL_RPATH "$ORIGIN/../${CMAKE_INSTALL_LIBDIR}")

add_library(InputActions)
add_library(InputActions::InputActions ALIAS InputActions)
target_sources(InputActions
    PRIVATE
        src/config/Config.cpp
        src/config/ConfigLoader.cpp
        src/input/Input.cpp
        src/input/InputDevice.cpp
        src/input/InputEvent.cpp
        src/input/InputEventContext.cpp
        src/input/SyntheticInputEventEmitter.cpp
        src/plugins/PluginInitEvent.cpp
        src/runtime-plugin/RuntimePlugin.cpp
        src/scripts/modules/inputactions/input/JsInput.cpp
        src/scripts/modules/inputactions/input/JsInputDevice.cpp
        src/scripts/modules/inputactions/input/JsInputEvent.cpp
        src/scripts/modules/inputactions/input/JsInputEventContext.cpp
        src/scripts/modules/inputactions/input/JsInputEventHandler.cpp
        src/scripts/modules/inputactions/InputActionsModule.cpp
        src/scripts/modules/inputactions/JsPoint.cpp
        src/scripts/modules/linux-input-event-codes/LinuxInputEventCodesModule.cpp
        src/scripts/modules/xkbcommon/XkbCommonKeySymsModule.cpp
        src/InputActionsHost.cpp
    PUBLIC
        FILE_SET public_headers
        TYPE HEADERS
        BASE_DIRS include
        FILES
            include/inputactions/input/Input.h
            include/inputactions/input/InputDevice.h
            include/inputactions/input/InputEvent.h
            include/inputactions/input/InputEventContext.h
            include/inputactions/input/InputEventHandler.h
            include/inputactions/plugins/Plugin.h
            include/inputactions/plugins/PluginInitEvent.h
            include/inputactions/scripts/modules/inputactions/input/JsInput.h
            include/inputactions/scripts/modules/inputactions/input/JsInputDevice.h
            include/inputactions/scripts/modules/inputactions/input/JsInputEvent.h
            include/inputactions/scripts/modules/inputactions/input/JsInputEventContext.h
            include/inputactions/scripts/modules/inputactions/input/JsInputEventHandler.h
            include/inputactions/scripts/modules/inputactions/JsPoint.h
            include/inputactions/enums.h
            include/inputactions/InputActionsHost.h
)
target_include_directories(InputActions
    PRIVATE
        src
        ${XKB_INCLUDE_DIRS}
)
target_link_libraries(InputActions
    PUBLIC
        Qt6::Core
    PRIVATE
        Andromeda::Andromeda
        Qt6::DBus
        ${XKB_LIBRARIES}
)

generate_export_header(InputActions
    BASE_NAME INPUTACTIONS
    EXPORT_FILE_NAME ${CMAKE_CURRENT_BINARY_DIR}/include/inputactions/inputactions_export.h
)
target_sources(InputActions
    PUBLIC
        FILE_SET generated_headers
        TYPE HEADERS
        BASE_DIRS ${CMAKE_CURRENT_BINARY_DIR}/include
        FILES ${CMAKE_CURRENT_BINARY_DIR}/include/inputactions/inputactions_export.h
)

set_target_properties(InputActions PROPERTIES
    VERSION   ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
)

install(TARGETS InputActions
    EXPORT InputActionsTargets
    LIBRARY  DESTINATION ${CMAKE_INSTALL_LIBDIR}
             COMPONENT Runtime NAMELINK_COMPONENT Development
    ARCHIVE  DESTINATION ${CMAKE_INSTALL_LIBDIR}   COMPONENT Development
    RUNTIME  DESTINATION ${CMAKE_INSTALL_BINDIR}   COMPONENT Runtime
    FILE_SET public_headers    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} COMPONENT Development
    FILE_SET generated_headers DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} COMPONENT Development
)

export(EXPORT InputActionsTargets
    FILE ${CMAKE_CURRENT_BINARY_DIR}/InputActionsTargets.cmake
    NAMESPACE InputActions::)

install(EXPORT InputActionsTargets
    FILE InputActionsTargets.cmake
    NAMESPACE InputActions::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/InputActions
    COMPONENT Development
)

configure_package_config_file(
    cmake/InputActionsConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/InputActionsConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/InputActions
)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/InputActionsConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/InputActionsConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/InputActionsConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/InputActions
    COMPONENT Development
)