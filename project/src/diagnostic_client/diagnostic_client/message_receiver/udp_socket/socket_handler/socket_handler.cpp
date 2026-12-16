#include "socket_handler.hpp"

#include <unistd.h>
#include <sys/socket.h>

#include <iostream>
#include <utility>

SocketHandler::SocketHandler()
    : m_fd {::socket(AF_INET, SOCK_DGRAM, 0)}
{
    if (m_fd < 0)
        std::cerr << "Failed to create a socket\n";
}

SocketHandler::SocketHandler(SocketHandler&& other) noexcept
    : m_fd {std::exchange(other.m_fd, -1)}
{

}

SocketHandler& SocketHandler::operator=(SocketHandler&& other) noexcept
{
    if (this != &other)
        std::swap(m_fd, other.m_fd);

    return *this;
}

SocketHandler::~SocketHandler()
{
    if (m_fd >= 0)
        close(m_fd);
}

int SocketHandler::fd() const
{
    return m_fd;
}
