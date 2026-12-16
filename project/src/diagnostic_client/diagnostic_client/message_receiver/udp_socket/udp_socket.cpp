#include "udp_socket.hpp"

#include "../../../common/message.hpp"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#include <string_view>

UDPSocket::UDPSocket(std::string_view address, int port)
{
    m_address.sin_family = AF_INET;
    m_address.sin_port = htons(port);
    inet_pton(AF_INET, address.data(), &m_address.sin_addr);
}

bool UDPSocket::bind()
{
    return ::bind(m_handler.fd(), reinterpret_cast<SockAddrPtr>(&m_address),
        sizeof(m_address)) == 0;
}

void UDPSocket::receive(Message& message, int bytes) const
{
    message.bytes = recvfrom(m_handler.fd(), message.buffer.data(), bytes, 0,
        nullptr, nullptr);
}
