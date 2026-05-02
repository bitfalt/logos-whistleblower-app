cmake_minimum_required(VERSION 3.14)
project(WhistleblowerModule LANGUAGES CXX)
if(DEFINED ENV{LOGOS_MODULE_BUILDER_ROOT})
  include($ENV{LOGOS_MODULE_BUILDER_ROOT}/cmake/LogosModule.cmake)
elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cmake/LogosModule.cmake")
  include(cmake/LogosModule.cmake)
else()
  message(FATAL_ERROR "LogosModule.cmake not found — set LOGOS_MODULE_BUILDER_ROOT")
endif()
logos_module(NAME whistleblower SOURCES
  src/core/WhistleblowerBackend.h src/core/WhistleblowerBackend.cpp
  src/plugin/WhistleblowerPlugin.h src/plugin/WhistleblowerPlugin.cpp
  src/generated/storage_module_api.cpp src/generated/delivery_module_api.cpp
  INCLUDE_DIRS src src/core src/generated)

if(BUILD_TESTING)
  enable_testing()
  find_package(Qt6 REQUIRED COMPONENTS Core Test)
  add_executable(test_whistleblower_plugin
    tests/test_whistleblower_plugin.cpp
    src/core/WhistleblowerBackend.cpp
    src/plugin/WhistleblowerPlugin.cpp
    src/generated/storage_module_api.cpp
    src/generated/delivery_module_api.cpp)
  target_include_directories(test_whistleblower_plugin PRIVATE src src/core src/generated tests)
  target_link_libraries(test_whistleblower_plugin PRIVATE Qt6::Core Qt6::Test)
  add_test(NAME test_whistleblower_plugin COMMAND test_whistleblower_plugin)
endif()
