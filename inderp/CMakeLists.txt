add_library (inderp INTERFACE)
set_target_properties(inderp PROPERTIES LINKER_LANGUAGE CXX)
target_include_directories (inderp INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
#target_include_directories (inderp INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/axis)
#target_include_directories (inderp INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/interpolator)

