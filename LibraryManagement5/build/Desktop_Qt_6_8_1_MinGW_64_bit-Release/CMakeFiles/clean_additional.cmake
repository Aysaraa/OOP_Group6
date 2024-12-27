# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Release")
  file(REMOVE_RECURSE
  "CMakeFiles\\LibraryManagement5_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\LibraryManagement5_autogen.dir\\ParseCache.txt"
  "LibraryManagement5_autogen"
  )
endif()
