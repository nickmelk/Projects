#include "diagnostic_client.hpp"

#include <string_view>

DiagnosticClient::DiagnosticClient(std::string_view address, int port)
    : m_receiver {address, port}
{
    
}

void DiagnosticClient::start()
{
    m_is_running = true;
    m_receiver.start(m_queue, m_is_running);

    if (!m_is_running)
        return;

    m_processor.start(m_queue, m_is_running);
}

void DiagnosticClient::stop()
{
    if (!m_is_running)
        return;

    m_is_running = false;
    m_queue.close();
}
