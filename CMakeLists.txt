cmake_minimum_required(VERSION 3.10)
project(voro++ VERSION 0.4.6 LANGUAGES CXX)

# C++ Standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files for the library
set(VORO_LIB_SOURCES
    src/VoroCell.cc
    src/Common.cc
    src/Container.cc
    src/UnitCell.cc
    src/VoroCompute.cc
    src/CLoops.cc
    src/VoroBase.cc
    src/Wall.cc
    src/PreContainer.cc
    src/ContainerPrd.cc
    src/PlotUtils.cc
)

# Headers for the library
set(VORO_HEADERS
    src/voro++.hh
    src/CLoops.hh
    src/VoroCell.hh
    src/Common.hh
    src/config.hh
    src/Container.hh
    src/ContainerPrd.hh
    src/rad_option.hh
    src/PreContainer.hh
    src/UnitCell.hh
    src/VoroBase.hh
    src/VoroCompute.hh
    src/Wall.hh
    src/worklist.hh
    src/PlotUtils.hh
)

# Create library
add_library(voro++ STATIC ${VORO_LIB_SOURCES})

# Include directory
target_include_directories(voro++ PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/voro++>
)

# Create executable
add_executable(voro_exec apps/voro_cli.cc)
target_link_libraries(voro_exec PRIVATE voro++)
set_target_properties(voro_exec PROPERTIES OUTPUT_NAME voro++)

# Install rules
include(GNUInstallDirs)

install(TARGETS voro++ voro_exec
    EXPORT voro++-targets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(FILES ${VORO_HEADERS}
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/voro++
)

install(EXPORT voro++-targets
    FILE voro++Config.cmake
    NAMESPACE voro++::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/voro++
)

# Testing
enable_testing()

add_executable(test_cell tests/test_cell.cc)
target_link_libraries(test_cell PRIVATE voro++)
target_include_directories(test_cell PRIVATE tests)
add_test(NAME test_cell COMMAND test_cell)

add_executable(test_container tests/test_container.cc)
target_link_libraries(test_container PRIVATE voro++)
target_include_directories(test_container PRIVATE tests)
add_test(NAME test_container COMMAND test_container)

add_executable(test_wall tests/test_wall.cc)
target_link_libraries(test_wall PRIVATE voro++)
target_include_directories(test_wall PRIVATE tests)
add_test(NAME test_wall COMMAND test_wall)

add_executable(test_periodic tests/test_periodic.cc)
target_link_libraries(test_periodic PRIVATE voro++)
target_include_directories(test_periodic PRIVATE tests)
add_test(NAME test_periodic COMMAND test_periodic)
