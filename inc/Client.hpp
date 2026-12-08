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
        bool _verifyPass;
        bool _registered;
        std::string _nickname;
        std::string _inputBuffer;
        std::string _outputBuffer;
        std::string _username;
        std::string _realname;
    public:
        Client(int fd);
        ~Client();

        int getFd() const;
        bool receiveData();
        bool sendData();
        bool hasPendingOutput() const;
        bool getPass() const;
        bool getRegistered() const;
        
        void setNickname(const std::string &nickname);
        void queueMessage(const std::string &message);
        void setUsername(const std::string &username);
        void setRealname(const std::string &realname);
        void setPass(bool verifyPass);
        void setRegistered(bool registered);

        const std::string &getUsername() const;
        const std::string &getRealname() const;

        std::string getNickname() const;

        std::vector<Message> processInput();
};

#endif