cmake_minimum_required(VERSION 3.26)
project(h5pp-add-subdirectory LANGUAGES C CXX)

option(H5PP_TEST_FIND_HDF5_FIRST "Have the parent project discover HDF5 before h5pp" OFF)
if(H5PP_TEST_FIND_HDF5_FIRST)
    find_package(HDF5 REQUIRED COMPONENTS C HL)
endif()

add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../../.." h5pp)

add_executable(h5pp-add-subdirectory ../find-package/main.cpp)
target_link_libraries(h5pp-add-subdirectory PRIVATE h5pp::h5pp)

enable_testing()
add_test(NAME h5pp-add-subdirectory COMMAND h5pp-add-subdirectory)
