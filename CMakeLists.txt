cmake_minimum_required(VERSION 3.16)

project(Second_Hand_Book_Store VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_PREFIX_PATH "/home/hayden/Qt/6.8.2/gcc_64/lib/cmake/Qt6")

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(SQLite3)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Gui)


set(PROJECT_SOURCES
        src/main.cpp
        src/mainwindow.cpp
        src/mainwindow.h
        src/database.h
        src/database.cpp
        #src/sqlite3.c
        src/bookmodel.h
        src/bookmodel.cpp
        src/bookdelegate.h
        src/bookdelegate.cpp
        stylesheets.qss
        src/cartaddwidget.h
        src/cartaddwidget.cpp
        src/cartdelegate.h
        src/cartdelegate.cpp
        src/cartwindow.h
        src/cartwindow.cpp
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
  qt_add_executable(Second_Hand_Book_Store
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        src/bookmodel.h src/bookmodel.cpp
        src/bookdelegate.h src/bookdelegate.cpp

        src/cartaddwidget.h src/cartaddwidget.cpp
        src/cartmodel.h src/cartmodel.cpp
        src/cartdelegate.h src/cartdelegate.cpp
        src/cartwindow.h src/cartwindow.cpp
        src/inputlayout.h src/inputlayout.cpp
        src/addwindow.h src/addwindow.cpp
        src/editwindow.h src/editwindow.cpp
        src/cartlog.h src/cartlog.cpp
        src/logwindow.h src/logwindow.cpp
        src/cartremovewidget.h src/cartremovewidget.cpp
    )
  # Define target properties for Android with Qt 6 as:
  #    set_property(TARGET Second_Hand_Book_Store APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
  #                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
  # For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
  if(ANDROID)
    add_library(Second_Hand_Book_Store SHARED
            ${PROJECT_SOURCES}
        )
    # Define properties for Android with Qt 5 after find_package() calls as:
    #    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
  else()
    add_executable(Second_Hand_Book_Store
            ${PROJECT_SOURCES}
        )
  endif()
endif()

target_link_libraries(Second_Hand_Book_Store PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_link_libraries(Second_Hand_Book_Store PRIVATE SQLite::SQLite3)
target_link_libraries(Second_Hand_Book_Store PRIVATE Qt${QT_VERSION_MAJOR}::Gui)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.Second_Hand_Book_Store)
endif()
set_target_properties(Second_Hand_Book_Store PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS Second_Hand_Book_Store
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
  qt_finalize_executable(Second_Hand_Book_Store)
endif()
