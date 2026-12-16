#ifndef MESSAGE_RECEIVER_HPP
#define MESSAGE_RECEIVER_HPP

#include "../../common/message.hpp"
#include "../shared_message_queue/shared_message_queue.hpp"
#include "../thread_handler/thread_handler.hpp"
#include "udp_socket/udp_socket.hpp"

#include <atomic>
#include <optional>
#include <string_view>

class MessageReceiver
{
public:
    explicit MessageReceiver(std::string_view address, int port);

    void start(SharedMessageQueue& queue, std::atomic_bool& is_running);

private:
    void loop(SharedMessageQueue& queue, std::atomic_bool& is_running) const;
    std::optional<ReadingMessage> parse_message(const Message& message) const;

    UDPSocket m_socket;
    ThreadHandler m_thread_handler;
};

#endif
