# FSM: Finite State Machine Library

# At LEAST 2.8 but newer is better
cmake_minimum_required(VERSION 3.2 FATAL_ERROR)

# Must use GNUInstallDirs to install libraries into correct
# locations on all platforms.
include(GNUInstallDirs)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

option (BUILD_TESTS "Build FSM test suite" OFF)

# Define library. Only source files here!
project(fsm_library VERSION 0.1 LANGUAGES CXX)

add_library(fsm SHARED
    src/fsm.cc
    src/basetransition.cc
    src/basestate.cc
    src/baseevent.cc
    src/basecommand.cc
)

#add_library(youBotModel include/test/youbot_armmodel.cc
#)

set_target_properties(fsm PROPERTIES LINKER_LANGUAGE CXX)

# Define headers for this library. PUBLIC headers are used for
# compiling the library, and will be added to consumers' build
# paths.
target_include_directories(fsm PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/fsm>
    $<INSTALL_INTERFACE:include>
    PRIVATE src)

# If we have compiler requirements for this library, list them
# here
target_compile_features(fsm
    PUBLIC
        cxx_auto_type
        cxx_range_for
        cxx_variadic_templates
)

# Depend on a library that we defined in the top-level file
#target_link_libraries(lib
#    boost
#    MyOtherLibrary)

# 'make install' to the correct locations (provided by GNUInstallDirs).
install(TARGETS fsm EXPORT fsmConfig
    ARCHIVE  DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY  DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME  DESTINATION ${CMAKE_INSTALL_BINDIR})  # This is for Windows
install(DIRECTORY include/fsm DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

# This makes the project importable from the install directory
# Put config file in per-project dir (name MUST match), can also
# just go into 'cmake'.
install(EXPORT fsmConfig DESTINATION share/fsm/cmake)

# This makes the project importable from the build directory
export(TARGETS fsm FILE fsmConfig.cmake)


if(BUILD_TESTS)
    # Every library has unit tests, of course
    add_executable(taskTestFSM test/taskTestFSM.cc)
    
    target_link_libraries(taskTestFSM fsm)
    
    add_test(taskTestFSM taskTestFSM)
endif(BUILD_TESTS)
