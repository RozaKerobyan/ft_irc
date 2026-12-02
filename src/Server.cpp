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
    
    std::cout << "New client connected!" << std::endl; // temprorary message
    setNonBlocking(clientFd);
    _clients.push_back(Client(clientFd));
    addPollFd(clientFd);
}

void Server::setNonBlocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);

    if (flags == -1)
        throw std::runtime_error("Failed to get socket flags");
    if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1)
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
        for (size_t i = 0; i < _pollFds.size(); i++)
        {
            if (_pollFds[i].revents & POLLIN)
            {
                if (_pollFds[i].fd == _serverSocket)
                    acceptClient();
                else
                {
                    Client *client = findClient(_pollFds[i].fd);

                    if (client != NULL)
                    {
                        if (client->receiveData())
                        {
                            std::vector<Message> messages = client->processInput();
                            std::cout << "Data: " << std::endl; // temprorary message
                        }
                        else
                            removeClient(client->getFd());
                    }
                }
            }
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