cmake_minimum_required(VERSION 3.22.1)
project("mobilintplatformservice")

# 1. 경로 설정 (.aidl 파일 위치 및 C++ 소스코드가 뿜어져 나올 출력 폴더)
set(AIDL_SRC "${CMAKE_CURRENT_SOURCE_DIR}/../aidl/com/platform/npu/IPlatformNpu.aidl")
set(AIDL_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../aidl")
set(GEN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/generated")

# ====================================================================
# 🔥 구글 SDK 내부의 aidl 실행파일 경로 자동 탐색 및 추적
# ====================================================================
get_filename_component(NDK_DIR_PATH "${ANDROID_NDK}" DIRECTORY)
get_filename_component(SDK_DIR_PATH "${NDK_DIR_PATH}" DIRECTORY)

file(GLOB BUILD_TOOLS_DIRS "${SDK_DIR_PATH}/build-tools/*")
list(SORT BUILD_TOOLS_DIRS COMPARE NATURAL ORDER DESCENDING)
list(GET BUILD_TOOLS_DIRS 0 LATEST_BUILD_TOOLS_DIR)

set(AIDL_COMPILER "${LATEST_BUILD_TOOLS_DIR}/aidl")
message(STATUS "찾아낸 구글 AIDL 컴파일러 경로: ${AIDL_COMPILER}")

set(BINDER_NDK_CPP_INCLUDE_DIR "${CMAKE_SYSROOT}/usr/include")
if (NOT EXISTS "${BINDER_NDK_CPP_INCLUDE_DIR}/android/binder_interface_utils.h")
    file(GLOB BINDER_NDK_CPP_INCLUDE_DIRS "${SDK_DIR_PATH}/platforms/android-*/optional/libbinder_ndk_cpp")
    list(SORT BINDER_NDK_CPP_INCLUDE_DIRS COMPARE NATURAL ORDER DESCENDING)
    list(GET BINDER_NDK_CPP_INCLUDE_DIRS 0 BINDER_NDK_CPP_INCLUDE_DIR)
endif()

# 3. 빌드 시 배후에서 'aidl --lang=ndk' 명령을 날려 C++ 뼈대 강제 생성
make_directory(${GEN_DIR})
execute_process(
        COMMAND ${AIDL_COMPILER} --lang=ndk -I ${AIDL_INCLUDE_DIR} -o ${GEN_DIR} -h ${GEN_DIR} ${AIDL_SRC}
        RESULT_VARIABLE AIDL_GENERATE_RESULT
)
if (NOT AIDL_GENERATE_RESULT EQUAL 0)
    message(FATAL_ERROR "AIDL C++ code generation failed: ${AIDL_SRC}")
endif()
# ====================================================================

# 4. 방금 구글 비서가 생성해낸 따끈따끈한 C++ 뼈대 파일들(.cpp) 싹 긁어모으기
file(GLOB_RECURSE GENERATED_AIDL_SRCS "${GEN_DIR}/*.cpp")

# 5. 하나의 강력한 'platformservice' 라이브러리로 모든 파일 통합!
# 🎯 태우님 말씀대로 main.cpp는 과감히 제외합니다!
add_library(platformservice SHARED
        native-lib.cpp
        PlatformNpuService.cpp
        ${GENERATED_AIDL_SRCS}
)

# 6. 헤더 파일 경로들을 컴파일러에게 인지시키기 (순정 상태로 복구)
target_include_directories(platformservice PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${GEN_DIR}
        ${BINDER_NDK_CPP_INCLUDE_DIR}
)

# 7. 구글 순정 로그(log)와 바인더 엔진(binder_ndk)을 완벽하게 링크!
target_link_libraries(platformservice
        log
        binder_ndk
)
