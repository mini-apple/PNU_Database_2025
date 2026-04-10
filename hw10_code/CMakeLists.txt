cmake_minimum_required(VERSION 3.10)
project(scm_app)

set(CMAKE_CXX_STANDARD 17)

# 필요한 라이브러리 찾기
find_package(PostgreSQL REQUIRED)
find_package(Threads REQUIRED)

# 헤더 파일 경로 포함
include_directories(${PostgreSQL_INCLUDE_DIRS} src include)

# 소스 파일 목록
set(SOURCES 
    src/main.cpp 
)

add_executable(scm_app ${SOURCES})

# 라이브러리 링크
target_link_libraries(scm_app PRIVATE ${PostgreSQL_LIBRARIES} Threads::Threads)