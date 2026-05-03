cmake_minimum_required(VERSION 3.16)
project(PetGame VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 REQUIRED COMPONENTS Core Widgets)

set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/Pet.cpp
    src/StartWidget.cpp
    src/MainWidget.cpp
)

set(HEADERS
    src/MainWindow.h
    src/Pet.h
    src/StartWidget.h
    src/MainWidget.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_link_libraries(${PROJECT_NAME} PRIVATE Qt5::Core Qt5::Widgets)

if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE TRUE)
    
    if(MSVC)
        target_compile_options(${PROJECT_NAME} PRIVATE "/utf-8")
    endif()
endif()
