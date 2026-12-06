cmake_minimum_required(VERSION 3.16)
project(ITE103FINALSPROJv1_3)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Change this to your actual Qt version and kit
set(CMAKE_PREFIX_PATH "C:/Qt/6.12.0/mingw_64")

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql PrintSupport)



set(CMAKE_AUTOMOC ON)

add_executable(ITE103FINALSPROJv1_3
    main.cpp
    Database.cpp
    PasswordHash.cpp
    LoginSystem.cpp
    LoginDialog.cpp
    MainWindow.cpp
    Grade.cpp
    StudentRecordManager.cpp
)

target_link_libraries(ITE103FINALSPROJv1_3 PRIVATE
    Qt6::Widgets
    Qt6::Sql
    Qt6::PrintSupport
)

configure_file(students.txt students.txt COPYONLY)
configure_file(grades.txt grades.txt COPYONLY)

