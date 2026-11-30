# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Release")
  file(REMOVE_RECURSE
  "CMakeFiles/chrome-tools-qt_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/chrome-tools-qt_autogen.dir/ParseCache.txt"
  "chrome-tools-qt_autogen"
  )
endif()
