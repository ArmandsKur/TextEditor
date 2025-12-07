#include "server/server.h"
#include <iostream>
#include <boost/asio.hpp>


int main() {
    //Create asio io_context to manage network related tasks
    boost::asio::io_context io_context;

    Server server(io_context, 8080);
    server.start();

    io_context.run();
    return 0;
}