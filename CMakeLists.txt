#=============================================================================
# Minimum required CMake version is 3.10.0
#=============================================================================

cmake_minimum_required(VERSION 3.10.0)
message(STATUS "CMake Version: ${CMAKE_VERSION}")

#=============================================================================
# CMake policies
#=============================================================================

# Disable passing /W3 by default on MSVC
if(POLICY CMP0092)
	cmake_policy(SET CMP0092 NEW)
endif()

# Avoid warning about DOWNLOAD_EXTRACT_TIMESTAMP
if(POLICY CMP0135)
	cmake_policy(SET CMP0135 NEW)
endif()

#=============================================================================
# Our main project :)
#=============================================================================

project(hyperion)

#=============================================================================
# Set the required Cxx standard
#=============================================================================

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_COMPILER_IS_GNUCXX)
	add_compile_options(-Wno-psabi)
endif()

#=============================================================================
# Suppress warnings from external dependencies only
# Note: Project code warnings are NOT suppressed - use SYSTEM includes for external headers
#=============================================================================

if(MSVC)
	# Only suppress C4996 deprecation warnings for CRT functions (used across the project)
	# All other warnings from external headers are suppressed via SYSTEM include directories
	add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
endif()

#=============================================================================
# Instruct CMake to run moc automatically when needed and auto prepare .qrc files
#=============================================================================

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

#=============================================================================
# Append our cmake module path (for include, find, etc.)
# Include the helper macros/functions
#=============================================================================

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(HelperMacros)
include(HelperFunctions)

#=============================================================================
# Use compiler cache (ccache or buildcache) as compiler launcher
#=============================================================================

option(USE_COMPILER_CACHE "Enable compiler cache (ccache or buildcache)" OFF)
if(USE_COMPILER_CACHE)
	find_program(CACHE_PROG ccache)
	if(NOT CACHE_PROG)
		find_program(CACHE_PROG buildcache)
	endif()
	if(CACHE_PROG)
		message(STATUS "Building with compiler cache: ${CACHE_PROG}")
		set(CMAKE_C_COMPILER_LAUNCHER   ${CACHE_PROG})
		set(CMAKE_CXX_COMPILER_LAUNCHER ${CACHE_PROG})
	else()
		message(STATUS "No compiler cache found (ccache/buildcache); building without")
	endif()
endif()

#=============================================================================
# Set output directories and add the project/dependencies include directory
#=============================================================================

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

if(MSVC)
	foreach(CONFIG_TYPE "RELEASE" "DEBUG" "RELWITHDEBINFO" "MINSIZEREL")
		set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CONFIG_TYPE} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})
		set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_${CONFIG_TYPE} ${CMAKE_LIBRARY_OUTPUT_DIRECTORY})
		set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_${CONFIG_TYPE} ${CMAKE_ARCHIVE_OUTPUT_DIRECTORY})
	endforeach()
endif()

# Mark external dependencies as SYSTEM to suppress warnings from external headers
include_directories(SYSTEM ${CMAKE_SOURCE_DIR}/dependencies/include)
# Project includes - warnings are enabled
include_directories(${CMAKE_SOURCE_DIR}/include)

#=============================================================================
# Parse semantic version of version file and write version to config
# Determine branch name and build id
#=============================================================================

file (STRINGS ".version" HYPERION_VERSION)
SetVersionNumber(HYPERION ${HYPERION_VERSION})
set(DEFAULT_JSON_CONFIG_FILE ${CMAKE_CURRENT_SOURCE_DIR}/settings/hyperion.settings.json.default)
file(READ ${DEFAULT_JSON_CONFIG_FILE} DEFAULT_JSON_CONFIG_VAR)
string(REPLACE "configVersionValue" ${HYPERION_VERSION} DEFAULT_JSON_CONFIG_VAR "${DEFAULT_JSON_CONFIG_VAR}")
file(WRITE ${CMAKE_BINARY_DIR}/settings/hyperion.settings.json.default "${DEFAULT_JSON_CONFIG_VAR}")

