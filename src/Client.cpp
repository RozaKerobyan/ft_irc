#include "Client.hpp"
#include "Message.hpp"

Client::Client(int fd) : _fd(fd), _nickname(""), _inputBuffer(""), _outputBuffer("") {}

Client::~Client() {}

int Client::getFd() const
{
    return (_fd);
}

bool Client::receiveData()
{
    char buffer[1024];
    ssize_t bytesReceived = recv(_fd, buffer, sizeof(buffer), 0);

    if (bytesReceived > 0)
    {
        _inputBuffer.append(buffer, bytesReceived);
        return (true);
    }
    return (false);
}

std::vector<Message> Client::processInput()
{
    std::vector<Message> messages;
    size_t pos;

    while ((pos = _inputBuffer.find("\n")) != std::string::npos)
    {
        std::string cmd = _inputBuffer.substr(0, pos);
        if (!cmd.empty() && cmd[cmd.size() - 1] == '\r')
            cmd.erase(cmd.size() - 1);
        _inputBuffer.erase(0, pos + 1);

        Message msg;
        msg.parse(cmd);
        messages.push_back(msg);
    }
    return(messages);
}

void Client::setNickname(const std::string &nickname)
{
    _nickname = nickname;
}

std::string Client::getNickname() const
{
    return (_nickname);
}

void Client::queueMessage(const std::string &message)
{
    _outputBuffer += message;
}

bool Client::sendData()
{
    if (_outputBuffer.empty())
        return (true);
    
    ssize_t byteSent = send(_fd, _outputBuffer.c_str(), _outputBuffer.size(), 0);
    
    if (byteSent <= 0)
        return (false);

    _outputBuffer.erase(0, byteSent);
    return (true);
}

bool Client::hasPendingOutput() const
{
    return (!_outputBuffer.empty());
}

