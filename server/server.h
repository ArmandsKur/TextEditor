#ifndef TEXTEDITOR_SERVER_H
#define TEXTEDITOR_SERVER_H

#include "document.h"

#include <boost/asio.hpp>
#include <vector>
#include <memory>
#include <string>

class Session;

class Server {
private:
    Document document_;

    boost::asio::io_context& io_context_;
    boost::asio::ip::tcp::acceptor acceptor_;
    std::vector<std::shared_ptr<Session>> sessions_;
    short port_;
public:
    Server(boost::asio::io_context& io_context, short port);

    void start();
    void broadcast_message(const std::string& message);
    void remove_session(std::shared_ptr<Session> session);

    Document& get_document();
private:
    void accept_client();
};

#endif //TEXTEDITOR_SERVER_H