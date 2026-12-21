#include "Message.hpp"

Message::Message() : _command(""), _params() {}

Message::~Message() {}

void Message::parse(const std::string &line)
{
    _command.clear();
    _params.clear();

    if (line.empty())
        return ;
        
    std::istringstream iss(line);
    iss >> _command;
    std::string param;

    if (_command.empty())
        return ;
    while (iss >> param)
    {
        if (param[0] == ':')
        {
            std::string trailing;
            std::getline(iss, trailing);

            param.erase(0, 1);
            if (!trailing.empty())
                param += trailing;
            _params.push_back(param);
            break ;
        }
        _params.push_back(param);
    }
}

std::string Message::getCommand() const
{
    return (_command);
}

std::vector<std::string> Message::getParams() const
{
    return (_params);
}