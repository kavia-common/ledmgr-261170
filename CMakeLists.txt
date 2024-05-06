cmake_minimum_required(VERSION 1.6.3)

PROJECT(ledmgr)

set(LIB_NAME "ledmgr")
set(LEDTEST_BIN "ledtest")
set(LEDMGRMAIN_BIN "ledmgrmain")

GET_FILENAME_COMPONENT(PROJECT_ROOT "." ABSOLUTE)

IF("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3")
  set(SHADOW_ROOT_LIB_PATH "${STAGING_DIR_TARGET}/sdk/fsroot/src/vendor/img/fs/shadow_root/usr/lib")
ELSE()
  set(SHADOW_ROOT_LIB_PATH "${RDK_PROJECT_ROOT_PATH}/sdk/fsroot/src/vendor/img/fs/shadow_root/usr/lib")
ENDIF()

# ---------- Adding required definition flags ---------------------------------

ADD_DEFINITIONS(-DENABLE_RTMESSAGE)
ADD_DEFINITIONS(-DBREAKPAD)

IF("$ENV{XCAM_MODEL}" STREQUAL "XHB1")
  ADD_DEFINITIONS(-DS5L)
  ADD_DEFINITIONS(-DXHB1)
ENDIF()

IF("$ENV{XCAM_MODEL}" STREQUAL "XHC3")
  ADD_DEFINITIONS(-DS2L35M)
  ADD_DEFINITIONS(-DXHC3)
ENDIF()

# ---------- Setting CXX compiler standard -------------------------------------

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))
  set(CMAKE_CXX_STANDARD 11)
  set(CMAKE_CXX_STANDARD_REQUIRED True)
ENDIF()

# ---------- Adding source files for targets ------------------------------

IF("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3")
  FILE(GLOB SOURCES
        "${PROJECT_ROOT}/ledmgr.c"
        "${PROJECT_ROOT}/ledmgrlogger.c"
      )
ELSE()
  FILE(GLOB SOURCES
        "${PROJECT_ROOT}/ledmgr.c"
        "${PROJECT_ROOT}/ledmgrlogger.c"
        "${PROJECT_ROOT}/ledhal.c"
        "${PROJECT_ROOT}/ledmgr_rtmsg.c"
      )
  set_source_files_properties(ledhal.c PROPERTIES LANGUAGE CXX )
  set_source_files_properties(ledmgr_rtmsg.c PROPERTIES LANGUAGE CXX )
ENDIF()

FILE(GLOB LEDTEST_SRC
        "${PROJECT_ROOT}/ledtest.c"
    )

FILE(GLOB LEDMGRMAIN_SRC
        "${PROJECT_ROOT}/ledmgrmain.c"
    )

set_source_files_properties(ledmgrlogger.c PROPERTIES LANGUAGE CXX )
set_source_files_properties(ledmgr.c PROPERTIES LANGUAGE CXX )
set_source_files_properties(ledtest.c PROPERTIES LANGUAGE CXX )
set_source_files_properties(ledmgrmain.c PROPERTIES LANGUAGE CXX )

# ---------- Adding library & executables to be built ----------------------------------------

ADD_LIBRARY(${LIB_NAME} SHARED ${SOURCES})
ADD_EXECUTABLE(${LEDTEST_BIN} ${LEDTEST_SRC})
ADD_EXECUTABLE(${LEDMGRMAIN_BIN} ${LEDMGRMAIN_SRC})

# ---------- Adding compiler flags -----------------------------------------------

INCLUDE_DIRECTORIES( "."
                    ${INCLUDE_DIR_PEHAL}
                    ${INCLUDE_DIR_PATH}
                    ${INCLUDE_DIR_PATH}/streamer/
                    ${INCLUDE_DIR_PATH}/rtmessage/
                    ${INCLUDE_DIR_PATH}/../../../src/share/libsccomm/inc/
                    ${INCLUDE_DIR_PATH}/../../../src/share/sc_config/
                   )

target_compile_options(${LIB_NAME} PRIVATE -g)
target_compile_options(${LEDTEST_BIN} PRIVATE -g)
target_compile_options(${LEDMGRMAIN_BIN} PRIVATE -g)

# ---------- Adding linker flags ---------------------------------------------------------

set(LD1 "-L${LIB_PATH}")
set(LD2 "-Wl,-rpath-link=${LIB_PATH}")
set(LD3 "-L${SHADOW_ROOT_LIB_PATH}")
set(LD4 "-Wl,-rpath-link=${SHADOW_ROOT_LIB_PATH}")

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${LD1} ${LD2} ${LD3} ${LD4}")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} ${LD1} ${LD2} ${LD3} ${LD4}")

# ---------- Linking libraries for the targets --------------------------------------------

TARGET_LINK_LIBRARIES(${LIB_NAME}
                      rdkloggers
                      breakpad_client
                      breakpadwrap
                      telemetry_msgsender
                      t2utils
                     )

TARGET_LINK_LIBRARIES(${LEDTEST_BIN}
                      ledmgr
                      rdkloggers
                     )

TARGET_LINK_LIBRARIES(${LEDMGRMAIN_BIN}
                      rdkloggers
                      ledmgr
                      sysutils
                      pthread
                      rtMessage
                      miscutils
                      cgicomm
                      sccomm
                      mxml
                      asound
                      breakpad_client
                      breakpadwrap
                      secure_wrapper
                      telemetry_msgsender
                      t2utils
                     )

IF("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3")
  TARGET_LINK_LIBRARIES(${LEDTEST_BIN}
                        ledhal
                       )

  TARGET_LINK_LIBRARIES(${LEDMGRMAIN_BIN}
                        ledhal
                        pehal
                       )
ELSE()
  TARGET_LINK_LIBRARIES(${LIB_NAME}
                        rtMessage
                       )

  TARGET_LINK_LIBRARIES(${LEDTEST_BIN}
                        sysutils
                        rtMessage
                       )
ENDIF()

IF("$ENV{XCAM_MODEL}" STREQUAL "XHB1")
  TARGET_LINK_LIBRARIES( ${LEDMGRMAIN_BIN} batteryhal )
ENDIF()

# ---------- Installing the targets & header files --------------------------------------------------

INSTALL(TARGETS ${LIB_NAME} LIBRARY DESTINATION lib)
INSTALL(TARGETS ${LEDTEST_BIN} RUNTIME DESTINATION bin)
INSTALL(TARGETS ${LEDMGRMAIN_BIN} RUNTIME DESTINATION bin)

IF("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3")
  INSTALL(FILES "${PROJECT_ROOT}/ledmgr.h" DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")
  INSTALL(FILES "${PROJECT_ROOT}/ledmgrlogger.h" DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")
ENDIF()

