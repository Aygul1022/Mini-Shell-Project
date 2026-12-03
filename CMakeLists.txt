
cmake_minimum_required(VERSION 3.18)

project(LinuxMiniShell LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_GUI "Build the Qt terminal window" ON)
if(BUILD_GUI)
# Find Qt 6 and the terminal widget library.
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(PkgConfig REQUIRED)

pkg_check_modules(
    QTermWidget
    REQUIRED
    IMPORTED_TARGET
    qtermwidget6
)
endif()

# Existing command-line Mini-Shell.
add_executable(mini-shell
    src/main.cpp
    src/builtins/builtins.cpp
    src/parser/parser.cpp
    src/parser/tokenizer.cpp
    src/process/executor.cpp
    src/process/pipeline_executor.cpp
)

target_compile_options(mini-shell PRIVATE -Wall -Wextra -Wpedantic)
if(BUILD_GUI)
# New graphical terminal application.
add_executable(mini-shell-gui
    src/ui/main.cpp
    src/ui/MainWindow.cpp
    src/ui/MainWindow.h
    src/ui/session/TerminalSession.cpp
    src/ui/session/TerminalSession.h
)

# Generate Qt's meta-object code for signals and slots.
set_target_properties(mini-shell-gui
    PROPERTIES AUTOMOC ON
)

target_link_libraries(mini-shell-gui
    PRIVATE
    Qt6::Widgets
    PkgConfig::QTermWidget
)
endif()

include(CTest)
if(BUILD_TESTING)
    if(BUILD_GUI)
        add_executable(gui-session-test tests/ui_session/automated.cpp
            src/ui/session/TerminalSession.cpp src/ui/session/TerminalSession.h)
        set_target_properties(gui-session-test PROPERTIES AUTOMOC ON)
        target_include_directories(gui-session-test PRIVATE src/ui/session)
        target_link_libraries(gui-session-test PRIVATE Qt6::Widgets PkgConfig::QTermWidget)
        add_test(NAME gui-session COMMAND gui-session-test $<TARGET_FILE:mini-shell>)
        set_tests_properties(gui-session PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen" TIMEOUT 15)
    endif()
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    add_test(NAME shell-regression COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_SOURCE_DIR}/tests/parser_integration_test.py $<TARGET_FILE:mini-shell>)
    add_test(NAME job-control COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_SOURCE_DIR}/tests/job_control_test.py $<TARGET_FILE:mini-shell>)
    add_executable(job-table-test src/jobs/job_table_test.cpp)
    add_test(NAME job-table COMMAND job-table-test)
    add_executable(job-parser-test src/jobs/job_parser_integration_test.cpp
        src/parser/parser.cpp src/parser/tokenizer.cpp)
    add_test(NAME job-parser COMMAND job-parser-test)
endif()
