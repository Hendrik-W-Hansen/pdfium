# Builds the Tc/Tw check against a staging folder of openpdfstudio/build
# (environment variable PDFium_DIR), as openpdfstudio/build/example does.
cmake_minimum_required(VERSION 3.16)
project(check_tc_tw C)

find_package(PDFium REQUIRED)

add_executable(check_tc_tw check_tc_tw.c)
target_link_libraries(check_tc_tw pdfium)

# Copy the library next to the program, so that it loads the library it was
# built against.
add_custom_command(
  TARGET check_tc_tw
  POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:pdfium>
          $<TARGET_FILE_DIR:check_tc_tw>)
if(APPLE)
  set_target_properties(check_tc_tw PROPERTIES BUILD_RPATH "@executable_path")
elseif(UNIX)
  set_target_properties(check_tc_tw PROPERTIES BUILD_RPATH "$ORIGIN")
endif()