include(GitVersion)
message(STATUS "Current Version: ${HYPERION_VERSION}")

#=============================================================================
# Set build timestamp
#=============================================================================

# Get the current UTC time in a cross-platform way
string(TIMESTAMP BUILD_TIMESTAMP "%Y-%m-%d %H:%M:%S" UTC)
add_compile_definitions(BUILD_TIMESTAMP="${BUILD_TIMESTAMP}")

message(STATUS " - Build: ${HYPERION_BUILD_ID} - ${BUILD_TIMESTAMP}")

#=============================================================================
# Set default build variables
#=============================================================================

# Grabber
set(DEFAULT_AMLOGIC                     OFF)
set(DEFAULT_DISPMANX                    OFF)
set(DEFAULT_DDA                         OFF)
set(DEFAULT_DRM                         OFF)
set(DEFAULT_DX                          OFF)
set(DEFAULT_FB                          OFF)
set(DEFAULT_MF                          OFF)
set(DEFAULT_OSX                         OFF)
set(DEFAULT_QT                          ON)
set(DEFAULT_V4L2                        OFF)
set(DEFAULT_AUDIO                       ON)
set(DEFAULT_X11                         OFF)
set(DEFAULT_XCB                         OFF)
set(DEFAULT_WAYLAND                     OFF)
set(DEFAULT_GAMESCOPE                   OFF)

# Input
set(DEFAULT_BOBLIGHT_SERVER             ON)
set(DEFAULT_CEC                         OFF)
set(DEFAULT_FLATBUF_SERVER              ON)
set(DEFAULT_PROTOBUF_SERVER             ON)

# Output
set(DEFAULT_FORWARDER                   ON)
set(DEFAULT_FLATBUF_CONNECT             ON)

# LED-Devices
set(DEFAULT_DEV_NETWORK                 ON)
set(DEFAULT_DEV_SERIAL                  ON)
set(DEFAULT_DEV_SPI                     OFF)
set(DEFAULT_DEV_TINKERFORGE             OFF)
set(DEFAULT_DEV_USB_HID                 ON)
set(DEFAULT_DEV_WS281XPWM               OFF)
set(DEFAULT_DEV_FTDI                    ON)

# Services
set(DEFAULT_EFFECTENGINE                ON)
set(DEFAULT_MDNS                        ON)

# Standalone binaries
set(DEFAULT_REMOTE_CTL                  ON)

# 3rd party libs
set(DEFAULT_USE_SYSTEM_LIBUSB_LIBS      OFF)
set(DEFAULT_USE_SYSTEM_LIBFTDI_LIBS     OFF)
set(DEFAULT_USE_SYSTEM_HIDAPI_LIBS      OFF)
set(DEFAULT_USE_SYSTEM_FLATBUFFERS_LIBS OFF)
set(DEFAULT_USE_SYSTEM_PROTO_LIBS       OFF)
set(DEFAULT_USE_SYSTEM_MBEDTLS_LIBS     OFF)
set(DEFAULT_USE_SYSTEM_QMDNS_LIBS       OFF)

# Tests
set(DEFAULT_TESTS                       OFF)

# Advanced features
set(DEFAULT_DEPLOY_DEPENDENCIES         ON)
set(DEFAULT_JSONCHECKS                  ON)
set(DEFAULT_EXPERIMENTAL                OFF)
set(DEFAULT_PROFILER                    OFF)
set(DEFAULT_GLOBAL_MEMORY_TRACKING      OFF)
set(DEFAULT_TRACE_IMAGE_MEMORY          OFF)
set(DEFAULT_TRACE_IMAGE_DATA_MEMORY     OFF)


# Build Hyperion with a reduced set of functionality, overwrites other default values
set(DEFAULT_HYPERION_LIGHT              OFF)

# Build Hyperion with pre-build dependencies
set(DEFAULT_PRE_BUILT_DEPS              OFF)

if(${CMAKE_SYSTEM} MATCHES "Linux")
	set(DEFAULT_DRM             ON)
	set(DEFAULT_FB              ON)
	set(DEFAULT_V4L2            ON)
	set(DEFAULT_DEV_SPI         ON)
	set(DEFAULT_DEV_TINKERFORGE ON)
	set(DEFAULT_CEC             ON)
