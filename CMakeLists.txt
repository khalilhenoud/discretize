cmake_minimum_required(VERSION 3.22)

# set the project name
project(discretize VERSION 1.0)

# add the executable
add_executable(${PROJECT_NAME}
      ./source/main.c)

target_include_directories(${PROJECT_NAME} PUBLIC 
							"${PROJECT_BINARY_DIR}"
							"${PROJECT_SOURCE_DIR}/include"
							)