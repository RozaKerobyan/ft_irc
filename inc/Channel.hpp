#ifndef CHANNEL_HPP
#define CHANNEL_HPP

# include <string>
# include <vector>

class Channel
{
    private:
        std::string _name;
        std::string _topic;
        std::string _key;
        std::vector<int> _members;
        std::vector<int> _operators;
        std::vector<int> _invited;

        size_t _userLimit;

        bool _topicAllow;
        bool _invitedOnly;
        bool _limitEnabled;
    public:
        Channel(const std::string &name);

        void addMember(int fd);
        void removeMember(int fd);
        void setTopic(const std::string &topic);
        void addOperator(int fd);
        void removeOperator(int fd);
        void setTopicAllow(bool allow);
        void addInvitation(int fd);
        void removeInvitation(int fd);
        void setInviteOnly(bool enable);
        void setKey(const std::string &key);
        void setUserLimit(size_t limit);
        void setLimitEnabled(bool enable);

        bool hasMember(int fd) const;
        bool isOperator(int fd) const;
        bool getTopicAllow() const;
        bool getInvited(int fd) const;
        bool getInviteOnly() const;
        bool getLimitEnable() const;

        std::string getName() const;
        std::string getTopic() const;
        std::string getKey() const;

        size_t getUserLimit() const;

        const std::vector<int> &getMembers() const;
        const std::vector<int> &getOperators() const;
};

#endif