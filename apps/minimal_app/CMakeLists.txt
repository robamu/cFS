project(MINIMAL_APP C CXX)

add_cfe_app(minimal_app fsw/src/minimal_app.cpp)

set_target_properties(minimal_app PROPERTIES
  CXX_STANDARD 17
  CXX_STANDARD_REQUIRED ON
)
