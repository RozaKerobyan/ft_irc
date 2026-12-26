#ifndef COMMAND_HPP
#define COMMAND_HPP

# include "Server.hpp"
# include "Client.hpp"
# include "Message.hpp"
# include <string>
# include <sstream>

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
        static void handlePart(Server &server, Client &client, const Message &message);
        static void handleQuit(Server &server, Client &client, const Message &message);
        static void handleNames(Server &server, Client &client, const Message &message);
        static void handleList(Server &server, Client &client, const Message &message);
        static void handlePrivmsg(Server &server, Client &client, const Message &message);
        static void handleTopic(Server &server, Client &client, const Message &message);
        static void handleMode(Server &server, Client &client, const Message &message);
        static void handleInvite(Server &server, Client &client, const Message &message);
        static void handleKick(Server &server, Client &client, const Message &message);
        static void handleCap(Server &server, Client &client, const Message &message);
        static void handlePing(Server &server, Client &client, const Message &message);
        
        static bool isValidNickname(const std::string &nickname);
        static bool isValidChannelName(const std::string &name);
    public:
        static void execute(Server &server, Client &client, const Message &message);
};

#endif