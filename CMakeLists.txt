###########################################################################
# CMakeLists.txt generated for component libstitch
# Product type: STATIC library
###########################################################################
cmake_minimum_required(VERSION 3.12)
project(libstitch)

# Propagate the CMAKE_EXPORT_COMPILE_COMMANDS variable from the 
# environment if it is defined as an environment variable, but not as a 
# CMake variable. This is to work around a bug in CMake 3.19 when the 
# "NMake Makefiles" generator is selected.
if(DEFINED ENV{CMAKE_EXPORT_COMPILE_COMMANDS} AND NOT DEFINED CMAKE_EXPORT_COMPILE_COMMANDS)
    set(CMAKE_EXPORT_COMPILE_COMMANDS $ENV{CMAKE_EXPORT_COMPILE_COMMANDS})
endif()

# Define common variables that are used within the whole project.
set(SYSLIB_PREFIX $<IF:$<AND:$<BOOL:${WIN32}>,$<NOT:$<BOOL:${MINGW}>>>,lib,>)

###########################################################################
## Path variables
###########################################################################
# Derive an absolute path to the code generation anchor folder.
get_filename_component(START_DIR ../../.. ABSOLUTE)


# Additional variables that are defined conditionally.
if("${CMAKE_CURRENT_BINARY_DIR}" STREQUAL "${CMAKE_CURRENT_SOURCE_DIR}")
    set(BINARY_START_DIR "${START_DIR}")
else()
    set(BINARY_START_DIR "${CMAKE_BINARY_DIR}")
endif()


find_package(PkgConfig REQUIRED)
pkg_check_modules(FFTW IMPORTED_TARGET REQUIRED fftw3)

if(NOT FFTW_ROOT AND DEFINED ENV{FFTWDIR})
    set(FFTW_ROOT $ENV{FFTWDIR})
endif()

find_library(
    FFTW_DOUBLE_THREADS_LIB
    NAMES "fftw3_threads"
    PATHS ${PKG_FFTW_LIBRARY_DIRS} ${LIB_INSTALL_DIR}
)

if (FFTW_DOUBLE_THREADS_LIB)
    set(FFTW_DOUBLE_THREADS_LIB_FOUND TRUE)
    set(FFTW_LIBRARIES ${FFTW_LIBRARIES} ${FFTW_DOUBLE_THREADS_LIB})
    add_library(FFTW::DoubleThreads INTERFACE IMPORTED)
    set_target_properties(FFTW::DoubleThreads
        PROPERTIES INTERFACE_INCLUDE_DIRECTORIES "${FFTW_INCLUDE_DIRS}"
        INTERFACE_LINK_LIBRARIES "${FFTW_DOUBLE_THREADS_LIB}"
    )
else()
    set(FFTW_DOUBLE_THREADS_LIB_FOUND FALSE)
endif()

include_directories(PkgConfig::FFTW)

INCLUDE_DIRECTORIES( "${CMAKE_SOURCE_DIR}/stitch/include"  "${CMAKE_SOURCE_DIR}/include " )

FILE(GLOB MATH_SOURCES "include/*.h" "include/*.cuh" )



###########################################################################
## Required packages
###########################################################################
find_package(OpenMP REQUIRED)

###########################################################################
## System Libraries
###########################################################################
find_library(FOUND_LIBM m NO_SYSTEM_ENVIRONMENT_PATH PATHS ${CMAKE_C_IMPLICIT_LINK_DIRECTORIES} ${CMAKE_CXX_IMPLICIT_LINK_DIRECTORIES})

###########################################################################
## Target definition and commands
###########################################################################

# Definition of target "libstitch".
add_library(libstitch STATIC 
    src/coder_builtinFFTW_lock.c
    src/coder_posix_time.c
    src/get_rotZ_data.c
    src/rt_nonfinite.c
    src/rtGetNaN.c
    src/rtGetInf.c
    src/get_rotZ_initialize.c
    src/get_rotZ_terminate.c
    src/get_rotZ.c
    src/fftn.c
    src/PlanCacheManager.c
    src/StandaloneFFTW3Interface.c
    src/PlanCache.c
    src/BoundedArray.c
    src/Cartesian_to_polar.c
    src/linspace.c
    src/interp2.c
    src/bsearch.c
    src/fft2.c
    src/ifft2.c
    src/get_shift3D.c
    src/tic.c
    src/timeKeeper.c
    src/ifftn.c
    src/toc.c
    src/CoderTimeAPI.c
    src/fftshift.c
    src/get_rotZ_emxutil.c
    src/get_rotZ_emxAPI.c)

# Set properties for target "get_rotZ".
set_target_properties(libstitch PROPERTIES PREFIX ""
    POSITION_INDEPENDENT_CODE ON
    RUNTIME_OUTPUT_DIRECTORY "${BINARY_START_DIR}/$<0:>"
    LIBRARY_OUTPUT_DIRECTORY "${BINARY_START_DIR}/$<0:>"
    ARCHIVE_OUTPUT_DIRECTORY "${BINARY_START_DIR}/$<0:>")

# Specify language features required for target "get_rotZ".
target_compile_features(libstitch PUBLIC c_std_99)

# Specify compiler preprocessor definitions for target "get_rotZ".
target_compile_definitions(libstitch PRIVATE -DMODEL=libstitch)

# Specify include directories for target "libstitch".
target_include_directories(libstitch PUBLIC $<BUILD_INTERFACE:${START_DIR}/>
    $<INSTALL_INTERFACE:$<INSTALL_PREFIX>/>
    $<BUILD_INTERFACE:${START_DIR}>
    $<INSTALL_INTERFACE:$<INSTALL_PREFIX>>
    $<BUILD_INTERFACE:${MATLAB_ROOT}/extern/include>)

# Specify library link dependencies for target "libstitch".  CMake 
# generator expressions are used to create a CMakeLists.txt file that 
# supports multiple platforms with differently named system library 
# dependencies.
target_link_libraries(libstitch INTERFACE 
    $<$<BOOL:${FOUND_LIBM}>:m>
    OpenMP::OpenMP_C
    OpenMP::OpenMP_CXX)


###########################################################################
## Build success message
###########################################################################
add_custom_command(TARGET libstitch POST_BUILD
     COMMAND ${CMAKE_COMMAND} -E cmake_echo_color --cyan "\\#\\#\\# Created STATIC library: $<TARGET_FILE:libstitch>")

###########################################################################
## Call toolchain hook function if defined
###########################################################################
if(COMMAND toolchain_target_hook)
    toolchain_target_hook(libstitch)
endif()
