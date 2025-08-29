cmake_minimum_required(VERSION 3.15)
include(GNUInstallDirs)
project(t113-skaa-uart-driver)

# Var
# NOTE: Consider splitting into kProjLibSrc, kProjBinSrc?
set(kProjSrc ${CMAKE_CURRENT_LIST_DIR}/src/SkaaUARTDaemon.cpp)
set(kProjInc ${CMAKE_CURRENT_SOURCE_DIR}/inc/ ${malc-common_INCLUDE_DIR})
set(kDaemonName "skaa-uartd")
set(kLibName "skaa-uart")

set(kBinLocation ${CMAKE_INSTALL_BINDIR})
set(kLibLocation ${CMAKE_INSTALL_LIBDIR}/malc)
set(kIncludeLocation ${CMAKE_INSTALL_INCLUDEDIR}/malc)

file(GLOB kHeaderFiles "${CMAKE_CURRENT_LIST_DIR}/inc/*.h")

set(kbVTRTest "skaa-uart-test-bvtr" "bVTRTest.cpp")
set(kMalcTest "skaa-uart-test-malc" "MalcCommandTest.cpp")
set(kReadTest "skaa-uart-test-read" "PollingReadTest.cpp")

set(kTestNameList
  "kbVTRTest"
  "kMalcTest"
  "kReadTest"
)

# Dependencies
find_package(PkgConfig REQUIRED)
find_package(sdbus-c++ REQUIRED)
find_package(cppzmq REQUIRED)
find_package(malc-common REQUIRED)

# Build library
add_library(${kLibName} SHARED ${CMAKE_CURRENT_LIST_DIR}/src/placeholder.cpp)
target_link_libraries(${kLibName} PUBLIC malc-common::malc-common cppzmq)

set_target_properties(${kLibName} PROPERTIES PUBLIC_HEADER "${kHeaderFiles}")
set_target_properties(${kLibName} PROPERTIES DEBUG_POSTFIX "d")
target_compile_definitions(${kLibName} PRIVATE -D_EXPORT)
target_include_directories(
    ${kLibName}
    PUBLIC $<BUILD_INTERFACE:${kProjInc}>
           $<INSTALL_INTERFACE:${kIncludeLocation}>)

# Build daemon
add_executable(${kDaemonName} ${kProjSrc})
target_link_libraries(${kDaemonName} PRIVATE SDBusCpp::sdbus-c++ cppzmq ${kLibName})

target_include_directories(${kDaemonName} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/inc/ ${CMAKE_CURRENT_LIST_DIR}/interface/)
target_compile_features(${kDaemonName} PRIVATE cxx_std_17)

# Install
install(TARGETS ${kDaemonName} DESTINATION ${kBinLocation})

install(
    TARGETS ${kLibName}
    EXPORT ${kLibName}Config
    LIBRARY DESTINATION ${kLibLocation}
    ARCHIVE DESTINATION ${kLibLocation}
    PUBLIC_HEADER DESTINATION ${kIncludeLocation} # Not sure if necessary, leaving in for safety
)

install(
    EXPORT ${kLibName}Config
    NAMESPACE ${kLibName}::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${kLibName}
)

# Build and install tests
foreach (test_var_name ${kTestNameList})
    list(GET ${test_var_name} 0 test_name)
    list(GET ${test_var_name} 1 test_src)

    add_executable(${test_name} ${CMAKE_CURRENT_LIST_DIR}/test/${test_src})
    target_include_directories(${test_name} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/inc/)
    target_link_libraries(${test_name} PRIVATE cppzmq ${kLibName})
    install(TARGETS ${test_name} DESTINATION ${kBinLocation})
endforeach()

