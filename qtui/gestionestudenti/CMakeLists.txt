cmake_minimum_required(VERSION 3.20)

project(gestionestudenti VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)
find_package(Threads REQUIRED)

qt_standard_project_setup(REQUIRES 6.10)

get_filename_component(STUDENT_CORE_DIR
    "${CMAKE_CURRENT_LIST_DIR}/../../src"
    ABSOLUTE
)

# Content of downloaded design from Figma to Qt or similar
if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/importedcontent/CMakeLists.txt")
    add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/importedcontent)
endif()

qt_add_executable(appgestionestudenti
    main.cpp
    "${STUDENT_CORE_DIR}/cpp/GestioneStudenti.cpp"
    "${STUDENT_CORE_DIR}/cpp/Studente.cpp"
)

qt_add_qml_module(appgestionestudenti
    URI gestionestudenti
    QML_FILES
    Main.qml
    SOURCES gestionestudenticontroller.h gestionestudenticontroller.cpp
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appgestionestudenti PROPERTIES
    #    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appgestionestudenti
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_include_directories(appgestionestudenti
    PRIVATE "${STUDENT_CORE_DIR}/hpp"
)

target_link_libraries(appgestionestudenti
    PRIVATE Qt6::Quick Threads::Threads
)

install(TARGETS appgestionestudenti
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
