#include "server.h"
#include "session.h"
#include "document.h"
#include <iostream>
#include <thread>
#include <boost/asio.hpp>


/* Session class function definitions*/

Session::Session(boost::asio::ip::tcp::socket socket, Server& server) : socket_(std::move(socket)), server_(server) {}

void Session::start() {
    read_message();
}

void Session::send_to_client(const std::string& message) {
    socket_.send(boost::asio::buffer(message));
}

void Session::send_message(const std::string& message) {
    server_.broadcast_message(message);
}

//Function to read the messages asynchronously
void Session::read_message() {
    //lambda callback function with buffer as input and on execution it fills buffer, ec and bytes_read with data
    socket_.async_read_some(
        boost::asio::buffer(buffer_),
        [this](boost::system::error_code ec, std::size_t bytes_read
    ){
        if (!ec) {
            std::string message(buffer_, bytes_read);
            std::cout << "Received: " << message << std::endl;
            //If received message is "quit" remove the session from server session list and stop reading messages
            if (message == "quit") {
                server_.remove_session(shared_from_this());
                return;
            }
            /***** Old code for just chat application, replaced with handling document
            //Broadcast message to all clients
            send_message(message);
            *******/

            //handle_document_operation(message);
            parse_document_operation(message);

            read_message();
        }
        else {
            std::cout << "Error: " << ec.message() << std::endl;
            //In case of error remove session from the sessions list
            server_.remove_session(shared_from_this());
        }
    });
}

void Session::handle_document_operation(const std::string& message) {
    Document& doc = server_.get_document();

    for (char c : message) {
        doc.insert(doc.size(),c);
    }

    //Insert newline to distinguish inserts
    doc.insert(doc.size(), '\n');

    // Broadcast the full document to all clients
    std::string full_document = "DOCUMENT_UPDATE:\n" + doc.get_text() + "--- END DOCUMENT ---\n";
    server_.broadcast_message(full_document);

    // Debug print
    doc.print();
}

void Session::parse_document_operation(const std::string& message) {
    Document& doc = server_.get_document();

    if (message == "show") {
        // Broadcast the full document to all clients
        std::string full_document = "DOCUMENT_UPDATE:\n" + doc.get_text() + "--- END DOCUMENT ---\n";
        server_.broadcast_message(full_document);
    }

    size_t first_pos = message.find(':');
    std::string command = message.substr(0, first_pos);

    if (command == "insert") {
        //Find position of second ':' and use it do detect both position and text to insert
        size_t second_pos = message.find(':',first_pos+1);
        short position = std::stoi(message.substr(first_pos + 1, second_pos));
        std::string text = message.substr(second_pos+1);

        for (int char_pos = 0; char_pos < text.length(); char_pos++) {
            doc.insert(position+char_pos,text[char_pos]);
        }
    } else if (command == "delete") {
        size_t second_pos = message.find(':',first_pos+1);
        short position = std::stoi(message.substr(first_pos + 1, second_pos));
        short erase_count = std::stoi(message.substr(second_pos + 1));

        doc.erase(position,erase_count);

    } else {
        // In case extracted command is none from the expected, do nothing
        return;
    }
}
