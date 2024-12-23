cmake_minimum_required(VERSION 3.25)
project(t113-skaa-uart-driver)

FetchContent_Declare(
    libspine
    GIT_REPOSITORY https://bitbucket.org/elevenengineering/libspine
    GIT_TAG f3a802f
)

FetchContent_MakeAvailable(libspine)

set(kProjSrc ${CMAKE_CURRENT_LIST_DIR}/src/SkaaUARTDaemon.cpp)
set(kDaemonName "skaa-uartd")
set(kTestName "skaa-uart-test")

add_executable(${kDaemonName} ${kProjSrc})
target_include_directories(${kDaemonName} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/inc/)

add_executable(${kTestName} ${CMAKE_CURRENT_LIST_DIR}/test/bVTRTest.cpp)
target_include_directories(${kTestName} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/inc/)

install(TARGETS ${kDaemonName}
    DESTINATION /usr/bin)

install(TARGETS ${kTestName}
    DESTINATION /usr/bin)
