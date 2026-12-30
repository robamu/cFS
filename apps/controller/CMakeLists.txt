project(CONTROLLER C CXX)

add_cfe_app(controller fsw/src/controller.cpp)

set_target_properties(controller PROPERTIES
  CXX_STANDARD 17
  CXX_STANDARD_REQUIRED ON
)
