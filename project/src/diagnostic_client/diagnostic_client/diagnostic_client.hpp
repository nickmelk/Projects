#ifndef DIAGNOSTIC_CLIENT_HPP
#define DIAGNOSTIC_CLIENT_HPP

#include "message_processor/message_processor.hpp"
#include "message_receiver/message_receiver.hpp"
#include "shared_message_queue/shared_message_queue.hpp"

#include <atomic>
#include <string_view>

class DiagnosticClient
{
public:
    DiagnosticClient(std::string_view address, int port);

    void start();
    void stop();

private:
    SharedMessageQueue m_queue;
    MessageReceiver m_receiver;
    MessageProcessor m_processor;
    std::atomic_bool m_is_running {false};
};

#endif
