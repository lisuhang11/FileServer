#include "network/tcp_server.h"
#include <iostream>
#include <memory>

Session::Session(tcp::socket socket) : socket_(std::move(socket)) {
}

void Session::start() {
    do_read();
}

void Session::do_read() {
    auto self(shared_from_this());
    socket_.async_read_some(boost::asio::buffer(data_, max_length),
        [this, self](boost::system::error_code ec, std::size_t length) {
            if (!ec) {
                std::string message(data_, length);
                std::cout << "Received: " << message << std::endl;
                
                // Process message (will be extended for upload commands)
                do_write("Message received: " + message);
            }
        });
}

void Session::do_write(const std::string& message) {
    auto self(shared_from_this());
    boost::asio::async_write(socket_, boost::asio::buffer(message),
        [this, self](boost::system::error_code ec, std::size_t /*length*/) {
            if (!ec) {
                do_read();
            }
        });
}

FileServer::FileServer(boost::asio::io_context& io_context, short port)
    : acceptor_(io_context, tcp::endpoint(tcp::v4(), port)) {
    do_accept();
}

void FileServer::do_accept() {
    acceptor_.async_accept(
        [this](boost::system::error_code ec, tcp::socket socket) {
            if (!ec) {
                std::cout << "New connection accepted" << std::endl;
                std::make_shared<Session>(std::move(socket))->start();
            }
            do_accept();
        });
}
