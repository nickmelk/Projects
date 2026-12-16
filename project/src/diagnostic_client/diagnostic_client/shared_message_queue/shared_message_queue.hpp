#ifndef SHARED_MESSAGE_QUEUE
#define SHARED_MESSAGE_QUEUE

#include "../../protobuf/schema.pb.h"
#include "message_queue/message_queue.hpp"

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <optional>

class SharedMessageQueue
{
public:
    void push(const ReadingMessage& message);
    std::optional<ReadingMessage> pop();
    void close();

private:
    MessageQueue m_queue;
    std::mutex m_mutex;
    std::condition_variable m_cv;
    std::atomic_bool m_is_closed {false};
};

#endif
