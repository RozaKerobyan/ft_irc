#ifndef SERVER_HPP
#define SERVER_HPP

# include <iostream>
# include <string>
# include <vector>
# include <sys/socket.h>
# include <arpa/inet.h>
# include "Client.hpp"
# include <fcntl.h>
# include <poll.h>
# include <unistd.h>
# include <cctype>
# include "Command.hpp"
# include "Channel.hpp"
# include <ctime>
# include <cstring>
# include <csignal>

extern volatile std::sig_atomic_t g_status;

class Server
{
    private:
        int _port;
        std::string _password;
        int _serverSocket;
        std::vector<Client> _clients;
        std::vector<struct pollfd> _pollFds;

        void createSocket();
        void configureSocket();
        void bindSocket();
        void listenSocket();
        void acceptClient();
        void setNonBlocking(int fd);
        void addPollFd(int fd);
        void updatePollEvents(int fd);

        std::vector<Channel> _channels;
        std::string intToString(int value);
    public:
        Server(int port, const std::string &password);
        ~Server();

        void run();
        void queueMessage(int fd, const std::string &message);
        void checkRegistration(Client &client);
        void sendToClientChannels(int fd, const std::string &message);
        void removeClient(int fd);
        void removeChannel(const std::string &name);
        void showBanner();
        void logEvent(const std::string &type, const std::string &message);

        bool checkDoubleNickname(const std::string &nickname, int exceptFd) const;
        bool checkPassword(const std::string &password) const; 
        
        Client *findClient(int fd);
        Client *findClientByNickname(const std::string &nickname);
        Channel *findChannel(const std::string &name);
        Channel *createChannel(const std::string &name);

        const std::vector<Channel> &getChannels() const;
};

#endif