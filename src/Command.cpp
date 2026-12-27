#include "Command.hpp"

void Command::execute(Server &server, Client &client, const Message &message)
{
    std::string command = message.getCommand();

    if (message.getCommand().empty())
        return ;
    for (size_t i = 0; i < command.size(); i++)
        command[i] = std::toupper(command[i]);

    if (!client.getRegistered() && command != "PASS" && command != "NICK" 
        && command != "USER" && command != "CAP" && command != "PING")
    {
        server.queueMessage(client.getFd(), ":server 451 * :You have not registered\r\n");
        server.logEvent("ERROR", "Unregistered client attempted " + command);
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
    else if (command == "PART")
        Command::handlePart(server, client, message);
    else if (command == "QUIT")
        Command::handleQuit(server, client, message);
    else if (command == "NAMES")
        Command::handleNames(server, client, message);
    else if (command == "LIST")
        Command::handleList(server, client, message);
    else if (command == "PRIVMSG")
        Command::handlePrivmsg(server, client, message);
    else if (command == "TOPIC")
        Command::handleTopic(server, client, message);
    else if (command == "MODE")
        Command::handleMode(server, client, message);
    else if (command == "INVITE")
        Command::handleInvite(server, client, message);
    else if (command == "KICK")
        Command::handleKick(server, client, message);
    else if (command == "CAP")
        Command::handleCap(server, client, message);
    else if (command == "PING")
        Command::handlePing(server, client, message);
    else
    {
        server.queueMessage(client.getFd(), 
        ":server 421 " + client.getNickname() + " " 
        + command + " :Unknown command \r\n");

        server.logEvent("ERROR", client.getNickname() + ": Unknown command " + command);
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
    std::string oldNick = client.getNickname();

    bool firstTimeNick = existNick.empty();

    if (existNick.empty())
        existNick = "*";
    if (params.empty())
    {
        server.queueMessage(client.getFd(), ":server 431 " + 
        existNick + " :No nickname given\r\n");
        server.logEvent("ERROR", "Client: No nickname given");
        return ;
    }
    if (server.checkDoubleNickname(params[0], client.getFd()))
    {
        server.queueMessage(client.getFd(), ":server 433 " +
        existNick + " " + params[0] + " :Nickname is already in use\r\n");
        server.logEvent("ERROR", "Client: Nickname already in use: " + params[0]);
        return ;
    }
    if (!isValidNickname(params[0]))
    {
        server.queueMessage(client.getFd(), ":server 432 " + 
        existNick + " " + params[0] + " :Invalid nickname\r\n");
        server.logEvent("ERROR", "Client: Invalid nickname: " + params[0]);
        return ;
    }
    if (!firstTimeNick)
    {
        std::string reply = ":" + existNick + "!" + client.getUsername()
        + "@localhost NICK :" + params[0] + "\r\n";

        server.sendToClientChannels(client.getFd(), reply);
        server.queueMessage(client.getFd(), reply);
    }
    client.setNickname(params[0]);
    if (!firstTimeNick)
        server.logEvent("NICK", oldNick + " changed nickname to " + client.getNickname());
    server.checkRegistration(client);
}

void Command::handleUser(Server &server, Client &client, const Message &message)
{
    std::vector<std::string> params = message.getParams();

    if (params.size() < 4)
    {
        server.queueMessage(client.getFd(), ":server 461 " + client.getNickname() 
        + " USER :Not enough parameters\r\n");
        server.logEvent("ERROR", "Client: Not enough parameters for USER");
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
        server.logEvent("ERROR", "Client: Not enough parameters for PASS");
        return ;
    }
    if (client.getPass())
    {
        server.queueMessage(client.getFd(), ":server 462 * :You may not register\r\n");
        server.logEvent("ERROR", "Client: PASS already received");
        return ;
    }
    if (!server.checkPassword(params[0]))
    {
        server.queueMessage(client.getFd(), ":server 464 * :Password incorrect\r\n");
        server.logEvent("ERROR", "Client: Incorrect server password");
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
        server.logEvent("ERROR", client.getNickname() + ": Not enough parameters for JOIN");
        return ;
    }
    std::string channelName = params[0];
    if (!isValidChannelName(channelName))
    {
        server.queueMessage(client.getFd(), ":server 476 " + client.getNickname()
        + " " + channelName + " :Bad Channel Mask\r\n");
        server.logEvent("ERROR", client.getNickname() + ": Invalid channel name " + channelName);
        return ;
    }
    
    Channel *channel = server.findChannel(channelName);
    bool newChannel = false;

    if (channel == NULL)
    {
        channel = server.createChannel(channelName);
        newChannel = true;
    }
    if (channel->hasMember(client.getFd()))
        return ;
    if (!channel->getKey().empty())
    {
        if (params.size() < 2 || params[1] != channel->getKey())
        {
            server.queueMessage(client.getFd(), ":server 475 " + client.getNickname()
            + " " + channelName + " :Cannot join channel (+k)\r\n");
            server.logEvent("ERROR", client.getNickname() + ": Wrong or missing key for " + channelName);

            return ;
        }
    }
    if (channel->getInviteOnly() && !channel->getInvited(client.getFd()))
    {
        server.queueMessage(client.getFd(), ":server 473 " + client.getNickname()
        + " " + channelName + " :Cannot join channel (+i)\r\n");
        server.logEvent("ERROR", client.getNickname() + ": Cannot join invite-only channel " + channelName);
        return ;
    }
    if (channel->getLimitEnable() && channel->getMembers().size() >= channel->getUserLimit())
    {
        server.queueMessage(client.getFd(), ":server 471 " + client.getNickname()
        + " " + channelName + " :Cannot join channel (+l)\r\n");
        server.logEvent("ERROR", client.getNickname() + ": Channel is full " + channelName);
        return ;
    }

    channel->addMember(client.getFd());
    server.logEvent("JOIN", client.getNickname() + " joined " + channelName);

    if (channel->getInvited(client.getFd()))
        channel->removeInvitation(client.getFd());
    if (newChannel)
        channel->addOperator(client.getFd());
    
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

void Command::handlePart(Server &server, Client &client, const Message &message)
{
    std::vector<std::string> params = message.getParams();

    if (params.empty())
    {
        server.queueMessage(client.getFd(), ":server 461 " + client.getNickname()
        +  " PART :Not enough parameters\r\n");
        server.logEvent("ERROR", client.getNickname() + ": Not enough parameters for PART");
        return ;
    }

    std::string channelName = params[0];
    Channel *channel = server.findChannel(channelName);

    if (channel == NULL)
    {
        server.queueMessage(client.getFd(), ":server 403 " + client.getNickname()
        +  " " +  channelName + " :No such channel\r\n");

        server.logEvent("ERROR", client.getNickname() + ": No such channel " + channelName);
        return ;
    }
    if (!channel->hasMember(client.getFd()))
    {
        server.queueMessage(client.getFd(), ":server 442 " + client.getNickname()
        + " " + channelName + " :You're not on that channel\r\n");
        server.logEvent("ERROR", client.getNickname() + ": Not a member of " + channelName);
        return ;
    }

    std::string reply = ":" + client.getNickname() + "!" + client.getUsername()
    + "@localhost PART " + channelName + "\r\n";
    const std::vector<int> &members = channel->getMembers();

    for (size_t i = 0; i < members.size(); i++)
        server.queueMessage(members[i], reply);
    
    channel->removeMember(client.getFd()); 
    server.logEvent("PART", client.getNickname() + " left " + channelName);

    if (channel->getMembers().empty())
        server.removeChannel(channelName);
}

void Command::handleQuit(Server &server, Client &client, const Message &message)
{
    std::vector<std::string> params = message.getParams();
    std::string reason = "Client Quit";

    if (!params.empty())
        reason = params[0];

    std::string reply = ":" + client.getNickname() + "!"
    + client.getUsername() + "@localhost QUIT :" + reason + "\r\n";

    server.sendToClientChannels(client.getFd(), reply);
    server.logEvent("QUIT", client.getNickname() + " disconnected");
    server.removeClient(client.getFd());
}

void Command::handleNames(Server &server, Client &client, const Message &message)
{
    std::vector<std::string> params = message.getParams();

    if (params.empty())
    {
        return ;
    }

    std::string channelName = params[0];
    Channel *channel = server.findChannel(channelName);

    if (channel == NULL)
    {
        server.queueMessage(client.getFd(), ":server 366 " + client.getNickname()
        + " " + channelName + " :End of NAMES list\r\n");
        return ;
    }

    const std::vector<int> &members = channel->getMembers();
    std::string names;

    for (size_t i = 0; i < members.size(); i++)
    {
        Client *member = server.findClient(members[i]);
        if (member != NULL)
        {
            if (!names.empty())
                names += " ";
            if (channel->isOperator(members[i]))
                names += "@";
            names += member->getNickname();
        }
    }

    std::string reply = ":server 353 " + client.getNickname()
    + " = " + channelName + " :" + names + "\r\n";

    server.queueMessage(client.getFd(), reply);
    server.queueMessage(client.getFd(), ":server 366 " + client.getNickname() + " "
    + channelName + " :End of NAMES list\r\n");

    server.logEvent("NAMES", client.getNickname() + " requested members of " + channelName);
}

void Command::handleList(Server &server, Client &client, const Message &message)
{
    (void)message;

    const std::vector<Channel> &channels = server.getChannels();
    for (size_t i = 0; i < channels.size(); i++)
    {
        std::string channelName = channels[i].getName();
        size_t memberCount = channels[i].getMembers().size();

        std::ostringstream count;
        count << memberCount;

        std::string reply = ":server 322 " + client.getNickname()
        + " " + channelName + " " + count.str() + " :" + channels[i].getTopic() + "\r\n";

        server.queueMessage(client.getFd(), reply);
    }
    server.queueMessage(client.getFd(), ":server 323 " + client.getNickname() + " :End of LIST\r\n");
    server.logEvent("LIST", client.getNickname() + " requested channel list");
}

void Command::handlePrivmsg(Server &server, Client &client, const Message &message)
{
    std::vector<std::string> params = message.getParams();

    if (params.empty())
    {
        server.queueMessage(client.getFd(), ":server 411 " + client.getNickname()
        + " :No recipient given (PRIVMSG)\r\n");
        server.logEvent("ERROR", client.getNickname() + ": No recipient given for PRIVMSG");
        return ;
    }
    if (params.size() < 2 || params[1].empty())
    {
        server.queueMessage(client.getFd(), ":server 412 " + client.getNickname()
        + " :No text to send\r\n");
        server.logEvent("ERROR", client.getNickname() + ": No text provided for PRIVMSG");
        return ;
    }
    
    std::string recipient = params[0];
    std::string text = params[1];
    std::string sender = ":" + client.getNickname() + "!" + client.getUsername() + "@localhost";
    std::string reply = sender + " PRIVMSG " + recipient + " :" + text + "\r\n";
    
    if (recipient[0] == '#') // channnel msg
    {
        Channel *channel = server.findChannel(recipient);
    
        if (channel == NULL)
        {
            server.queueMessage(client.getFd(), ":server 403 " + client.getNickname()
            + " " + recipient + " :No such channel\r\n");
            server.logEvent("ERROR", client.getNickname() + ": No such channel " + recipient);
            return ;
        }
        if (!channel->hasMember(client.getFd()))
        {
            server.queueMessage(client.getFd(), ":server 404 " + client.getNickname()
            + " " + recipient + " :Cannot send to channel\r\n");
            server.logEvent("ERROR", client.getNickname() + ": Cannot send message to " + recipient);
            return ;
        }

        const std::vector<int> &members = channel->getMembers();
        for (size_t i = 0; i < members.size(); i++)
        {
            if (members[i] != client.getFd())
                server.queueMessage(members[i], reply);
        }
        server.logEvent("PRIVMSG", client.getNickname() + " sent a message to " + recipient);
    }
    else // priv msg
    {
        Client *target = server.findClientByNickname(recipient);

        if (target == NULL)
        {
            server.queueMessage(client.getFd(), ":server 401 " + client.getNickname()
            + " " + recipient + " :No such nick/channel\r\n");
            server.logEvent("ERROR", client.getNickname() + ": No such nickname " + recipient);
            return ;
        }
        server.queueMessage(target->getFd(), reply);
        server.logEvent("PRIVMSG", client.getNickname() + " sent a message to " + target->getNickname());
    }
}

void Command::handleTopic(Server &server, Client &client, const Message &message)
{
    std::vector<std::string> params = message.getParams();

    if (params.empty())
    {
        server.queueMessage(client.getFd(), ":server 461 " + client.getNickname()
        + " TOPIC :Not enough parameters\r\n");
        server.logEvent("ERROR", client.getNickname() + ": Not enough parameters for TOPIC");
        return ;
    }

    std::string channelName = params[0];
    Channel *channel = server.findChannel(channelName);

    if (channel == NULL)
    {
        server.queueMessage(client.getFd(), ":server 403 " + client.getNickname()
        + " " + channelName + " :No such channel\r\n");
        server.logEvent("ERROR", client.getNickname() + ": No such channel " + channelName);
        return ;
    }
    if (!channel->hasMember(client.getFd()))
    {
        server.queueMessage(client.getFd(), ":server 442 " + client.getNickname()
        + " " + channelName + " :You're not on that channel\r\n");
        server.logEvent("ERROR", client.getNickname() + ": Not a member of " + channelName);
        return ;
    }
    if (params.size() == 1)
    {
        std::string topic = channel->getTopic();

        if (topic.empty())
        {
            server.queueMessage(client.getFd(), ":server 331 " + client.getNickname()
            + " " + channelName + " :No topic is set\r\n");
        }
        else
        {
            server.queueMessage(client.getFd(), ":server 332 " + client.getNickname()
            + " " + channelName + " :" + topic + "\r\n");
        }
        return ;
    }

    std::string newTopic = params[1];

    if (channel->getTopicAllow() && !channel->isOperator(client.getFd()))
    {
        server.queueMessage(client.getFd(), ":server 482 " + client.getNickname()
        + " " + channelName + " :You're not channel operator\r\n");
        server.logEvent("ERROR", client.getNickname() + ": Not an operator in " + channelName);
        return ;
    }

    channel->setTopic(newTopic);

    server.logEvent("TOPIC", client.getNickname() + " changed topic of " + channel->getName() + " to: " + newTopic); 

    std::string reply = ":" + client.getNickname() + "!" + client.getUsername() + "@localhost TOPIC "
    + channelName + " :" + newTopic + "\r\n";

    const std::vector<int> &members = channel->getMembers();
    for (size_t i = 0; i < members.size(); i++)
    {
        server.queueMessage(members[i], reply);
    }
}

void Command::handleMode(Server &server, Client &client, const Message &message)
{
    std::vector<std::string> params = message.getParams();
    const std::string nick = client.getNickname();

    if (params.empty() || params[0].empty())
    {
        server.queueMessage(client.getFd(), ":server 461 " + nick
            + " MODE :Not enough parameters\r\n");
        server.logEvent("ERROR", nick + ": Not enough parameters for MODE");
        return ;
    }

    // User mode
    if (params[0][0] != '#')
    {
        if (params[0] != nick)
            server.queueMessage(client.getFd(), ":server 502 " + nick
                + " :Cannot change mode for other users\r\n");
        else if (params.size() == 1)
            server.queueMessage(client.getFd(), ":server 221 " + nick + " +\r\n");
        else
            server.queueMessage(client.getFd(), ":server 501 " + nick
                + " :Unknown MODE flag\r\n");
        return ;
    }

    const std::string channelName = params[0];
    Channel *channel = server.findChannel(channelName);

    if (channel == NULL)
    {
        server.queueMessage(client.getFd(), ":server 403 " + nick
            + " " + channelName + " :No such channel\r\n");
        server.logEvent("ERROR", nick + ": No such channel " + channelName);
        return ;
    }
    if (!channel->hasMember(client.getFd()))
    {
        server.queueMessage(client.getFd(), ":server 442 " + nick
            + " " + channelName + " :You're not on that channel\r\n");
        server.logEvent("ERROR", nick + ": Not a member of " + channelName);
        return ;
    }

    // Show current modes
    if (params.size() == 1)
    {
        std::string current = "+";
        std::string args;

        if (channel->getTopicAllow())
            current += "t";
        if (channel->getInviteOnly())
            current += "i";
        if (!channel->getKey().empty())
        {
            current += "k";
            args += " " + channel->getKey();
        }
        if (channel->getLimitEnable())
        {
            std::stringstream ss;
            ss << channel->getUserLimit();
            current += "l";
            args += " " + ss.str();
        }
        server.queueMessage(client.getFd(), ":server 324 " + nick
            + " " + channelName + " " + current + args + "\r\n");
        return ;
    }

    const std::string modes = params[1];

    // Ban list request (irssi)
    if (modes == "b" || modes == "+b")
    {
        server.queueMessage(client.getFd(), ":server 368 " + nick
            + " " + channelName + " :End of channel ban list\r\n");
        return ;
    }
    if (!channel->isOperator(client.getFd()))
    {
        server.queueMessage(client.getFd(), ":server 482 " + nick
            + " " + channelName + " :You're not channel operator\r\n");
        server.logEvent("ERROR", nick + ": Not an operator in " + channelName);
        return ;
    }

    char sign = '+';
    char lastSign = 0;
    size_t argIndex = 2;
    std::string applied;
    std::string appliedArgs;
    std::string logArgs;    

    for (size_t i = 0; i < modes.size(); ++i)
    {
        const char c = modes[i];

        if (c == '+' || c == '-')
        {
            sign = c;
            continue ;
        }
        if (std::string("itkol").find(c) == std::string::npos)
        {
            server.queueMessage(client.getFd(), ":server 472 " + nick
                + " " + std::string(1, c) + " :is unknown mode char \r\n");
            server.logEvent("ERROR", nick + ": Unknown mode " + std::string(1, c));
            continue ;
        }

        const bool needsArg = (c == 'o' || (sign == '+' && (c == 'k' || c == 'l')));
        std::string arg;

        if (needsArg)
        {
            if (argIndex < params.size())
                arg = params[argIndex++];
            if (arg.empty())
            {
                server.queueMessage(client.getFd(), ":server 461 " + nick
                    + " MODE :Not enough parameters\r\n");
                server.logEvent("ERROR", nick + ": Missing parameter for MODE");
                continue ;
            }
        }

        if (c == 't')
            channel->setTopicAllow(sign == '+');
        else if (c == 'i')
            channel->setInviteOnly(sign == '+');
        else if (c == 'k')
            channel->setKey(sign == '+' ? arg : "");
        else if (c == 'l' && sign == '+')
        {
            std::stringstream ss(arg);
            size_t limit = 0;

            if (arg.find_first_not_of("0123456789") != std::string::npos
                || !(ss >> limit) || limit == 0)
            {
                server.queueMessage(client.getFd(), ":server 461 " + nick
                    + " MODE :Invalid limit\r\n");
                server.logEvent("ERROR", nick + ": Invalid channel limit for " + channelName);
                continue ;
            }
            channel->setUserLimit(limit);
            channel->setLimitEnabled(true);
        }
        else if (c == 'l')
        {
            channel->setLimitEnabled(false);
            channel->setUserLimit(0);
        }
        else // 'o'
        {
            Client *target = server.findClientByNickname(arg);

            if (target == NULL)
            {
                server.queueMessage(client.getFd(), ":server 401 " + nick
                    + " " + arg + " :No such nick\r\n");
                server.logEvent("ERROR", nick + ": No such nickname " + arg);
                continue ;
            }
            if (!channel->hasMember(target->getFd()))
            {
                server.queueMessage(client.getFd(), ":server 441 " + nick
                    + " " + arg + " " + channelName + " :They aren't on that channel\r\n");
                server.logEvent("ERROR", nick + ": " + arg + " is not a member of " + channelName);
                continue ;
            }
            if (sign == '+')
                channel->addOperator(target->getFd());
            else if (channel->isOperator(target->getFd())
                && channel->getOperators().size() == 1)
            {
                server.queueMessage(client.getFd(), ":server 482 " + nick
                    + " " + channelName + " :Cannot remove the last channel operator\r\n");
                server.logEvent("ERROR", nick + ": Cannot remove the last operator from " + channelName);
                continue ;
            }
            else
                channel->removeOperator(target->getFd());
        }

        if (sign != lastSign)
        {
            applied += sign;
            lastSign = sign;
        }
        applied += c;
        if (needsArg)
        {
            appliedArgs += " " + arg;
            logArgs += (c == 'k') ? " ********" : " " + arg;
        }
    }

    if (applied.empty())
        return ;

    server.logEvent("MODE", nick + " set mode " + applied + logArgs + " on " + channelName);

    const std::string reply = ":" + nick + "!" + client.getUsername()
     + "@localhost MODE " + channelName + " " + applied + appliedArgs + "\r\n";
    const std::vector<int> &members = channel->getMembers();

    for (size_t i = 0; i < members.size(); i++)
        server.queueMessage(members[i], reply);
}

void Command::handleInvite(Server &server, Client &client, const Message &message)
{
    std::vector<std::string> params = message.getParams();

    if (params.size() < 2)
    {
        server.queueMessage(client.getFd(), ":server 461 " + client.getNickname()
        + " INVITE :Not enough parameters\r\n");
        server.logEvent("ERROR", client.getNickname() + ": Not enough parameters for INVITE");
        return ;
    }

    Client *target = server.findClientByNickname(params[0]);

    if (target == NULL)
    {
        server.queueMessage(client.getFd(), ":server 401 " + client.getNickname()
        + " " + params[0] + " :No such nick\r\n");
        server.logEvent("ERROR", client.getNickname() + ": No such nickname " + params[0]);
        return ;
    }

    std::string channelName = params[1];
    Channel *channel = server.findChannel(channelName);

    if (channel == NULL)
    {
        server.queueMessage(client.getFd(), ":server 403 " + client.getNickname()
        + " " + channelName + " :No such channel\r\n");
        server.logEvent("ERROR", client.getNickname() + ": No such channel " + channelName);
        return ;
    }
    if (!channel->hasMember(client.getFd()))
    {
        server.queueMessage(client.getFd(), ":server 442 " + client.getNickname()
        + " " + channelName + " :You're not on that channel\r\n");
        server.logEvent("ERROR", client.getNickname() + ": Not a member of " + channelName);
        return ;
    }
    if (channel->getInviteOnly() && !channel->isOperator(client.getFd()))
    {
        server.queueMessage(client.getFd(), ":server 482 " + client.getNickname()
        + " " + channelName + " :You're not channel operator\r\n");
        server.logEvent("ERROR", client.getNickname() + ": Not an operator in invite-only channel " + channelName);
        return ;
    }
    if (channel->hasMember(target->getFd()))
    {
        server.queueMessage(client.getFd(),":server 443 " + client.getNickname()
        + " " + target->getNickname() + " " + channelName + " :is already on channel\r\n");
        server.logEvent("ERROR", client.getNickname() + ": " + target->getNickname() + " is already on " + channelName);
        return ;
    }
    
    channel->addInvitation(target->getFd());

    server.queueMessage(target->getFd(), ":" + client.getNickname() + "!"
    + client.getUsername() + "@localhost INVITE " + target->getNickname() + " :" + channelName + "\r\n");

    server.queueMessage(client.getFd(), ":server 341 " + client.getNickname()
    + " " + target->getNickname() + " " + channelName + "\r\n");

    server.logEvent("INVITE", client.getNickname() + " invited " + target->getNickname()
    + " to " + channelName);
}

void Command::handleKick(Server &server, Client &client, const Message &message)
{
    std::vector<std::string> params = message.getParams();

    if (params.size() < 2)
    {
        server.queueMessage(client.getFd(), ":server 461 " + client.getNickname()
        + " KICK :Not enough parameters\r\n");
        server.logEvent("ERROR", client.getNickname() + ": Not enough parameters for KICK");
        return ;
    }

    std::string channelName = params[0];
    Channel *channel = server.findChannel(channelName);

    if (channel == NULL)
    {
        server.queueMessage(client.getFd(), ":server 403 " + client.getNickname()
        + " " + channelName + " :No such channel\r\n");
        server.logEvent("ERROR", client.getNickname() + ": No such channel " + channelName);
        return ;
    }
    if (!channel->hasMember(client.getFd()))
    {
        server.queueMessage(client.getFd(), ":server 442 " + client.getNickname()
        + " " + channelName + " :You're not on that channel\r\n");
        server.logEvent("ERROR", client.getNickname() + ": Not a member of " + channelName);
        return ;
    }
    if (!channel->isOperator(client.getFd()))
    {
        server.queueMessage(client.getFd(), ":server 482 " + client.getNickname()
        + " " + channelName + " :You're not channel operator\r\n");
        server.logEvent("ERROR", client.getNickname() + ": Not an operator in " + channelName);
        return ;
    }

    std::string targetNick = params[1];
    Client *target = server.findClientByNickname(targetNick);

    if (target == NULL)
    {
        server.queueMessage(client.getFd(), ":server 401 " + client.getNickname()
        + " " + targetNick + " :No such nick\r\n");
        server.logEvent("ERROR", client.getNickname() + ": No such nickname " + targetNick);
        return ;
    }
    if (!channel->hasMember(target->getFd()))
    {
        server.queueMessage(client.getFd(), ":server 441 " + client.getNickname()
        + " " + targetNick + " " + channelName + " :They aren't on that channel\r\n");
        server.logEvent("ERROR", client.getNickname() + ": " + targetNick + " is not a member of " + channelName);
        return ;
    }

    std::string reason = "Kicked from channel";
    if (params.size() >= 3)
        reason = params[2];
    
    std::string reply = ":" + client.getNickname() + "!" + client.getUsername() + "@localhost KICK "
    + channelName + " " + targetNick + " :" + reason + "\r\n";

    const std::vector<int> &members = channel->getMembers();
    for (size_t i = 0; i < members.size(); i++)
        server.queueMessage(members[i], reply);
    
    channel->removeMember(target->getFd());

    server.logEvent("KICK", client.getNickname() + " kicked " + targetNick
    + " from " + channelName + " (" + reason + ")");

    if (channel->getMembers().empty())
        server.removeChannel(channelName);
}

void Command::handleCap(Server &server, Client &client, const Message &message)
{
    std::vector<std::string> params = message.getParams();

    if (params.empty())
        return ;

    std::string cmd = params[0];
    for (size_t i = 0; i < cmd.size(); i++)
        cmd[i] = std::toupper(cmd[i]);
    
    std::string nick = client.getNickname();
    if (nick.empty())
        nick = "*";

    if (cmd == "LS")
        server.queueMessage(client.getFd(), ":server CAP " + nick + " LS :\r\n");
    else if (cmd == "LIST")
        server.queueMessage(client.getFd(), ":server CAP " + nick + " LIST :\r\n");
    else if (cmd == "REQ")
    {
        if (params.size() < 2)
            return ;
        server.queueMessage(client.getFd(), ":server CAP " + nick + " NAK :" + params[1] + "\r\n");
    }
    else if (cmd == "END")
        return ;
}

void Command::handlePing(Server &server, Client &client, const Message &message)
{
    std::vector<std::string> params = message.getParams();

    if (params.empty())
    {
        server.queueMessage(client.getFd(), ":server 461 " + client.getNickname()
        + " PING :Not enough parameters\r\n");
        return ;
    }
    server.queueMessage(client.getFd(), ":server PONG server :" + params[0] + "\r\n");
}