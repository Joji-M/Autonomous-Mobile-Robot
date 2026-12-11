# generated from rosidl_cmake/cmake/rosidl_cmake_aggregate_target-extras.cmake.in

# Create a convenience aggregate target rover_interfaces::rover_interfaces
# that links all generated interface targets, so downstream packages can use
# a single modern CMake target name instead of ${rover_interfaces_TARGETS}.
if(rover_interfaces_TARGETS AND NOT TARGET rover_interfaces::rover_interfaces)
  add_library(rover_interfaces::rover_interfaces INTERFACE IMPORTED)
  set_target_properties(rover_interfaces::rover_interfaces PROPERTIES
    INTERFACE_LINK_LIBRARIES "${rover_interfaces_TARGETS}")
endif()
