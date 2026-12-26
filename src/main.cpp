#include "Server.hpp"
#include <iostream>
#include <cstdlib>
#include <csignal>
#include <signal.h>

volatile sig_atomic_t g_status = 1;

void handleSignal(int signal)
{
    (void)signal;
    g_status = 0;
}

bool checkPort(const std::string &port)
{
    if (port.empty())
        return (false);
    for (size_t i = 0; i < port.size(); i++)
    {
        if (!std::isdigit(port[i]))
            return (false);
    }

    long value = std::atol(port.c_str());
    if (value < 1 || value > 65535)
        return (false);

    return (true);
}

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        std::cerr << "❌ Usage: ./ircserv <port> <password>" << std::endl;
        return (1);
    }
    if (!checkPort(argv[1]))
    {
        std::cerr << "❌ Error: Invalid port" << std::endl;
        return (1);
    }
    if (argv[2][0] == '\0')
    {
        std::cerr << "❌ Error: Password cannot be empty" << std::endl;
        return (1);
    }
    int port = std::atoi(argv[1]);

    struct sigaction sa;

    sa.sa_handler = handleSignal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
    try
    {
        Server server(port, argv[2]);
        server.run();
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
        return (1);
    }
    return (0);
}