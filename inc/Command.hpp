#ifndef COMMAND_HPP
#define COMMAND_HPP

# include "Server.hpp"
# include "Client.hpp"
# include "Message.hpp"
# include <string>

class Server;
class Client;
class Message;

class Command
{
    private:
        static void handleNick(Server &server, Client &client, const Message &message);
        static void handleUser(Server &server, Client &client, const Message &message);
        static void handlePass(Server &server, Client &client, const Message &message);
        static void handleJoin(Server &server, Client &client, const Message &message);
        
        static bool isValidNickname(const std::string &nickname);
        static bool isValidChannelName(const std::string &name);
    public:
        static void execute(Server &server, Client &client, const Message &message);
};

#endif