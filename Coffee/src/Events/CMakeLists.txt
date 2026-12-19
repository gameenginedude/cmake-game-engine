add_library(Events INTERFACE)

target_sources(
  Events
  PUBLIC FILE_SET
         HEADERS
         BASE_DIRS
         ${ENGINE_INCLUDE_DIR}
         ${ENGINE_ASSETS_DIR}
         #
         FILES
         ${ENGINE_INCLUDE_DIR}/Coffee/Events/Event.h
         ${ENGINE_INCLUDE_DIR}/Coffee/Events/MouseEvents.h
         ${ENGINE_INCLUDE_DIR}/Coffee/Events/WindowEvents.h
         ${ENGINE_INCLUDE_DIR}/Coffee/Events/Observer.h)
