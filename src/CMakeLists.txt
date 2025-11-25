# This file recursively finds all .cpp source files in the 'src' directory
# and adds them to the PROJECT_SOURCES variable in the parent scope.
file(GLOB_RECURSE UDS_SIMU_SOURCES CONFIGURE_DEPENDS *.cpp)
set(PROJECT_SOURCES ${PROJECT_SOURCES} ${UDS_SIMU_SOURCES} PARENT_SCOPE)
