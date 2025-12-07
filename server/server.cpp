#include "server.h"
#include "session.h"
#include <iostream>
#include <boost/asio.hpp>

/*  Server class function definitions*/

Server::Server(boost::asio::io_context& io_context, short port)
        : io_context_(io_context)
        , acceptor_(io_context, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port))
        , port_(port) {
}

void Server::start() {
    std::cout << "Server starting on port " << port_ << std::endl;
    accept_client();
}

void Server::accept_client() {
    acceptor_.async_accept([this](boost::system::error_code ec, boost::asio::ip::tcp::socket socket) {
        if (!ec) {
            std::cout << "Someone connected!" << std::endl;
            //Create a session for each connected client
            auto session = std::make_shared<Session>(std::move(socket),*this);
            sessions_.push_back(session); //Add the session to the sessions vector
            session->start(); //Start handling the session

            accept_client(); //Look for next client to accept
        }
    });
}

void Server::remove_session(std::shared_ptr<Session> session) {
    sessions_.erase(std::remove(sessions_.begin(), sessions_.end(), session), sessions_.end());
}

void Server::broadcast_message(const std::string& message) {
    std::cout << "Broadcasting message" << std::endl;
    for (auto& session : sessions_) {
        session->send_to_client(message);
    }
}


void handle_client(boost::asio::ip::tcp::socket socket) {
    //Create a buffer for chars received from client
    /*char buffer[1024];
    while (true) {
        size_t bytes_read = socket.read_some(boost::asio::buffer(buffer));
        std::string message(buffer, bytes_read);
        //If received message is "quit" then stop
        if (message=="quit") break;

        std::cout << "Received: " << message << std::endl;

        socket.send(boost::asio::buffer(message));
    }*/
    char buffer[1024];

    socket.async_read_some(
        boost::asio::buffer(buffer),
        [&](boost::system::error_code ec, std::size_t bytes_read
    ){
        if (!ec) {
            std::cout << "Bytes read: " << bytes_read << std::endl;
            std::string message(buffer, bytes_read);
            std::cout << "Received: " << message << std::endl;
        }
        else {
            std::cout << "Error: " << ec.message() << std::endl;
        }
    });
}

void accept_client(boost::asio::ip::tcp::acceptor& acceptor) {
    acceptor.async_accept([&acceptor](boost::system::error_code ec, boost::asio::ip::tcp::socket socket) {
        if (!ec) {
            std::cout << "Someone connected!" << std::endl;
            handle_client(std::move(socket));
            accept_client(acceptor);
        }
    });
}

Document& Server::get_document() {
    return document_;
}