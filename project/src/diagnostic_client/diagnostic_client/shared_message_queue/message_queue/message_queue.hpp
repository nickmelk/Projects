#ifndef MESSAGE_QUEUE
#define MESSAGE_QUEUE

#include "../../../protobuf/schema.pb.h"

#include <optional>
#include <queue>

class MessageQueue
{
public:
    constexpr static int max_queue_size {100};

    void push(const ReadingMessage& message);
    std::optional<ReadingMessage> pop();
    bool empty() const;

private:
    std::queue<ReadingMessage> m_queue;
};

#endif
