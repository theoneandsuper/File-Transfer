# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Release")
  file(REMOVE_RECURSE
  "CMakeFiles\\FileTransfer_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\FileTransfer_autogen.dir\\ParseCache.txt"
  "FileTransfer_autogen"
  )
endif()
