# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\ScreenSnapper_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\ScreenSnapper_autogen.dir\\ParseCache.txt"
  "ScreenSnapper_autogen"
  )
endif()
