#ifndef UDP_SOCKET
#define UDP_SOCKET

#include "../../../common/message.hpp"
#include "socket_handler/socket_handler.hpp"

#include <netinet/in.h>
#include <sys/socket.h>

#include <string_view>

class UDPSocket
{
public:
    explicit UDPSocket(std::string_view address, int port);
    bool bind();
    void receive(Message& message, int bytes) const;

private:
    using SockAddrPtr = struct sockaddr*;

    SocketHandler m_handler;
    sockaddr_in m_address {};
};

#endif
