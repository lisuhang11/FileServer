#include <iostream>
#include <boost/asio.hpp>
#include "network/tcp_server.h"

int main() {
    try {
        boost::asio::io_context io_context;
        FileServer server(io_context, 8080);
        
        std::cout << "File server started on port 8080" << std::endl;
        std::cout << "Supports: chunked upload, resume, instant upload, multiple storage platforms" << std::endl;
        
        io_context.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
