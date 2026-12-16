#include "Channel.hpp"

Channel::Channel(const std::string &name) : _name(name), _topic(""), 
_members(), _operators(), _topicAllow(false) {}

std::string Channel::getName() const
{
    return (_name);
}

void Channel::addMember(int fd)
{
    _members.push_back(fd);
}

void Channel::removeMember(int fd)
{
    for (size_t i = 0; i < _members.size(); i++)
    {
        if (_members[i] == fd)
        {
            _members.erase(_members.begin() + i);
            return ;
        }
    }
}

bool Channel::hasMember(int fd) const
{
    for (size_t i = 0; i < _members.size(); i++)
    {
        if (_members[i] == fd)
            return (true);
    }
    return (false);
}

const std::vector<int> &Channel::getMembers() const
{
    return (_members);
}

void Channel::setTopic(const std::string &topic)
{
    _topic = topic;
}

std::string Channel::getTopic() const
{
    return (_topic);
}

void Channel::addOperator(int fd)
{
    if (!isOperator(fd))
        _operators.push_back(fd);
}

void Channel::removeOperator(int fd)
{
    for (size_t i = 0; i < _operators.size(); i++)
    {
        if (_operators[i] == fd)
        {
            _operators.erase(_operators.begin() + i);
            return ;
        }
    }
}

bool Channel::isOperator(int fd) const
{
    for (size_t i = 0; i < _operators.size(); i++)
    {
        if (_operators[i] == fd)
            return (true);
    }
    return (false);
}

void Channel::setTopicAllow(bool allow)
{
    _topicAllow = allow;
}

bool Channel::getTopicAllow() const
{
    return (_topicAllow);
}