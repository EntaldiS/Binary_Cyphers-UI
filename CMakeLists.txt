cmake_minimum_required(VERSION 3.16)

project(Ciphers VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets LinguistTools)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets LinguistTools)

set(PROJECT_SOURCES
        main.cpp
        ui/mainwindow.cpp
        ui/mainwindow.h
        ui/mainwindow.ui

        cipher_algorithms/ICipher.h
        cipher_algorithms/ICipher.cpp
        cipher_algorithms/rc4.cpp
        cipher_algorithms/rc4.h
        cipher_algorithms/xor.cpp
        cipher_algorithms/xor.h
        cipher_algorithms/xtea.cpp
        cipher_algorithms/xtea.h

        fileOperations/fileProcessing.cpp
        fileOperations/fileProcessing.h

        controller/controller.h
        controller/controller.cpp
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(Ciphers
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )

    qt_add_resources(Ciphers "translations"
        PREFIX "/i18n"
        BASE "translations"
        FILES "translations/Ciphers_en_150.qm"
    )
else()
    if(ANDROID)
        add_library(Ciphers SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(Ciphers
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(Ciphers PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.Ciphers)
endif()
set_target_properties(Ciphers PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS Ciphers
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(Ciphers)
endif()
