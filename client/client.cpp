#include <iostream>
#include <thread>
#include <boost/asio.hpp>

class Client {
private:
    boost::asio::io_context& io_context_;
    boost::asio::ip::tcp::socket socket_;
    char buffer_[1024];
public:
    Client(boost::asio::io_context& io_context): io_context_(io_context), socket_(io_context) {}

    void connect(std::string host, std::string port) {
        boost::asio::ip::tcp::resolver resolver(io_context_);
        auto endpoints = resolver.resolve(host, port);
        boost::asio::connect(socket_, endpoints);
    }

    void start_receiving() {
        read_message();
    }

    void send_message(std::string message) {
        socket_.send(boost::asio::buffer(message));
    }

private:
    void read_message() {
        //lambda callback function with buffer as input and on execution it fills buffer, ec and bytes_read with data
        socket_.async_read_some(
            boost::asio::buffer(buffer_),
            [this](boost::system::error_code ec, std::size_t bytes_read
        ){
            if (!ec) {
                std::string message(buffer_, bytes_read);
                std::cout << "Received: " << message << std::endl;

                read_message();
            } else if (ec == boost::asio::error::eof) {
                // Client disconnected gracefully
                std::cout << "Client disconnected gracefully" << std::endl;
            }else {
                std::cout << "Error: " << ec.message() << std::endl;
            }
        });
    }
};

int main() {
    //Create io_context and use it to create client class
    boost::asio::io_context io_context;
    Client client(io_context);
    //Connect to server and start receiving messages
    client.connect("localhost", "8080");
    client.start_receiving();

    //Create new thread for sending user input to server
    std::thread input_thread([&client]() {
        std::string message;
        //Constantly perform getline until user inputs "quit"
        while (std::getline(std::cin, message)) {
            client.send_message(message);
            if (message == "quit") break;
        }
    });

    io_context.run();

    input_thread.join();

    return 0;
}