elseif (WIN32)
	set(DEFAULT_DDA             ON)
	set(DEFAULT_MF              ON)
else()
	set(DEFAULT_FB              OFF)
	set(DEFAULT_V4L2            OFF)
	set(DEFAULT_DEV_SPI         OFF)
	set(DEFAULT_DEV_TINKERFORGE OFF)
	set(DEFAULT_CEC             OFF)
endif()

#=============================================================================
# Determine/Evaluate the current platform
#=============================================================================

if(NOT PLATFORM)
	set(PLATFORM)
	DeterminePlatform(PLATFORM)
	if(NOT PLATFORM)
		message(FATAL_ERROR "PLATFORM is not defined and could not be evaluated. Set -DPLATFORM=<rpi|amlogic|amlogic-dev|amlogic64|amlogic64-dev|x11|x11-dev|osx>")
	endif()
else()
	message(STATUS "PLATFORM: ${PLATFORM}")
endif()

if("${PLATFORM}" MATCHES "osx")
	# add specific prefix paths
	FIRSTSUBDIR(SUBDIRPY "/usr/local/opt/python3/Frameworks/Python.framework/Versions")
	set(CMAKE_PREFIX_PATH ${CMAKE_PREFIX_PATH} ${SUBDIRPY})

	include_directories("/opt/X11/include/")
	set(DEFAULT_OSX         ON)
	set(DEFAULT_AUDIO       OFF)
elseif ("${PLATFORM}" MATCHES "rpi")
	set(DEFAULT_DISPMANX   ON)
	set(DEFAULT_DEV_WS281XPWM  ON)
elseif ("${PLATFORM}" MATCHES "^amlogic")
	set(DEFAULT_AMLOGIC     ON)
    if("${PLATFORM}" MATCHES "-dev$")
		set(DEFAULT_AMLOGIC     ON)
		set(DEFAULT_QT          OFF)
		set(DEFAULT_CEC         OFF)
	endif()
elseif ("${PLATFORM}" MATCHES "^x11")
	set(DEFAULT_WAYLAND    ON)
	set(DEFAULT_GAMESCOPE  ON)
	set(DEFAULT_X11        ON)
	set(DEFAULT_XCB        ON)
	if("${PLATFORM}" MATCHES "-dev$")
		set(DEFAULT_DEV_WS281XPWM  ON)
	endif()
elseif ("${PLATFORM}" STREQUAL "imx6")
	set(DEFAULT_FB         ON)
endif()

# enable tests for -dev builds
if("${PLATFORM}" MATCHES "-dev$")
	set(DEFAULT_TESTS      ON)
endif()

string(TOUPPER "-DPLATFORM_${PLATFORM}" PLATFORM_DEFINE)
string(REPLACE "-DEV" "" PLATFORM_DEFINE "${PLATFORM_DEFINE}")
add_definitions(${PLATFORM_DEFINE})

#=============================================================================
# Set the build options
#=============================================================================

### Pre-built dependencies

setHyperionOption(USE_PRE_BUILT_DEPS "Build Hyperion with previously created dependencies (see also PRE_BUILT_DEPS_DIR)" ${DEFAULT_PRE_BUILT_DEPS})
setHyperionOption(FETCH_PRE_BUILT_DEPS "Download the pre-built dependencies if PRE_BUILT_DEPS_DIR is not set" ON)
set(PRE_BUILT_DEPS_DIR "" CACHE PATH "The folder in which the previously created dependencies are located")

if(USE_PRE_BUILT_DEPS AND NOT PRE_BUILT_DEPS_DIR)
	if(FETCH_PRE_BUILT_DEPS)
		# set PRE_BUILT_DEPS_DIR (empty on failure)
		include(cmake/FetchPreBuiltDeps.cmake)

		# Full build fallback
		if(NOT PRE_BUILT_DEPS_DIR)
			set(USE_PRE_BUILT_DEPS OFF)
		endif()
	else()
		message(FATAL_ERROR "The folder in which the previously created dependencies are located has not been defined. Please set PRE_BUILT_DEPS_DIR to this directory.")
	endif()
