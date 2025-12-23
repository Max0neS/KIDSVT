# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\MemoryTest_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\MemoryTest_autogen.dir\\ParseCache.txt"
  "MemoryTest_autogen"
  )
endif()
