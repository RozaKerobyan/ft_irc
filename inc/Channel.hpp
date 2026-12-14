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
    public:
        Channel(const std::string &name);

        void addMember(int fd);
        void removeMember(int fd);
        void setTopic(const std::string &topic);

        bool hasMember(int fd) const;

        std::string getName() const;
        std::string getTopic() const;

        const std::vector<int> &getMembers() const;
};

#endif