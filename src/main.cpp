#include "Server.hpp"
#include <iostream>
#include <cstdlib>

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
    int port = std::atoi(argv[1]);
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