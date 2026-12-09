#include "Command.hpp"

void Command::execute(Server &server, Client &client, const Message &message)
{
    std::string command = message.getCommand();

    if (!client.getRegistered() && command != "PASS" 
        && command != "NICK" && command != "USER")
    {
        server.queueMessage(client.getFd(), ":server 451 * :You have not registered\r\n");
        return ;
    }
    if (command == "NICK")
        Command::handleNick(server, client, message);
    else if (command == "USER")
        Command::handleUser(server, client, message);
    else if (command == "PASS")
        Command::handlePass(server, client, message);
    else if (command == "JOIN")
        Command::handleJoin(server, client, message);
    else
    {
        server.queueMessage(client.getFd(), 
        ":server 421 " + client.getNickname() + " " 
        + command + " :Unknown command \r\n");
    }

}

bool Command::isValidNickname(const std::string &nickname)
{
    if (nickname.empty() || nickname.size() > 9)
        return (false);
    if (!std::isalpha(nickname[0]) && nickname[0] != '['
        && nickname[0] != ']' && nickname[0] != '\\'
        && nickname[0] != '`' && nickname[0] != '_'
        && nickname[0] != '^' && nickname[0] != '{'
        && nickname[0] != '}' && nickname[0] != '|')
        return (false);
    for (size_t i = 1; i < nickname.size(); i++)
    {
        if (!std::isalnum(nickname[i]) && nickname[i] != '-'
            && nickname[i] != '[' && nickname[i] != ']'
            && nickname[i] != '\\' && nickname[i] != '`'
            && nickname[i] != '_' && nickname[i] != '^'
            && nickname[i] != '{' && nickname[i] != '}'
            && nickname[i] != '|')
            return (false);
    }
    return (true);
}

void Command::handleNick(Server &server, Client &client, const Message &message)
{
    std::vector<std::string> params = message.getParams();
    std::string existNick = client.getNickname();

    if (existNick.empty())
        existNick = "*";
    if (params.empty())
    {
        server.queueMessage(client.getFd(), ":server 431 " + 
        existNick + " :No nickname given\r\n");
        return ;
    }
    if (server.checkDoubleNickname(params[0], client.getFd()))
    {
        server.queueMessage(client.getFd(), ":server 433 " +
        client.getNickname() + existNick + " " + params[0] 
        + " :Nickname is already in use\r\n");
        return ;
    }
    if (!isValidNickname(params[0]))
    {
        server.queueMessage(client.getFd(), ":server 432 " + 
        existNick + " " + params[0] + " :Invalid nickname\r\n");
        return ;
    }
    client.setNickname(params[0]);
    server.checkRegistration(client);
}

void Command::handleUser(Server &server, Client &client, const Message &message)
{
    std::vector<std::string> params = message.getParams();

    if (params.size() < 4)
    {
        server.queueMessage(client.getFd(), ":server 461 " + client.getNickname() 
        + " USER :Not enough parameters\r\n");
        return ;
    }
    client.setUsername(params[0]);
    client.setRealname(params[3]);
    server.checkRegistration(client);
}

void Command::handlePass(Server &server, Client &client, const Message &message)
{
    std::vector<std::string> params = message.getParams();
    if (params.empty())
    {
        server.queueMessage(client.getFd(), ":server 461 * PASS :Not enough parameters\r\n");
        return ;
    }
    if (client.getPass())
    {
        server.queueMessage(client.getFd(), ":server 462 * :You may not register\r\n");
        return ;
    }
    if (!server.checkPassword(params[0]))
    {
        server.queueMessage(client.getFd(), ":server 464 * :Password incorrect\r\n");
        return ;
    }
    client.setPass(true);
    server.checkRegistration(client);
}

void Command::handleJoin(Server &server, Client &client, const Message &message)
{
    std::vector<std::string> params = message.getParams();

    if (params.empty())
    {
        server.queueMessage(client.getFd(), ":server 461 " + client.getNickname()
        + " JOIN :Not enough parameters\r\n");
        return ;
    }
    std::string channelName = params[0];
    if (!isValidChannelName(channelName))
    {
        server.queueMessage(client.getFd(), ":server 476 " + client.getNickname()
        + " " + channelName + " :Bad Channel Mask\r\n");
        return ;
    }
    
    Channel *channel = server.findChannel(channelName);

    if (channel == NULL)
        channel = server.createChannel(channelName);
    if (channel->hasMember(client.getFd()))
        return ;
    channel->addMember(client.getFd());
    std::string reply = ":" + client.getNickname() + "!" + 
    client.getUsername() + "@localhost JOIN " + channelName + "\r\n";
    const std::vector<int> &members = channel->getMembers();

    for (size_t i = 0; i < members.size(); i++)
        server.queueMessage(members[i], reply);
}

bool Command::isValidChannelName(const std::string &name)
{
    if (name.empty() || name[0] != '#')
        return (false);
    if (name.size() == 1)
        return (false);
    return (true);
}