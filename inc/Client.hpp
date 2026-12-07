#ifndef CLIENT_HPP
#define CLIENT_HPP

# include <string>
# include <sys/socket.h>
# include <iostream>
# include <vector>
# include "Message.hpp"

class Client
{
    private:
        int _fd;
        std::string _nickname;
        std::string _inputBuffer;
        std::string _outputBuffer;
    public:
        Client(int fd);
        ~Client();

        int getFd() const;
        bool receiveData();
        bool sendData();
        bool hasPendingOutput() const;

        void setNickname(const std::string &nickname);
        void queueMessage(const std::string &message);

        std::string getNickname() const;

        std::vector<Message> processInput();
};

#endif