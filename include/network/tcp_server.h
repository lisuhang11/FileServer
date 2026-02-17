#pragma once

#include <boost/asio.hpp>
#include <memory>
#include <string>

using boost::asio::ip::tcp;

class Session : public std::enable_shared_from_this<Session> {
public:
    Session(tcp::socket socket);
    void start();

private:
    void do_read();
    void do_write(const std::string& message);
    
    tcp::socket socket_;
    enum { max_length = 8192 };
    char data_[max_length];
};

class FileServer {
public:
    FileServer(boost::asio::io_context& io_context, short port);

private:
    void do_accept();
    
    tcp::acceptor acceptor_;
};
