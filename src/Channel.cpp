#include "Channel.hpp"

Channel::Channel(const std::string &name) : _name(name), _topic(""), _key(""),
    _members(), _operators(), _invited(), _topicAllow(false), _invitedOnly(false),
    _limitEnabled(false) {}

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
            removeOperator(fd);
            removeInvitation(fd);
            if (_operators.empty() && !_members.empty())
                addOperator(_members[0]);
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

void Channel::setInviteOnly(bool enabled)
{
    _invitedOnly = enabled;
}

bool Channel::getInviteOnly() const
{
    return (_invitedOnly);
}

void Channel::addInvitation(int fd)
{
    _invited.push_back(fd);
}

void Channel::removeInvitation(int fd)
{
    for (size_t i = 0; i < _invited.size(); i++)
    {
        if (_invited[i] == fd)
        {
            _invited.erase(_invited.begin() + i);
            return ;
        }
    }
}

bool Channel::getInvited(int fd) const
{
    for (size_t i = 0; i < _invited.size(); i++)
    {
        if (_invited[i] == fd)
            return (true);
    }
    return (false);
}

void Channel::setKey(const std::string &key)
{
    _key = key;
}

std::string Channel::getKey() const
{
    return (_key);
}

void Channel::setUserLimit(size_t limit)
{
    _userLimit = limit;
}

size_t Channel::getUserLimit() const
{
    return (_userLimit);
}

void Channel::setLimitEnabled(bool enable)
{
    _limitEnabled = enable;
}

bool Channel::getLimitEnable() const
{
    return (_limitEnabled);
}

const std::vector<int> &Channel::getOperators() const
{
    return(_operators);
}