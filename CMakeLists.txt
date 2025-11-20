cmake_minimum_required(VERSION 3.10)
project(chat_project)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include header directory
include_directories(include)

# Add executables
add_executable(client 
    src/clientChat.cpp
    src/client.cpp
)

add_executable(server 
    src/serverChat.cpp
    src/server.cpp
)

# Optionally, link libraries here if needed later (e.g., pthread)
# target_link_libraries(client PRIVATE pthread)
# target_link_libraries(server PRIVATE pthread)

