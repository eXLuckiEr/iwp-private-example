# Private IWP repository (example): closed plugins + product profiles of special builds.
# The open platform is not copied here: it is the git submodule iwp/ (a pinned commit of
# https://github.com/eXLuckiEr/InstrumentWorkbench). This file only tells it where our plugins and
# our product profile are, and builds everything as one project: host, SDK, open and closed plugins.
cmake_minimum_required(VERSION 3.21)
project(IwpPrivateExample LANGUAGES CXX)

# Where the open IWP is:
#   1. the submodule iwp/ (normal case: a pinned version of IWP);
#   2. without the submodule: a checkout of InstrumentWorkbench next to this repository
#      (work on the SDK and a plugin at the same time, or before the submodule is added);
#   3. any other place: -DIWP_SOURCE_DIR=<path to InstrumentWorkbench>.
set(IWP_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/iwp" CACHE PATH "Source tree of the open IWP")
if(NOT EXISTS "${IWP_SOURCE_DIR}/CMakeLists.txt")
    get_filename_component(_iwp_sibling "${CMAKE_CURRENT_SOURCE_DIR}/../InstrumentWorkbench" ABSOLUTE)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/iwp/CMakeLists.txt")
        set(IWP_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/iwp" CACHE PATH "Source tree of the open IWP" FORCE)
    elseif(EXISTS "${_iwp_sibling}/CMakeLists.txt")
        set(IWP_SOURCE_DIR "${_iwp_sibling}" CACHE PATH "Source tree of the open IWP" FORCE)
    else()
        message(FATAL_ERROR "IWP not found in ${IWP_SOURCE_DIR}.\n"
                            "Run: git submodule update --init\n"
                            "or put InstrumentWorkbench next to this repository,\n"
                            "or pass -DIWP_SOURCE_DIR=<path to InstrumentWorkbench>")
    endif()
endif()
message(STATUS "IWP sources: ${IWP_SOURCE_DIR}")

# What IWP builds: one of our profiles (products/<name>.cmake: open and closed plugins together)
# and our plugin directory. Another special build: -DIWP_PRIVATE_PRODUCT=<name>.
set(IWP_PRIVATE_PRODUCT "example" CACHE STRING "Product profile: products/<name>.cmake of this repository")
set(IWP_PRODUCT_FILE "${CMAKE_CURRENT_SOURCE_DIR}/products/${IWP_PRIVATE_PRODUCT}.cmake")
set(IWP_PLUGIN_ROOTS "${CMAKE_CURRENT_SOURCE_DIR}/plugins")

enable_testing()   # ctest in this build directory also runs the tests of IWP
add_subdirectory("${IWP_SOURCE_DIR}" iwp)
