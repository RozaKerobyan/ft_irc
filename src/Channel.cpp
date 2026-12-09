#include "Channel.hpp"

Channel::Channel(const std::string &name) : _name(name) {}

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