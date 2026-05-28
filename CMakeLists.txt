cmake_minimum_required(VERSION 3.16)
project(WavestrapFastFlags VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Qt6 configuration
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui Network)

# Enable high DPI scaling
set(QT_ENABLE_HIGHDPI_SCALING ON)

# Source files
set(SOURCES
    main.cpp
    Core/RobloxDetector.cpp
    Core/FileOperations.cpp
    FastFlags/FastFlagsManager.cpp
    FastFlags/FastFlagsValidator.cpp
    Profiles/ProfileManager.cpp
    Themes/ThemeManager.cpp
    Utils/Logger.cpp
    UI/MainWindow.cpp
    UI/SplashScreen.cpp
    UI/Sidebar.cpp
    UI/FastFlagsEditor.cpp
    UI/NotificationWidget.cpp
)

set(HEADERS
    Core/RobloxDetector.h
    Core/FileOperations.h
    FastFlags/FastFlagsManager.h
    FastFlags/FastFlagsValidator.h
    Profiles/ProfileManager.h
    Themes/ThemeManager.h
    Utils/Logger.h
    UI/MainWindow.h
    UI/SplashScreen.h
    UI/Sidebar.h
    UI/FastFlagsEditor.h
    UI/NotificationWidget.h
)

# Create executable
add_executable(WavestrapFastFlags WIN32 ${SOURCES} ${HEADERS})

# Link Qt6 libraries
target_link_libraries(WavestrapFastFlags PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Gui
    Qt6::Network
)

# Windows specific settings
if(WIN32)
    set_target_properties(WavestrapFastFlags PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
    
    # Enable Windows 10/11 visual styles
    target_compile_definitions(WavestrapFastFlags PRIVATE
        _WIN32_WINNT=0x0A00
        NTDDI_VERSION=0x0A000006
    )
endif()

# Optimization flags
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_options(WavestrapFastFlags PRIVATE
        /O2 /Oi /Ot /Oy /GL
    )
    target_link_options(WavestrapFastFlags PRIVATE
        /LTCG
    )
endif()

# Installation
install(TARGETS WavestrapFastFlags
    RUNTIME DESTINATION bin
)