endif()

if(USE_PRE_BUILT_DEPS)
	# Handle expansion of the ~ to home directory
	if(PRE_BUILT_DEPS_DIR MATCHES "^~")
		string(REPLACE "~" "$ENV{HOME}" PRE_BUILT_DEPS_DIR "${PRE_BUILT_DEPS_DIR}")
	endif()

	# Check if the path is relative
	if(NOT IS_ABSOLUTE ${PRE_BUILT_DEPS_DIR})
		# Convert to absolute path based on the directory where CMake was executed
		get_filename_component(PRE_BUILT_DEPS_DIR "${CMAKE_SOURCE_DIR}/${PRE_BUILT_DEPS_DIR}" ABSOLUTE)
	endif()

	# Check if the directory exists
	if(NOT IS_DIRECTORY ${PRE_BUILT_DEPS_DIR})
		message(FATAL_ERROR "The specified PRE_BUILT_DEPS_DIR (${PRE_BUILT_DEPS_DIR}) does not exist.")
	endif()

	message(STATUS "Hyperion is build with previously created dependencies")
	message(STATUS "Pre-build dependencies path: ${PRE_BUILT_DEPS_DIR}")

	# Use pre-built dependencies
	set(DEFAULT_USE_SYSTEM_LIBUSB_LIBS      ON)
	set(DEFAULT_USE_SYSTEM_LIBFTDI_LIBS     ON)
	set(DEFAULT_USE_SYSTEM_HIDAPI_LIBS      ON)
	set(DEFAULT_USE_SYSTEM_FLATBUFFERS_LIBS ON)
	set(DEFAULT_USE_SYSTEM_PROTO_LIBS       ON)
	set(DEFAULT_USE_SYSTEM_MBEDTLS_LIBS     ON)
	set(DEFAULT_USE_SYSTEM_QMDNS_LIBS       ON)
endif()

### Hyperion Light Option

setHyperionOption(HYPERION_LIGHT "Build Hyperion with a reduced set of functionality" ${DEFAULT_HYPERION_LIGHT})

if(HYPERION_LIGHT)
	message(STATUS "HYPERION_LIGHT: Hyperion is build with a reduced set of functionality.")

	# Disable Screen/Video Grabbers
	set(DEFAULT_AMLOGIC                     OFF)
	set(DEFAULT_DDA                         OFF)
	set(DEFAULT_DISPMANX                    OFF)
	set(DEFAULT_DRM                         OFF)
	set(DEFAULT_DX                          OFF)
	set(DEFAULT_FB                          OFF)
	set(DEFAULT_MF                          OFF)
	set(DEFAULT_OSX                         OFF)
	set(DEFAULT_QT                          OFF)
	set(DEFAULT_V4L2                        OFF)
	set(DEFAULT_X11                         OFF)
	set(DEFAULT_XCB                         OFF)

	# Disable Audio Grabbers
	set(DEFAULT_AUDIO                       OFF)

	# Disable Input Servers
	set(DEFAULT_BOBLIGHT_SERVER             OFF)
	set(DEFAULT_CEC                         OFF)
	set(DEFAULT_FLATBUF_SERVER              OFF)
	set(DEFAULT_PROTOBUF_SERVER             OFF)

	# Disable Output Connectors
	set(DEFAULT_FORWARDER                   OFF)
	set(DEFAULT_FLATBUF_CONNECT             OFF)

	# Disable Services
	set(DEFAULT_EFFECTENGINE                OFF)
	set(DEFAULT_EXPERIMENTAL                OFF)
	set(DEFAULT_REMOTE_CTL                  OFF)

	set(DEFAULT_JSONCHECKS                  ON)
	set(DEFAULT_DEPLOY_DEPENDENCIES         ON)
endif()

### Grabber Options

