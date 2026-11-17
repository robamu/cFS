project(MINIMAL_APP C CXX)

add_cfe_app(minimal_app fsw/src/minimal_app.cpp)

set_target_properties(minimal_app PROPERTIES
  CXX_STANDARD 17
  CXX_STANDARD_REQUIRED ON
)

# ETL is header-only, so no library needs to be built or loaded.
target_include_directories(minimal_app SYSTEM PRIVATE ${MISSION_SOURCE_DIR}/libs/etl/include)
