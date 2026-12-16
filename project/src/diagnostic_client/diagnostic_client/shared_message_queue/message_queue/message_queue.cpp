#include "message_queue.hpp"

#include <iostream>
#include <optional>
#include <queue>

void MessageQueue::push(const ReadingMessage& message)
{
    if (m_queue.size() >= max_queue_size)
        m_queue.pop();

    m_queue.push(message);
}

std::optional<ReadingMessage> MessageQueue::pop()
{
    if (empty())
    {
        std::cerr << "Queue is empty\n";
        return std::nullopt;
    }

    const ReadingMessage message {m_queue.front()};
    m_queue.pop();

    return message;
}

bool MessageQueue::empty() const
{
    return m_queue.empty();
}
