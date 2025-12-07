#ifndef TEXTEDITOR_SESSION_H
#define TEXTEDITOR_SESSION_H

#include <boost/asio.hpp>
#include <string>

class Server;

class Session : public std::enable_shared_from_this<Session> {
private:
    boost::asio::ip::tcp::socket socket_;
    char buffer_[1024];
    Server& server_;

public:
    Session(boost::asio::ip::tcp::socket socket, Server& server);

    void start();
    void send_message(const std::string& message);
    void send_to_client(const std::string& message);
private:
    void read_message();
    void handle_document_operation(const std::string& message);
    void parse_document_operation(const std::string& message);
};

#endif //TEXTEDITOR_SESSION_H