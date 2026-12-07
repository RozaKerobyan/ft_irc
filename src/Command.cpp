#include "Command.hpp"

void Command::execute(Server &server, Client &client, const Message &message)
{
    std::string command = message.getCommand();

    if (command == "NICK")
        server.handleNick(client, message);
}