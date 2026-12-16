#ifndef CHANNEL_HPP
#define CHANNEL_HPP

# include <string>
# include <vector>

class Channel
{
    private:
        std::string _name;
        std::string _topic;
        std::vector<int> _members;
        std::vector<int> _operators;
        std::vector<int> _invited;

        bool _topicAllow;
        bool _inviteOnly;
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

        bool hasMember(int fd) const;
        bool isOperator(int fd) const;
        bool getTopicAllow() const;
        bool getInvited(int fd) const;
        bool getInviteOnly() const;
        
        std::string getName() const;
        std::string getTopic() const;

        const std::vector<int> &getMembers() const;
};

#endif