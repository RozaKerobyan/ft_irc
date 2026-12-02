#ifndef MESSAGE_HPP
#define MESSAGE_HPP

# include <string>
# include <vector>
# include <sstream>
class Message
{
    private:
        std::string _command;
        std::vector<std::string> _params;
    public:
        Message();
        ~Message();

        void parse(const std::string &line);
        std::string getCommand() const;
        std::vector<std::string> getParams() const;
};

#endif