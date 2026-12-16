#ifndef SOCKET_HANDLER_HPP
#define SOCKET_HANDLER_HPP

class SocketHandler
{
public:
    SocketHandler();
    SocketHandler(const SocketHandler& other) = delete;
    SocketHandler& operator=(const SocketHandler& other) = delete;
    SocketHandler(SocketHandler&& other) noexcept;
    SocketHandler& operator=(SocketHandler&& other) noexcept;
    ~SocketHandler();

    int fd() const;

private:
    int m_fd {};
};

#endif
