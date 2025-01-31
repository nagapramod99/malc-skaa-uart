cmake_minimum_required(VERSION 3.15)
project(t113-skaa-uart-driver)

set(kProjSrc ${CMAKE_CURRENT_LIST_DIR}/src/SkaaUARTDaemon.cpp)
set(kDaemonName "skaa-uartd")
set(kLibName "skaa-uart")

set(kBinLocation /usr/bin)
set(kLibInstallLocation /usr/lib/malc)
set(kIncludeInstallLocation /usr/include/malc)

set(kbVTRTest "skaa-uart-test-bvtr" "bVTRTest.cpp")
set(kMalcTest "skaa-uart-test-malc" "MalcCommandTest.cpp")
set(kReadTest "skaa-uart-test-read" "PollingReadTest.cpp")

set(kTestNameList
  "kbVTRTest"
  "kMalcTest"
  "kReadTest"
)

find_package(PkgConfig REQUIRED)
find_package(sdbus-c++ REQUIRED)
find_package(malc-common REQUIRED)

add_library(${kLibName} SHARED ${CMAKE_CURRENT_LIST_DIR}/src/placeholder.cpp)
target_include_directories(${kLibName} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/inc/)
file(GLOB kHeaderFiles "${CMAKE_CURRENT_LIST_DIR}/inc/*.h")
set_target_properties(${kLibName} PROPERTIES PUBLIC_HEADER "${kHeaderFiles}")
target_link_libraries(${kLibName} PUBLIC malc-common)


#build the deamon
add_executable(${kDaemonName} ${kProjSrc})
target_include_directories(${kDaemonName} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/inc/ ${CMAKE_CURRENT_LIST_DIR}/interface/)
target_link_libraries(${kDaemonName} PRIVATE SDBusCpp::sdbus-c++ ${kLibName})
target_compile_features(${kDaemonName} PRIVATE cxx_std_17)
install(TARGETS ${kDaemonName} DESTINATION ${kBinLocation})


install(TARGETS ${kLibName} 
	LIBRARY DESTINATION ${kLibInstallLocation}
	PUBLIC_HEADER DESTINATION ${kIncludeInstallLocation}
)


#build the tests
foreach (test_var_name ${kTestNameList})
    list(GET ${test_var_name} 0 test_name)
    list(GET ${test_var_name} 1 test_src)

    add_executable(${test_name} ${CMAKE_CURRENT_LIST_DIR}/test/${test_src})
    target_include_directories(${test_name} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/inc/)
    install(TARGETS ${test_name} DESTINATION ${kBinLocation})
endforeach()

