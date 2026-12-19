# Build imported sources without modifying the upstream snapshot.
set(UPSTREAM "${PROJECT_SOURCE_DIR}/third_party/ep1m-klub")
add_library(vl80-klub-core STATIC
  "${UPSTREAM}/ep1m-equipment/src/klub.cpp"
  "${UPSTREAM}/ep1m-equipment/include/klub.h"
  "${UPSTREAM}/ep1m-equipment/include/klub-stations.h")
target_include_directories(vl80-klub-core PUBLIC "${UPSTREAM}/ep1m-equipment/include")
target_link_libraries(vl80-klub-core PUBLIC device core CfgReader filesystem Qt6::Core Qt6::Xml)

file(GLOB DISPLAY_SOURCES CONFIGURE_DEPENDS "${UPSTREAM}/club-u-display/src/*.cpp" "${UPSTREAM}/club-u-display/include/*.h" "${UPSTREAM}/club-u-display/resources/*.qrc")
add_library(club-u-display SHARED ${DISPLAY_SOURCES})
target_include_directories(club-u-display PRIVATE "${UPSTREAM}/club-u-display/include" "${UPSTREAM}/ep1m/include" "${UPSTREAM}/ep1m-equipment/include")
target_link_libraries(club-u-display PRIVATE Qt6::Xml Qt6::Gui Qt6::Widgets Qt6::OpenGL CfgReader device display core)
set_target_properties(club-u-display PROPERTIES AUTOMOC ON AUTORCC ON AUTOUIC ON PREFIX "" LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/modules/vl80" RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/modules/vl80")
install(TARGETS club-u-display LIBRARY DESTINATION modules/vl80 RUNTIME DESTINATION modules/vl80)
