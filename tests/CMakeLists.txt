cmake_minimum_required(VERSION 3.23)

# Можно подключать из основного проекта либо проверять только tests/ без SDK RRS.
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  project(VL80RegressionTests LANGUAGES CXX)
  include(CTest)
endif()
if(NOT BUILD_TESTING)
  return()
endif()

get_filename_component(_project_root "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
set(_generated_dir "${CMAKE_CURRENT_BINARY_DIR}/generated")

# Изолированный тест производственного транспорта СМЕ (без SDK RRS).
add_executable(vl80_sme_transport_behavior sme_transport_behavior.cpp)
target_include_directories(vl80_sme_transport_behavior PRIVATE "${_project_root}/vl80-equipment/include")
target_compile_features(vl80_sme_transport_behavior PRIVATE cxx_std_17)
set_target_properties(vl80_sme_transport_behavior PROPERTIES AUTOMOC OFF)
if(MSVC)
  target_compile_options(vl80_sme_transport_behavior PRIVATE /utf-8)
endif()
add_test(NAME vl80_sme_transport_behavior COMMAND vl80_sme_transport_behavior)
set_tests_properties(vl80_sme_transport_behavior PROPERTIES TIMEOUT 15)


# Отсутствующая зависимость не превращает проверку в фиктивный PASS:
# CTest показывает такую запись как Disabled / Not Run.
function(vl80_unavailable name reason)
  message(WARNING "${name}: NOT RUN — ${reason}")
  add_test(NAME ${name} COMMAND "${CMAKE_COMMAND}" -E echo "NOT RUN: ${reason}")
  set_tests_properties(${name} PROPERTIES DISABLED TRUE)
endfunction()

find_package(Python3 3.9 QUIET COMPONENTS Interpreter)
if(Python3_Interpreter_FOUND)
  add_test(NAME vl80_project_contracts
    COMMAND "${Python3_EXECUTABLE}" -m unittest discover
            -s "${CMAKE_CURRENT_SOURCE_DIR}" -p "test_project_contracts.py" -v)
  add_test(NAME vl80_python_wire_codec
    COMMAND "${Python3_EXECUTABLE}" -m unittest discover
            -s "${_project_root}/tools/rrs-wire-reference/tests" -v)
  set_tests_properties(vl80_project_contracts vl80_python_wire_codec PROPERTIES
    ENVIRONMENT "PYTHONDONTWRITEBYTECODE=1" TIMEOUT 30)

  # Все три результата принадлежат одной команде генерации. Указание их в
  # add_executable создаёт зависимость до компиляции native_behavior.cpp.
  add_custom_command(
    OUTPUT "${_generated_dir}/native_guard.inc"
           "${_generated_dir}/td_lamp.inc"
           "${_generated_dir}/profile_inputs.inc"
    COMMAND "${CMAKE_COMMAND}" -E env "PYTHONDONTWRITEBYTECODE=1"
            "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/prepare_native_fragments.py"
            --project "${_project_root}" --output "${_generated_dir}"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/prepare_native_fragments.py"
            "${CMAKE_CURRENT_SOURCE_DIR}/source_contract.py"
            "${_project_root}/vl80s/src/vl80s-step-controls.cpp"
            "${_project_root}/vl80s/src/vl80s-signals.cpp"
            "${_project_root}/vl80s/include/vl80s.h"
            "${_project_root}/vl80-equipment/include/vl80-controls.h"
            "${_project_root}/cfg/vehicles/vl80s/vl80s.xml"
            "${_project_root}/cfg/vehicles/vl80s/vl80s-inactive.xml"
            "${_project_root}/cfg/vehicles/vl80s/vl80s-iocontroller.xml"
            "${_project_root}/cfg/vehicles/vl80s/vl80s-inactive-iocontroller.xml"
    COMMENT "Extracting current VL80 native preflight and TD logic for regression tests"
    VERBATIM)
  add_executable(vl80_native_behavior
    "${CMAKE_CURRENT_SOURCE_DIR}/native_behavior.cpp"
    "${_generated_dir}/native_guard.inc"
    "${_generated_dir}/td_lamp.inc"
    "${_generated_dir}/profile_inputs.inc")
  target_include_directories(vl80_native_behavior PRIVATE
    "${_generated_dir}" "${_project_root}/vl80-equipment/include")
  target_compile_features(vl80_native_behavior PRIVATE cxx_std_17)
  set_target_properties(vl80_native_behavior PROPERTIES AUTOMOC OFF)
  if(MSVC)
    target_compile_options(vl80_native_behavior PRIVATE /utf-8)
  endif()
  add_test(NAME vl80_native_behavior COMMAND vl80_native_behavior)
  set_tests_properties(vl80_native_behavior PROPERTIES TIMEOUT 15)
else()
  vl80_unavailable(vl80_project_contracts "Python >= 3.9 is unavailable")
  vl80_unavailable(vl80_python_wire_codec "Python >= 3.9 is unavailable")
  vl80_unavailable(vl80_native_behavior "Python >= 3.9 is required to extract current source fragments")
endif()

if(NOT TARGET Qt6::Core)
  find_package(Qt6 QUIET COMPONENTS Core)
endif()
if(TARGET Qt6::Core)
  add_executable(vl80_qt_wire_behavior "${CMAKE_CURRENT_SOURCE_DIR}/qt_wire_behavior.cpp")
  target_include_directories(vl80_qt_wire_behavior PRIVATE
    "${_project_root}/tools/rrs-vl80-tcp-probe")
  target_link_libraries(vl80_qt_wire_behavior PRIVATE Qt6::Core)
  target_compile_features(vl80_qt_wire_behavior PRIVATE cxx_std_17)
  set_target_properties(vl80_qt_wire_behavior PROPERTIES AUTOMOC OFF)
  if(MSVC)
    target_compile_options(vl80_qt_wire_behavior PRIVATE /utf-8)
  endif()
  add_test(NAME vl80_qt_wire_behavior COMMAND vl80_qt_wire_behavior
    "${_project_root}/tools/rrs-wire-reference/golden_vectors.json")
  set_tests_properties(vl80_qt_wire_behavior PROPERTIES TIMEOUT 15)
else()
  vl80_unavailable(vl80_qt_wire_behavior "Qt6::Core is unavailable; no real Qt comparison performed")
endif()

# Actual shield source, isolated SDK dependency doubles.
add_executable(vl80_shield228_behavior shield228_behavior.cpp "${_project_root}/vl80-equipment/src/shield-228.cpp")
target_include_directories(vl80_shield228_behavior PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/shield228_stubs" "${_project_root}/vl80-equipment/include")
target_compile_features(vl80_shield228_behavior PRIVATE cxx_std_17)
set_target_properties(vl80_shield228_behavior PROPERTIES AUTOMOC OFF)
add_test(NAME vl80_shield228_behavior COMMAND vl80_shield228_behavior)
