# PsyCross calls find_package(OPENAL) and links a target named "OpenAL" (works on Windows only,
# where names are case-insensitive). Map that onto the standard OpenAL package everywhere else.
find_package(OpenAL CONFIG QUIET)
if(TARGET OpenAL::OpenAL)
  if(NOT TARGET OpenAL)
    add_library(OpenAL INTERFACE IMPORTED)
    target_link_libraries(OpenAL INTERFACE OpenAL::OpenAL)
  endif()
  set(OPENAL_FOUND TRUE)
else()
  find_package(OpenAL MODULE REQUIRED)   # CMake's FindOpenAL: OPENAL_LIBRARY / OPENAL_INCLUDE_DIR
  if(NOT TARGET OpenAL)
    add_library(OpenAL INTERFACE IMPORTED)
    target_link_libraries(OpenAL INTERFACE ${OPENAL_LIBRARY})
    target_include_directories(OpenAL INTERFACE ${OPENAL_INCLUDE_DIR})
  endif()
  set(OPENAL_FOUND TRUE)
endif()
