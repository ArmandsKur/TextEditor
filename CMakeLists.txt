cmake_minimum_required(VERSION 4.0)
project(TextEditor)

set(CMAKE_CXX_STANDARD 20)

find_package(Boost REQUIRED COMPONENTS system)  # asio depends on system lib

if(Boost_FOUND)
    include_directories(${Boost_INCLUDE_DIRS})

    add_executable(TextEditor main.cpp
            server/server.cpp
            server/server.h
            server/session.cpp
            server/session.h
            server/document.h
            server/document.cpp)
    target_link_libraries(TextEditor ${Boost_LIBRARIES})

    add_executable(Client client/client.cpp)
    target_link_libraries(Client ${Boost_LIBRARIES})

    add_executable(Server server/server.cpp
            server/server.h
            server/session.h
            server/session.cpp)
    target_link_libraries(Server ${Boost_LIBRARIES})
else()
    message(FATAL_ERROR "Boost not found!")
endif()