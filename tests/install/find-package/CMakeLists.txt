cmake_minimum_required(VERSION 3.26)
project(h5pp-install-find-package LANGUAGES C CXX)

option(H5PP_TEST_FIND_HDF5_FIRST "Have the parent project discover HDF5 before h5pp" OFF)
if(H5PP_TEST_FIND_HDF5_FIRST)
    find_package(HDF5 REQUIRED COMPONENTS C HL)
endif()

find_package(h5pp 2.0 REQUIRED CONFIG)

# The discovery presets exercise a dual-linkage HDF5 installation. Keep
# the default consumer independent of the package's target conventions.
if(H5PP_TEST_EXPECT_LINKAGE)
    if(NOT HDF5_CONFIG OR NOT HDF5_LIB_TYPE STREQUAL H5PP_TEST_EXPECT_LINKAGE)
        message(FATAL_ERROR "Expected ${H5PP_TEST_EXPECT_LINKAGE} HDF5 from config mode, got '${HDF5_LIB_TYPE}' from '${HDF5_CONFIG}'")
    endif()
    string(TOUPPER "${H5PP_TEST_EXPECT_LINKAGE}_LIBRARY" expected_type)
    get_target_property(hdf5_targets h5pp::hdf5 INTERFACE_LINK_LIBRARIES)
    foreach(lib IN LISTS hdf5_targets)
        get_target_property(actual_type "${lib}" TYPE)
        if(NOT actual_type STREQUAL expected_type)
            message(FATAL_ERROR "h5pp links ${lib} as ${actual_type}, expected ${expected_type}")
        endif()
    endforeach()
elseif(H5PP_TEST_EXPECT_MODULE)
    if(NOT TARGET HDF5::HDF5)
        message(FATAL_ERROR "Expected the HDF5::HDF5 target from FindHDF5")
    endif()
    if(HDF5_NO_FIND_PACKAGE_CONFIG_FILE AND HDF5_CONFIG)
        message(FATAL_ERROR "Module-only discovery unexpectedly loaded ${HDF5_CONFIG}")
    endif()
endif()

add_executable(h5pp-install-find-package main.cpp)
target_link_libraries(h5pp-install-find-package PRIVATE h5pp::h5pp)

install(TARGETS h5pp-install-find-package RUNTIME DESTINATION .)

enable_testing()
add_test(NAME h5pp-install-find-package
    COMMAND "${CMAKE_INSTALL_PREFIX}/h5pp-install-find-package${CMAKE_EXECUTABLE_SUFFIX}")
set_tests_properties(h5pp-install-find-package PROPERTIES WORKING_DIRECTORY "${CMAKE_INSTALL_PREFIX}")
