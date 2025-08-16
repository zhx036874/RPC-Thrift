cmake_minimum_required(VERSION 3.10)
project(ThriftCalculator)

set(CMAKE_CXX_STANDARD 11)

# 使用与thrift主项目相同的MT配置
set(CMAKE_CXX_FLAGS_DEBUG "/MTd /Zi /Ob0 /Od /RTC1")
set(CMAKE_CXX_FLAGS_RELEASE "/MT /O2 /Ob2 /DNDEBUG")

# 设置Thrift路径
set(THRIFT_ROOT "D:/Program Files/thrift-0.12.0/build")
set(THRIFT_INCLUDE_DIR "D:/Program Files/thrift-0.12.0/lib/cpp/src")

# 设置Boost路径 - Thrift需要Boost头文件
set(BOOST_ROOT "C:/local/boost_1_72_0")
set(BOOST_INCLUDE_DIR "${BOOST_ROOT}")

# 包含目录
include_directories(${THRIFT_INCLUDE_DIR})
include_directories(${BOOST_INCLUDE_DIR})
include_directories(include)

# 生成的Thrift文件
set(THRIFT_SOURCES
    include/Calculator.cpp
    include/calculator_types.cpp
    include/calculator_constants.cpp
)

# 服务端
add_executable(calculator_server 
    src/server.cpp 
    ${THRIFT_SOURCES}
)

# 客户端
add_executable(calculator_client 
    src/client.cpp 
    ${THRIFT_SOURCES}
)

# 新增：高级客户端（专门测试自定义结构体）
add_executable(advanced_client 
    src/advanced_client.cpp 
    ${THRIFT_SOURCES}
)

# 设置编译器定义
if(MSVC)
    target_compile_definitions(calculator_server PRIVATE 
        _CRT_SECURE_NO_WARNINGS
        _WINSOCK_DEPRECATED_NO_WARNINGS
        NOMINMAX
        _WIN32_WINNT=0x0601
    )
    target_compile_definitions(calculator_client PRIVATE 
        _CRT_SECURE_NO_WARNINGS
        _WINSOCK_DEPRECATED_NO_WARNINGS
        NOMINMAX
        _WIN32_WINNT=0x0601
    )
    target_compile_definitions(advanced_client PRIVATE 
        _CRT_SECURE_NO_WARNINGS
        _WINSOCK_DEPRECATED_NO_WARNINGS
        NOMINMAX
        _WIN32_WINNT=0x0601
    )
    
    # 设置编码为UTF-8以解决中文注释问题
    target_compile_options(calculator_server PRIVATE /utf-8)
    target_compile_options(calculator_client PRIVATE /utf-8)
    target_compile_options(advanced_client PRIVATE /utf-8)
endif()

# 链接库 - 根据构建类型选择合适的库
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_link_libraries(calculator_server ${THRIFT_ROOT}/lib/Debug/thrift_staticd.lib)
    target_link_libraries(calculator_client ${THRIFT_ROOT}/lib/Debug/thrift_staticd.lib)
    target_link_libraries(advanced_client ${THRIFT_ROOT}/lib/Debug/thrift_staticd.lib)
else()
    # Release或者其他情况使用Release库
    target_link_libraries(calculator_server ${THRIFT_ROOT}/lib/Release/thriftmt.lib)
    target_link_libraries(calculator_client ${THRIFT_ROOT}/lib/Release/thriftmt.lib)
    target_link_libraries(advanced_client ${THRIFT_ROOT}/lib/Release/thriftmt.lib)
endif()

# Windows socket库
if(WIN32)
    target_link_libraries(calculator_server ws2_32)
    target_link_libraries(calculator_client ws2_32)
    target_link_libraries(advanced_client ws2_32)
endif()

# 输出配置信息
message(STATUS "=== 配置摘要 ===")
message(STATUS "Thrift Root: ${THRIFT_ROOT}")
message(STATUS "Thrift Include: ${THRIFT_INCLUDE_DIR}")
message(STATUS "Boost Include: ${BOOST_INCLUDE_DIR}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "==================")