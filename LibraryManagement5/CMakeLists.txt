cmake_minimum_required(VERSION 3.16)

# Project name
project(LibraryManagement5 VERSION 0.1 LANGUAGES CXX)

# Qt set
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Sql)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Sql)

# Source codes
set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    addbookdialog.cpp
    addbookdialog.h
    addbookdialog.ui
    registerdialog.h
    registerdialog.cpp
    registerdialog.ui
    logindialog.h
    logindialog.cpp
    logindialog.ui
    databasemanager.h
    databasemanager.cpp
    librarian.h
    librarian.cpp
    user.h
    user.cpp
    book.h
    book.cpp
    bookdetailsdialog.ui
    member.h
    member.cpp
)


if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(LibraryManagement5
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
else()
    if(ANDROID)
        add_library(LibraryManagement5 SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(LibraryManagement5
            ${PROJECT_SOURCES}
        )
    endif()
endif()


target_link_libraries(LibraryManagement5 PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Sql)


if(WIN32)
    set_target_properties(LibraryManagement5 PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
elseif(APPLE)
    set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.LibraryManagement5)
    set_target_properties(LibraryManagement5 PROPERTIES
        ${BUNDLE_ID_OPTION}
        MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
        MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
        MACOSX_BUNDLE TRUE
    )
endif()


include(GNUInstallDirs)
install(TARGETS LibraryManagement5
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)


if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(LibraryManagement5)
endif()
