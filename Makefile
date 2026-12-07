NAME    = ircserv
CPP      = c++
CPP_FLAGS  = -Wall -Wextra -Werror -std=c++98
SRCS    = src/main.cpp src/Server.cpp src/Client.cpp src/Channel.cpp src/Message.cpp src/Command.cpp
OBJS    = $(SRCS:.cpp=.o)
INCLUDES = -Iinc

all: $(NAME)

$(NAME): $(OBJS)
	$(CPP) $(CPP_FLAGS) -o $(NAME) $(OBJS)

%.o: %.cpp
	$(CPP) $(CPP_FLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
