# - Try to find the CHECK libraries
#  Once done this will define
#
#  CHECK_FOUND - system has check
#  CHECK_INCLUDE_DIR - the check include directory
#  CHECK_LIBRARIES - check library
#
#  This configuration file for finding libcheck is originally from
#  the opensync project. The originally was downloaded from here:
#  opensync.org/browser/branches/3rd-party-cmake-modules/modules/FindCheck.cmake
#
#  Copyright (c) 2007 Daniel Gollub <dgollub@suse.de>
#  Copyright (c) 2007 Bjoern Ricks  <b.ricks@fh-osnabrueck.de>
#
#  Redistribution and use is allowed according to the terms of the New
#  BSD license.
#  For details see the accompanying COPYING-CMAKE-SCRIPTS file.

find_package(PkgConfig QUIET)

# Take care about check.pc settings
pkg_check_modules(CHECK QUIET IMPORTED_TARGET check)

# Look for CHECK include dir and libraries
if (NOT CHECK_FOUND)
    if (CHECK_INSTALL_DIR)
        message(STATUS "Using override CHECK_INSTALL_DIR to find Check" )
        set(CHECK_INCLUDE_DIR  "${CHECK_INSTALL_DIR}/include")
        find_library(CHECK_LIBRARY NAMES check PATHS "${CHECK_INSTALL_DIR}/lib" )
        find_library(COMPAT_LIBRARY NAMES compat PATHS "${CHECK_INSTALL_DIR}/lib" )
        set(CHECK_LIBRARIES "${CHECK_LIBRARY}" "${COMPAT_LIBRARY}" )
    else()
        find_path(CHECK_INCLUDE_DIR check.h)
        find_library(CHECK_LIBRARIES NAMES check)
    endif()

    if (CHECK_INCLUDE_DIR AND CHECK_LIBRARIES)
        set(CHECK_FOUND 1 CACHE INTERNAL "Check found" FORCE)
        if (NOT Check_FIND_QUIETLY)
            message( STATUS "Found CHECK: ${CHECK_LIBRARIES}" )
        endif()
    else()
        if (Check_FIND_REQUIRED)
            message(FATAL_ERROR "Could NOT find CHECK")
        else()
            if (NOT Check_FIND_QUIETLY)
                message(STATUS "Could NOT find CHECK")
            endif()
        endif()
    endif()
endif()

# Hide advanced variables from CMake GUIs
mark_as_advanced(FORCE CHECK_INCLUDE_DIR CHECK_LIBRARIES)

#[=[
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(
    FOUND_VAR CHECK
    REQUIRED_VARS CHECK_LIBRARIES CHECK_INCLUDE_DIR
)
#]=]
