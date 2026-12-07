#include "Server.hpp"

Server::Server(int port, const std::string &password)
    : _port(port), _password(password), _serverSocket(-1)
{
    createSocket();
    setNonBlocking(_serverSocket);
    configureSocket();
    bindSocket();
    listenSocket(); 
    addPollFd(_serverSocket);
}

Server::~Server() {}

void Server::createSocket()
{
    _serverSocket = socket(AF_INET, SOCK_STREAM, 0);
}

void Server::configureSocket()
{
    int opt = 1;
    if (setsockopt(_serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1)
        throw std::runtime_error("Failed to configure socket");
}

void Server::bindSocket()
{
    struct sockaddr_in serverAddress;

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(_port);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(_serverSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress)) == -1)
        throw std::runtime_error("Failed to bind socket");
}

void Server::listenSocket()
{
    if (listen(_serverSocket, SOMAXCONN) == -1)
        throw std::runtime_error("Failed to listen on socket");
}

void Server::acceptClient()
{
    int clientFd = accept(_serverSocket, NULL, NULL);

    if (clientFd == -1)
        throw std::runtime_error("Failed to accept client");
    
    try
    {
        setNonBlocking(clientFd);
    }
    catch (...)
    {
        close(clientFd);
        throw ;
    }
    std::cout << "New client connected!" << std::endl; // temprorary message
    _clients.push_back(Client(clientFd));
    addPollFd(clientFd);
}

void Server::setNonBlocking(int fd)
{
    if (fcntl(fd, F_SETFL, O_NONBLOCK) == -1)
        throw std::runtime_error("Failed to set non-blocking mode");
}

void Server::addPollFd(int fd)
{
    struct pollfd pfd;

    pfd.fd = fd;
    pfd.events = POLLIN;
    pfd.revents = 0;

    _pollFds.push_back(pfd);
}

void Server::run()
{
    while (true)
    {
        int ret = poll(&_pollFds[0], _pollFds.size(), -1);

        if (ret == -1)
            throw std::runtime_error("Poll failed");
        size_t i = 0;
        while (i < _pollFds.size())
        {
            bool removed = false;
            short events = _pollFds[i].revents;

            if (_pollFds[i].fd == _serverSocket)
            {
                if (events & POLLIN)
                    acceptClient();
            }
            else
            {
                if (events & (POLLHUP | POLLERR | POLLNVAL))
                {
                    int fd = _pollFds[i].fd;
                    removeClient(fd);
                    removed = true;
                }
                else 
                {
                    if (events & POLLIN)
                    {
                        Client *client = findClient(_pollFds[i].fd);

                        if (client != NULL)
                        {
                            if (client->receiveData())
                            {
                                std::vector<Message> messages = client->processInput();

                                for (size_t j = 0; j < messages.size(); j++)
                                {
                                    std::cout << "Command: " << messages[j].getCommand() << std::endl;
                                    std::vector<std::string> params = messages[j].getParams();
                                    for (size_t k = 0; k < params.size(); k++)
                                        std::cout << "Parameter: " << params[k] << std::endl;
                                    
                                    Command::execute(*this, *client, messages[j]);
                                }
                            }
                            else
                            {
                                int fd = client->getFd();
                                removeClient(fd);
                                removed = true;
                            }
                        }
                    }
                    if (!removed && (events & POLLOUT))
                    {
                        Client *client = findClient(_pollFds[i].fd);

                        if (client != NULL)
                        {
                            int fd = client->getFd();

                            if (!client->sendData())
                            {
                                removeClient(fd);
                                removed = true;
                            }
                            else
                                updatePollEvents(fd);
                        }
                    }
                }
            }
            if (!removed)
                i++;
        }
    }
}

Client *Server::findClient(int fd)
{
    for (size_t i = 0; i < _clients.size(); i++)
    {
        if (_clients[i].getFd() == fd)
            return (&_clients[i]);
    }
    return (NULL);
}

void Server::removeClient(int fd)
{
    close(fd);

    for (size_t i = 0; i < _pollFds.size(); i++)
    {
        if (_pollFds[i].fd == fd)
        {
            _pollFds.erase(_pollFds.begin() + i);
            break ;
        }
    }
    for (size_t i = 0; i < _clients.size(); i++)
    {
        if (_clients[i].getFd() == fd)
        {
            _clients.erase(_clients.begin() + i);
            break ;
        }
    }
}

bool Server::checkDoubleNickname(const std::string &nickname, int exceptFd) const
{
    for (size_t i = 0; i < _clients.size(); i++)
    {
        if (_clients[i].getFd() != exceptFd && _clients[i].getNickname() == nickname)
            return (true);
    }
    return (false);
}

bool Server::isValidNickname(const std::string &nickname) const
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

void Server::handleNick(Client &client, const Message &message)
{
    std::vector<std::string> params = message.getParams();

    if (params.empty())
    {
        std::cout << "Error: No nickname given" << std::endl;
        return ;
    }
    if (checkDoubleNickname(params[0], client.getFd()))
    {
        std::cout << "Error: Nickname already in use" << std::endl;
        return ;
    }
    if (!isValidNickname(params[0]))
    {
        std::cout << "Error: Invalid nickanme" << std::endl;
        return ;
    }
    client.setNickname(params[0]);
    queueMessage(client.getFd(), ":server 001 " + client.getNickname() + " :Welcome to IRC\r\n");
}

void Server::updatePollEvents(int fd)
{
    Client *client = findClient(fd);
    
    if (client == NULL)
        return ;
    
    for (size_t i = 0; i < _pollFds.size(); i++)
    {
        if (_pollFds[i].fd == fd)
        {
            _pollFds[i].events = POLLIN;
            
            if (client->hasPendingOutput())
                _pollFds[i].events |= POLLOUT;
            return ;    
        }
    }
}

void Server::queueMessage(int fd, const std::string &message)
{
    Client *client = findClient(fd);

    if (client == NULL)
        return ;
    
    client->queueMessage(message);
    updatePollEvents(fd);
}   