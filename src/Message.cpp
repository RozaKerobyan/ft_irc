#include "Message.hpp"

Message::Message() : _command(""), _params() {}

Message::~Message() {}

void Message::parse(const std::string &line)
{
    std::istringstream iss(line);

    _command.clear();
    _params.clear();

    iss >> _command;
    
    std::string param;
    while (iss >> param)
    {
        if (param[0] == ':')
        {
            std::string trailing;
            std::getline(iss, trailing);

            param.erase(0, 1);
            if (!trailing.empty() && trailing[0] == ' ')
                trailing.erase(0, 1);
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