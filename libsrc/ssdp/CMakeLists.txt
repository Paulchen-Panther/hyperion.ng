# SSDP client (discovery), usable by standalone tools without any Hyperion core dependency
add_library(ssdp-discover
	${CMAKE_SOURCE_DIR}/include/ssdp/SSDPDiscover.h
	${CMAKE_SOURCE_DIR}/libsrc/ssdp/SSDPDiscover.cpp
)

target_link_libraries(ssdp-discover
	hyperion-utils
	Qt${QT_VERSION_MAJOR}::Network
)

# SSDP server, announces the webserver (hyperiond only)
add_library(ssdp
	${CMAKE_SOURCE_DIR}/include/ssdp/SSDPHandler.h
	${CMAKE_SOURCE_DIR}/include/ssdp/SSDPServer.h
	${CMAKE_SOURCE_DIR}/libsrc/ssdp/SSDPDescription.h
	${CMAKE_SOURCE_DIR}/libsrc/ssdp/SSDPHandler.cpp
	${CMAKE_SOURCE_DIR}/libsrc/ssdp/SSDPServer.cpp
)

target_link_libraries(ssdp
	webserver
	hyperion-utils
)
