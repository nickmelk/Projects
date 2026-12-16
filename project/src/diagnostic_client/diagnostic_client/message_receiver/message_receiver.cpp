#include "message_receiver.hpp"

#include "../../common/message.hpp"
#include "../thread_handler/thread_handler.hpp"
#include "../shared_message_queue/shared_message_queue.hpp"

#include <atomic>
#include <chrono>
#include <functional>
#include <iostream>
#include <optional>
#include <string_view>
#include <thread>

MessageReceiver::MessageReceiver(std::string_view address, int port)
    : m_socket {address, port}
{
    
}

void MessageReceiver::start(SharedMessageQueue& queue,
    std::atomic_bool& is_running)
{
    if (!m_socket.bind())
    {
        std::cerr << "Failed to bind to an address\n";
        is_running = false;
        return;
    }

    m_thread_handler = ThreadHandler {&MessageReceiver::loop, this,
        std::ref(queue), std::ref(is_running)};
}

void MessageReceiver::loop(SharedMessageQueue& queue,
    std::atomic_bool& is_running) const
{
    using namespace std::literals::chrono_literals;

    while (is_running)
    {
        Message message {};
        m_socket.receive(message, Message::buffer_size);

        if (message.bytes < 0)
        {
            std::cerr << "Failed to receive a packet\n";
            is_running = false;
            queue.close();
            return;
        }

        auto reading {parse_message(message)};

        if (reading)
            queue.push(*reading);

        std::this_thread::sleep_for(1s);
    }
}

std::optional<ReadingMessage> MessageReceiver::parse_message(
    const Message& message) const
{
    ReadingMessage reading {};
    if (reading.ParseFromArray(message.buffer.data(), message.bytes))
        return reading;
    else
    {
        std::cerr << "Failed to parse a message\n";
        return std::nullopt;
    }
}