hyperionOptionsSection("Grabber options")
setHyperionOption(ENABLE_AMLOGIC "Enable the AMLOGIC video grabber" ${DEFAULT_AMLOGIC})
setHyperionOption(ENABLE_DISPMANX "Enable the RPi dispmanx grabber" ${DEFAULT_DISPMANX})
setHyperionOption(ENABLE_DDA "Enable the DXGI DDA grabber" ${DEFAULT_DDA})
setHyperionOption(ENABLE_DRM "Enable the DRM grabber" ${DEFAULT_DRM} ENABLE_AMLOGIC ON)
setHyperionOption(ENABLE_DX "Enable the DirectX grabber" ${DEFAULT_DX})
setHyperionOption(ENABLE_FB "Enable the framebuffer grabber" ${DEFAULT_FB} ENABLE_AMLOGIC ON)
setHyperionOption(ENABLE_MF "Enable the Media Foundation grabber" ${DEFAULT_MF})
setHyperionOption(ENABLE_OSX "Enable the OSX grabber" ${DEFAULT_OSX})
setHyperionOption(ENABLE_QT "Enable the Qt grabber" ${DEFAULT_QT})
setHyperionOption(ENABLE_V4L2 "Enable the V4L2 grabber" ${DEFAULT_V4L2})
setHyperionOption(ENABLE_X11 "Enable the X11 grabber" ${DEFAULT_X11})
setHyperionOption(ENABLE_XCB "Enable the XCB grabber" ${DEFAULT_XCB})
setHyperionOption(ENABLE_WAYLAND "Enable the Wayland grabber (xdg-desktop-portal)" ${DEFAULT_WAYLAND})
setHyperionOption(ENABLE_GAMESCOPE "Enable the Gamescope grabber (direct PipeWire, no portal)" ${DEFAULT_GAMESCOPE})
setHyperionOption(ENABLE_AUDIO "Enable the AUDIO grabber" ${DEFAULT_AUDIO})

### Input Options

hyperionOptionsSection("Input options")
setHyperionOption(ENABLE_BOBLIGHT_SERVER "Enable BOBLIGHT server" ${DEFAULT_BOBLIGHT_SERVER})
setHyperionOption(ENABLE_CEC "Enable the libcec and CEC control" ${DEFAULT_CEC})
setHyperionOption(ENABLE_FLATBUF_SERVER "Enable Flatbuffers server" ${DEFAULT_FLATBUF_SERVER})
setHyperionOption(ENABLE_PROTOBUF_SERVER "Enable Protocol Buffers server" ${DEFAULT_PROTOBUF_SERVER})

### Output Options

hyperionOptionsSection("Output options")
setHyperionOption(ENABLE_FORWARDER "Enable Hyperion forwarding" ${DEFAULT_FORWARDER})
setHyperionOption(ENABLE_FLATBUF_CONNECT "Enable Flatbuffers connecting remotely" ${DEFAULT_FLATBUF_CONNECT} ENABLE_FORWARDER ON)

### LED-Device Options

hyperionOptionsSection("LED-Device options")
setHyperionOption(ENABLE_DEV_NETWORK "Enable the Network devices" ${DEFAULT_DEV_NETWORK})
setHyperionOption(ENABLE_DEV_SERIAL "Enable the Serial devices" ${DEFAULT_DEV_SERIAL})
setHyperionOption(ENABLE_DEV_SPI "Enable the SPI device" ${DEFAULT_DEV_SPI})
setHyperionOption(ENABLE_DEV_TINKERFORGE "Enable the TINKERFORGE device" ${DEFAULT_DEV_TINKERFORGE})
setHyperionOption(ENABLE_DEV_USB_HID "Enable the libusb and hid devices" ${DEFAULT_DEV_USB_HID})
setHyperionOption(ENABLE_DEV_WS281XPWM "Enable the WS281x-PWM device" ${DEFAULT_DEV_WS281XPWM})
setHyperionOption(ENABLE_DEV_FTDI "Enable the FTDI devices" ${DEFAULT_DEV_FTDI})

### Services Options

