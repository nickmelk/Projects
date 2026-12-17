#include "shared_message_queue.hpp"

#include "../../protobuf/schema.pb.h"

#include <mutex>
#include <optional>

void SharedMessageQueue::push(const ReadingMessage& message)
{
    std::unique_lock<std::mutex> lock(m_mutex);

    m_queue.push(message);
    lock.unlock();
    m_cv.notify_one();
}

std::optional<ReadingMessage> SharedMessageQueue::pop()
{
    std::unique_lock<std::mutex> lock(m_mutex);
    m_cv.wait(lock, [this]() {return !m_queue.empty() || m_is_closed;});

    if (m_queue.empty() && m_is_closed)
        return std::nullopt;

    return m_queue.pop();
}

void SharedMessageQueue::close()
{
    m_is_closed = true;
    m_cv.notify_one();
}
