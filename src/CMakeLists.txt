add_subdirectory(hyperiond)

# The following standalone binaries compiled if requested
if(ENABLE_REMOTE_CTL)
	add_subdirectory(hyperion-remote)
endif()

add_subdirectory(grabberapp)