hyperionOptionsSection("Services options")
setHyperionOption(ENABLE_EFFECTENGINE "Enable Effect-Engine" ${DEFAULT_EFFECTENGINE})
setHyperionOption(ENABLE_MDNS "Enable mDNS (aka Zeroconf)" ${DEFAULT_MDNS})

### Standalone Binaries Options

hyperionOptionsSection("Standalone binaries")
setHyperionOption(ENABLE_REMOTE_CTL "Enable Hyperion remote control" ${DEFAULT_REMOTE_CTL})

### 3rd Party Libraries Options

hyperionOptionsSection("3rd party libs")

if(ENABLE_DEV_USB_HID OR ENABLE_DEV_FTDI)
	setHyperionOption(USE_SYSTEM_LIBUSB_LIBS "Use LibUSB library from system" ${DEFAULT_USE_SYSTEM_LIBUSB_LIBS})
endif()

if(ENABLE_DEV_FTDI)
	setHyperionOption(USE_SYSTEM_LIBFTDI_LIBS "Use LibFTDI library from system" ${DEFAULT_USE_SYSTEM_LIBFTDI_LIBS})
endif()

if(ENABLE_DEV_USB_HID)
	setHyperionOption(USE_SYSTEM_HIDAPI_LIBS "Use HIDAPI library from system" ${DEFAULT_USE_SYSTEM_HIDAPI_LIBS})
endif()

if(ENABLE_FLATBUF_SERVER OR ENABLE_FLATBUF_CONNECT)
	setHyperionOption(USE_SYSTEM_FLATBUFFERS_LIBS "Use FlatBuffers library from system" ${DEFAULT_USE_SYSTEM_FLATBUFFERS_LIBS})
endif()

if(ENABLE_PROTOBUF_SERVER)
	setHyperionOption(USE_SYSTEM_PROTO_LIBS "Use Protocol Buffers library from system" ${DEFAULT_USE_SYSTEM_PROTO_LIBS})
endif()

setHyperionOption(USE_SYSTEM_MBEDTLS_LIBS "Use mbedTLS library from system" ${DEFAULT_USE_SYSTEM_MBEDTLS_LIBS})

if(ENABLE_MDNS)
	setHyperionOption(USE_SYSTEM_QMDNS_LIBS "Use QMdnsEngine library from system" ${DEFAULT_USE_SYSTEM_QMDNS_LIBS})
endif()

### Tests Options

hyperionOptionsSection("Tests")
setHyperionOption(ENABLE_TESTS "Compile additional test applications" ${DEFAULT_TESTS})

### Advanced Features Options

hyperionOptionsSection("Advanced features:")
setHyperionOption(ENABLE_DEPLOY_DEPENDENCIES "Deploy with dependencies" ${DEFAULT_DEPLOY_DEPENDENCIES})
setHyperionOption(ENABLE_JSONCHECKS "Validate json schema files" ${DEFAULT_JSONCHECKS})
setHyperionOption(ENABLE_EXPERIMENTAL "Compile experimental features" ${DEFAULT_EXPERIMENTAL})
setHyperionOption(ENABLE_PROFILER "Enable profiler capabilities - NOT FOR RELEASE CODE" ${DEFAULT_PROFILER})
setHyperionOption(ENABLE_GLOBAL_MEMORY_TRACKING "Enable global memory tracking capabilities - NOT FOR RELEASE CODE" ${DEFAULT_GLOBAL_MEMORY_TRACKING})
setHyperionOption(ENABLE_TRACE_IMAGE_MEMORY "Enable Image memory tracking capabilities - NOT FOR RELEASE CODE" ${DEFAULT_TRACE_IMAGE_MEMORY})
setHyperionOption(ENABLE_TRACE_IMAGE_DATA_MEMORY "Enable ImageData memory tracking capabilities - NOT FOR RELEASE CODE" ${DEFAULT_TRACE_IMAGE_DATA_MEMORY})

removeIndent()

#=============================================================================
# Configure the predefined header file to pass selected options to the code
#=============================================================================

