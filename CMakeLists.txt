cmake_minimum_required(VERSION 3.21)

set(CMAKE_DEBUG_POSTFIX _debug)

include(compiler_flags.cmake)

project(projectTemplate VERSION 0.1)

#options
#option(USE_MYMATH "use custom math library" ON)

set(
    TARGET_NAME
    projectTemplate
)
configure_file(include/configure_template.h configure.h)
set(
    HEADERS
)
set(
    SOURCES
    src/main.cpp
)

add_executable(${TARGET_NAME} ${SOURCES})
set_target_properties(
    ${TARGET_NAME}
    PROPERTIES
        DEBUG_POSTFIX ${CMAKE_DEBUG_POSTFIX}
)

#list(APPEND EXTRA_LIBS some_lib)

target_link_libraries(${TARGET_NAME} PUBLIC ${EXTRA_LIBS} PRIVATE compiler_flags)

target_include_directories(${TARGET_NAME} PRIVATE
                                          include
                                          ${CMAKE_CURRENT_BINARY_DIR}
)

set(
  TARGET_COPY_ALGS
  copyAlgorithms
)
set(
  COPY_ALGS_SOURCES
  src/copy_algorithms.cpp
)
add_executable(${TARGET_COPY_ALGS} ${COPY_ALGS_SOURCES})
target_link_libraries(${TARGET_COPY_ALGS} PRIVATE compiler_flags)

set(
  TARGET_VIRTUAL_EXP
  virtualTableExperiments
)
set(
  VIRTUAL_EXP_SOURCES
  src/virtualTableExperiments.cpp
)
add_executable(${TARGET_VIRTUAL_EXP} ${VIRTUAL_EXP_SOURCES})
target_link_libraries(${TARGET_VIRTUAL_EXP} compiler_flags)

set(
  TARGET_MULTITHREAD_EXP
  multithreadExp
)
add_executable(${TARGET_MULTITHREAD_EXP} src/multithreadExp.cpp)

set(
  TARGET_CAPACITY_CHECK
  capacityCheck
)
add_executable(${TARGET_CAPACITY_CHECK} src/CapacityCheck.cpp)

set(
  TARGET_MOVE_SEMANTIC
  moveSemantic
)
add_executable(${TARGET_MOVE_SEMANTIC} src/move_semantic.cpp)

add_executable(exceptions src/exceptions.cpp)
target_link_libraries(exceptions compiler_flags dl backtrace ${Boost_STACKTRACE_BACKTRACE_LIBRARY})
target_compile_options(exceptions PRIVATE "-Wno-deprecated;-g")

add_executable(exp_class_inheritanse src/exp_class_inheritanse.cpp)
target_link_libraries(exp_class_inheritanse compiler_flags)

add_executable(dependency_injection src/HierarchicalFunctionality.cpp src/RelativeFunctionality.cpp src/dependency_injection.cpp)
target_link_libraries(dependency_injection compiler_flags)
target_include_directories(dependency_injection PUBLIC include)

add_subdirectory(test)

#install
list(APPEND INSTALLABLE_TARGETS ${TARGET_NAME})
install(TARGETS ${INSTALLABLE_TARGETS} DESTINATION bin)
#if target is library
#install(TARGETS ${INSTALLABLE_TARGETS} EXPORT ${PROJECT_NAME}Targets DESTINATION lib)
install(FILES ${HEADERS} DESTINATION include)

#if target is library
##config for find_package
#include(CMakePackageConfigHelpers)
#configure_package_config_file(${CMAKE_CURRENT_SOURCE_DIR}/Config.cmake.in
#  "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
#  INSTALL_DESTINATION "lib/cmake/${PROJECT_NAME}"
#  NO_SET_AND_CHECK_MACRO
#  NO_CHECK_REQUIRED_COMPONENTS_MACRO
#)
#write_basic_package_version_file(
#  "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
#  VERSION "${${PROJECT_NAME}_VERSION_MAJOR}.${${PROJECT_NAME}_VERSION_MINOR}"
#  COMPATIBILITY AnyNewerVersion
#)
#install(FILES
#  ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
#  ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
#  DESTINATION lib/cmake/${PROJECT_NAME}
#)
#export(EXPORT ${PROJECT_NAME}Targets
#  FILE "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Targets.cmake"
#)

#package installer
include(InstallRequiredSystemLibraries)
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/License.txt")
set(CPACK_PACKAGE_VERSION_MAJOR "${${PROJECT_NAME}_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${${PROJECT_NAME}_VERSION_MINOR}")
set(CPACK_SOURCE_GENERATOR "TGZ")
set(CPACK_PACKAGE_DIRECTORY package)
include(CPack)
