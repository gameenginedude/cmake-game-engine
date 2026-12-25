add_library(Core STATIC)

target_sources(
  Core
  PUBLIC FILE_SET
         HEADERS
         BASE_DIRS
         ${ENGINE_INCLUDE_DIR}
         #
         FILES
         ${ENGINE_INCLUDE_DIR}/Coffee/Core/Application.h
         ${ENGINE_INCLUDE_DIR}/Coffee/Core/Lifecycle.h
         ${ENGINE_INCLUDE_DIR}/Coffee/Core/CoreDefs.h
  PRIVATE FILE_SET
          myPrivateHeaders
          TYPE
          HEADERS
          BASE_DIRS
          ${ENGINE_INCLUDE_DIR}
          #
          FILES
          ${ENGINE_INCLUDE_DIR}/Coffee/Core/Window.h
          ${ENGINE_INCLUDE_DIR}/Coffee/Core/Time.h
  PRIVATE Application.cpp Window.cpp Time.cpp)

target_link_libraries(Core PRIVATE glfw)