configure_file("${PROJECT_SOURCE_DIR}/HyperionConfig.h.in" "${PROJECT_BINARY_DIR}/HyperionConfig.h")
include_directories(${PROJECT_BINARY_DIR})

# Setup header file cleanup job
if(NOT CMAKE_VERSION VERSION_LESS "3.15")
	set_directory_properties(PROPERTIES ADDITIONAL_CLEAN_FILES ${CMAKE_BINARY_DIR}/HyperionConfig.h)
else()
	set_directory_properties(PROPERTIES ADDITIONAL_MAKE_CLEAN_FILES ${CMAKE_BINARY_DIR}/HyperionConfig.h)
endif()

#=============================================================================
# Check JSON files/schemas
#=============================================================================

if(ENABLE_JSONCHECKS OR ENABLE_EFFECTENGINE)
	if(CMAKE_VERSION VERSION_LESS "3.12")
		set(Python_ADDITIONAL_VERSIONS 3.5)
		find_package(PythonInterp 3.5 REQUIRED)
	else()
		find_package(Python3 3.5 REQUIRED)
		set(PYTHON_EXECUTABLE ${Python3_EXECUTABLE})
	endif()
endif()

if(ENABLE_JSONCHECKS)
	# check all json files
	file (GLOB_RECURSE HYPERION_SCHEMAS RELATIVE ${CMAKE_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/libsrc/*schema*.json)
	set(JSON_FILES ${CMAKE_BINARY_DIR}/settings/hyperion.settings.json.default	${HYPERION_SCHEMAS})

	execute_process (
		COMMAND ${PYTHON_EXECUTABLE} test/jsonchecks/checkjson.py ${JSON_FILES}
		WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
		RESULT_VARIABLE CHECK_JSON_FAILED
	)

	if(${CHECK_JSON_FAILED})
		message (FATAL_ERROR "check of json files failed")
	endif()

	if(ENABLE_EFFECTENGINE)
		execute_process (
			COMMAND ${PYTHON_EXECUTABLE} test/jsonchecks/checkeffects.py effects effects/schema
			WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
			RESULT_VARIABLE CHECK_EFFECTS_FAILED
		)
		if(${CHECK_EFFECTS_FAILED})
			message (FATAL_ERROR "check of json effect files failed")
		endif()
	endif()

	execute_process (
		COMMAND ${PYTHON_EXECUTABLE} test/jsonchecks/checkschema.py ${CMAKE_BINARY_DIR}/settings/hyperion.settings.json.default libsrc/hyperion/schema/schema-settings-default.json
		WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
		RESULT_VARIABLE CHECK_CONFIG_FAILED
	)

	if(${CHECK_CONFIG_FAILED})
		message (FATAL_ERROR "check of json default config failed")
	endif()
endif()

#=============================================================================
# Platform-specific tasks
#=============================================================================

# Search for Windows SDK
if(MSVC)
	find_package(WindowsSDK REQUIRED)
	message(STATUS "WINDOWS SDK: ${WINDOWSSDK_LATEST_DIR} (${WINDOWSSDK_LATEST_NAME})")
	message(STATUS "MSVC VERSION: ${MSVC_VERSION}")
endif()

# If Hyperion is deployed with all dependencies under Linux
# it is necessary to deactivate the linker option dtag
if(ENABLE_DEPLOY_DEPENDENCIES AND CMAKE_SYSTEM MATCHES "Linux")
	set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,--disable-new-dtags")
	set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -Wl,--disable-new-dtags")
	set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} -Wl,--disable-new-dtags")
	set(CMAKE_SKIP_BUILD_RPATH OFF)
	set(CMAKE_BUILD_WITH_INSTALL_RPATH ON)
	set(CMAKE_INSTALL_RPATH "$ORIGIN/../lib")
	set(CMAKE_INSTALL_RPATH_USE_LINK_PATH ON)
endif()

#=============================================================================
# Allow to overwrite QT base directory
# Either supply QTDIR as -DQTDIR=<path> to cmake or set and environment variable QTDIR pointing to the Qt installation
# For Windows and macOS, the default Qt installation path are tried to resolved automatically
#=============================================================================

if(NOT DEFINED QTDIR)
	if(DEFINED ENV{QTDIR})
		set(QTDIR $ENV{QTDIR})
	else()
		if(MSVC)
			FIRSTSUBDIR(SUBDIRQT "C:/Qt")
			if(NOT ${SUBDIRQT} STREQUAL "")
				if(${CMAKE_SYSTEM_PROCESSOR} MATCHES "aarch64|ARM64|arm64")
					set(QTDIR "${SUBDIRQT}/msvc2019_arm64")
				else()
					set(QTDIR "${SUBDIRQT}/msvc2019_64")
				endif()
			endif()
		elseif ("${PLATFORM}" MATCHES "osx")
			foreach(QT_VERSION 6 5)
				execute_process(
					COMMAND brew --prefix qt@${QT_VERSION}
					RESULT_VARIABLE DETECT_QT
					OUTPUT_VARIABLE QT_LOCATION
					ERROR_QUIET
					OUTPUT_STRIP_TRAILING_WHITESPACE
				)
				if(${DETECT_QT} EQUAL 0 AND EXISTS ${QT_LOCATION})
					set(QTDIR ${QT_LOCATION})
					break()
				endif()
			endforeach()
		endif()
	endif()
endif()

if(DEFINED QTDIR)
	message(STATUS "Add QTDIR: ${QTDIR} to CMAKE_PREFIX_PATH")
	list(PREPEND CMAKE_PREFIX_PATH
		${QTDIR}
		${QTDIR}/lib
	)
endif()

if(CMAKE_PREFIX_PATH)
	message(STATUS "CMAKE_PREFIX_PATH used: ${CMAKE_PREFIX_PATH}")
endif()

# find QT libs
find_package(QT NAMES Qt6 Qt5 COMPONENTS Core Gui Network Sql Widgets REQUIRED)
message(STATUS "Found Qt Version: ${QT_VERSION}")

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
	set(QT_MIN_VERSION "6.2.2")
else()
	set(QT_MIN_VERSION "5.9.0")
endif()

if("${QT_VERSION}" VERSION_LESS "${QT_MIN_VERSION}")
	message(FATAL_ERROR "Your Qt version is to old! Minimum required ${QT_MIN_VERSION}")
endif()

# Pseydo target WrapVulkanHeaders::WrapVulkanHeaders for Qt6
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6 AND NOT TARGET WrapVulkanHeaders::WrapVulkanHeaders)
	add_library(WrapVulkanHeaders::WrapVulkanHeaders INTERFACE IMPORTED)
endif()

find_package(Qt${QT_VERSION_MAJOR} ${QT_VERSION} COMPONENTS Core Gui Network Sql Widgets REQUIRED)

message(STATUS "Qt version used: ${QT_VERSION}")

if(CMAKE_SYSTEM_NAME MATCHES "Darwin" AND (${QT_VERSION_MAJOR} GREATER_EQUAL 6))
	set(OPENSSL_ROOT_DIR /usr/local/opt/openssl)
endif()

#=============================================================================
# Disable QT debug output for release builds
#=============================================================================
add_compile_definitions($<$<CONFIG:Release>:QT_NO_DEBUG_OUTPUT>)

#=============================================================================
# Add our Code
#=============================================================================

# Add the source/lib directories
add_subdirectory(dependencies)
add_subdirectory(resources)
add_subdirectory(libsrc)
add_subdirectory(src)
if(ENABLE_TESTS)
	add_subdirectory(test)
endif()

#=============================================================================
# Create uninstall target
#=============================================================================

configure_file("${CMAKE_CURRENT_SOURCE_DIR}/cmake/cmake_uninstall.cmake.in" "${CMAKE_CURRENT_BINARY_DIR}/cmake_uninstall.cmake" IMMEDIATE @ONLY)
add_custom_target(uninstall
	COMMAND ${CMAKE_COMMAND} -P ${CMAKE_CURRENT_BINARY_DIR}/cmake_uninstall.cmake
)

#=============================================================================
# Add Packaging
#=============================================================================

include(Packaging)
