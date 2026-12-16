#include "common/constants.hpp"
#include "diagnostic_client/diagnostic_client.hpp"

#include <iostream>

int main()
{
    DiagnosticClient client {constants::ip_address, constants::port};

    client.start();
    std::cin.get();
    client.stop();

    return 0;
}
