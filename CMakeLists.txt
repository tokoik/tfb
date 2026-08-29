cmake_minimum_required(VERSION 3.22)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5 CACHE STRING "Minimum policy version" FORCE)

project(tfb LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
  add_compile_options("/utf-8")
endif()

set(FETCHCONTENT_BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/libs")

# Target 1: tfb1 (Simple Transform Feedback)
set(TFB1_SOURCES
  main1.cpp
  Matrix.cpp
  Trackball.cpp
  shader.cpp
)
set(TFB1_HEADERS
  gg_compat.h
  Matrix.h
  Trackball.h
  shader.h
)
set(TFB1_SHADERS
  simple.vert
  simple.frag
)

# Target 2: tfb (Object-Oriented Transform Feedback / Drops)
set(TFB_SOURCES
  main2.cpp
  Gg.cpp
)
set(TFB_HEADERS
  Gg.h
)
set(TFB_SHADERS
  dropsShader.vert
  dropsShader.frag
)

if(APPLE)
  find_library(GLUT_LIBRARY GLUT)
  find_library(OPENGL_LIBRARY OpenGL)

  add_executable(tfb1 ${TFB1_SOURCES} ${TFB1_HEADERS} ${TFB1_SHADERS})
  target_link_libraries(tfb1 PRIVATE ${GLUT_LIBRARY} ${OPENGL_LIBRARY})

  add_executable(tfb ${TFB_SOURCES} ${TFB_HEADERS} ${TFB_SHADERS})
  target_link_libraries(tfb PRIVATE ${GLUT_LIBRARY} ${OPENGL_LIBRARY})

elseif(WIN32)
  include(FetchContent)
  FetchContent_Declare(
    glew
    GIT_REPOSITORY https://github.com/Perlmint/glew-cmake.git
    GIT_TAG glew-cmake-2.3.1
  )
  set(ONLY_LIBS ON CACHE BOOL "" FORCE)
  set(BUILD_UTILS OFF CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(glew)
  if(TARGET libglew_static)
    set_target_properties(libglew_static PROPERTIES INTERFACE_COMPILE_DEFINITIONS "GLEW_STATIC")
  endif()

  FetchContent_Declare(
    freeglut
    GIT_REPOSITORY https://github.com/FreeGLUTProject/freeglut.git
    GIT_TAG master
  )
  set(FREEGLUT_BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
  set(FREEGLUT_BUILD_DEMOS OFF CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(freeglut)

  find_package(OpenGL REQUIRED)

  # Target tfb1
  add_executable(tfb1 ${TFB1_SOURCES} ${TFB1_HEADERS} ${TFB1_SHADERS})
  target_include_directories(tfb1 PRIVATE
    "${freeglut_SOURCE_DIR}/include"
    "${glew_SOURCE_DIR}/include"
  )
  target_link_libraries(tfb1 PRIVATE libglew_static freeglut_static OpenGL::GL OpenGL::GLU)
  target_compile_definitions(tfb1 PRIVATE FREEGLUT_STATIC GLEW_STATIC)

  foreach(SHADER IN LISTS TFB1_SHADERS)
    add_custom_command(TARGET tfb1 POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:tfb1>"
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/${SHADER}"
        "$<TARGET_FILE_DIR:tfb1>"
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/${SHADER}"
        "${CMAKE_CURRENT_BINARY_DIR}"
    )
  endforeach()

  # Target tfb
  add_executable(tfb ${TFB_SOURCES} ${TFB_HEADERS} ${TFB_SHADERS})
  target_include_directories(tfb PRIVATE
    "${freeglut_SOURCE_DIR}/include"
    "${glew_SOURCE_DIR}/include"
  )
  target_link_libraries(tfb PRIVATE libglew_static freeglut_static OpenGL::GL OpenGL::GLU)
  target_compile_definitions(tfb PRIVATE FREEGLUT_STATIC GLEW_STATIC)

  foreach(SHADER IN LISTS TFB_SHADERS)
    add_custom_command(TARGET tfb POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:tfb>"
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/${SHADER}"
        "$<TARGET_FILE_DIR:tfb>"
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/${SHADER}"
        "${CMAKE_CURRENT_BINARY_DIR}"
    )
  endforeach()

  set_property(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" PROPERTY VS_STARTUP_PROJECT tfb1)

else()
  # Linux
  include(FetchContent)
  FetchContent_Declare(
    glew
    GIT_REPOSITORY https://github.com/Perlmint/glew-cmake.git
    GIT_TAG glew-cmake-2.3.1
  )
  set(ONLY_LIBS ON CACHE BOOL "" FORCE)
  set(BUILD_UTILS OFF CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(glew)
  if(TARGET libglew_static)
    set_target_properties(libglew_static PROPERTIES INTERFACE_COMPILE_DEFINITIONS "GLEW_STATIC")
  endif()

  set(OpenGL_GL_PREFERENCE "LEGACY")
  find_package(OpenGL REQUIRED)
  find_package(GLUT REQUIRED)

  # Target tfb1
  add_executable(tfb1 ${TFB1_SOURCES} ${TFB1_HEADERS} ${TFB1_SHADERS})
  target_include_directories(tfb1 PRIVATE ${glew_SOURCE_DIR}/include)
  target_compile_definitions(tfb1 PRIVATE GLEW_STATIC)
  target_link_libraries(tfb1 PRIVATE libglew_static ${OPENGL_LIBRARIES} GLUT::GLUT m)

  foreach(SHADER IN LISTS TFB1_SHADERS)
    add_custom_command(TARGET tfb1 POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:tfb1>"
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/${SHADER}"
        "$<TARGET_FILE_DIR:tfb1>"
    )
  endforeach()

  # Target tfb
  add_executable(tfb ${TFB_SOURCES} ${TFB_HEADERS} ${TFB_SHADERS})
  target_include_directories(tfb PRIVATE ${glew_SOURCE_DIR}/include)
  target_compile_definitions(tfb PRIVATE GLEW_STATIC)
  target_link_libraries(tfb PRIVATE libglew_static ${OPENGL_LIBRARIES} GLUT::GLUT m)

  foreach(SHADER IN LISTS TFB_SHADERS)
    add_custom_command(TARGET tfb POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:tfb>"
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/${SHADER}"
        "$<TARGET_FILE_DIR:tfb>"
    )
  endforeach()

endif()
