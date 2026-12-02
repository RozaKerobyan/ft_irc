#ifndef CLIENT_HPP
#define CLIENT_HPP

# include <string>
# include <sys/socket.h>
# include <cerrno>
# include <iostream>
# include <vector>
# include "Message.hpp"
class Client
{
    private:
        int _fd;
        std::string _nickname;
        std::string _inputBuffer;
    public:
        Client(int fd);
        ~Client();

        int getFd() const;
        bool receiveData();

        void setNickname(const std::string &nickname);
        std::string getNickname() const;
        std::vector<Message> processInput();
};

#endif