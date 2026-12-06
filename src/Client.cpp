#include "Client.hpp"
#include "Message.hpp"

Client::Client(int fd) : _fd(fd), _nickname(""), _inputBuffer("") {}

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
    else if (bytesReceived == 0) // client disconnect
    {
        return (false);
    }
    else if (errno == EAGAIN || errno == EWOULDBLOCK) // no data avaliable right now
    {
        return (true);
    }
    else if (errno == EINTR)
    {
        return (true);
    }
    else
    {
        return (false);
    }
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