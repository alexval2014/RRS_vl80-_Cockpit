file(GLOB SOURCES CONFIGURE_DEPENDS src/*.cpp include/*.h)
add_library(vl80-equipment STATIC ${SOURCES})
target_include_directories(vl80-equipment PUBLIC include PRIVATE ../vl80s/include)
target_link_libraries(vl80-equipment PUBLIC device core)
