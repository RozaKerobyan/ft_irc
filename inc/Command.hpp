#ifndef COMMAND_HPP
#define COMMAND_HPP

# include "Server.hpp"
# include "Client.hpp"
# include "Message.hpp"

class Server;
class Client;
class Message;

class Command
{
    public:
        static void execute(Server &server, Client &client, const Message &message);
};

#endif