# Common base classes (Grabber, GrabberWrapper) shared by all grabber implementations.
# Must not depend on the "hyperion" target so that standalone grabber tools stay lightweight.
add_library(grabber-base
	${CMAKE_SOURCE_DIR}/include/hyperion/Grabber.h
	${CMAKE_SOURCE_DIR}/include/hyperion/GrabberWrapper.h
	${CMAKE_SOURCE_DIR}/libsrc/grabber/base/Grabber.cpp
	${CMAKE_SOURCE_DIR}/libsrc/grabber/base/GrabberWrapper.cpp
)

target_link_libraries(grabber-base
	grabber
	events
	hyperion-utils
	Qt${QT_VERSION_MAJOR}::Core
	Qt${QT_VERSION_MAJOR}::Gui
)
