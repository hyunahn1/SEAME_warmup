NAME = PhoneBook
SRCS = main.cpp PhoneBook.cpp Contact.cpp
OBJS = ${SRCS:.cpp=.o}

RM = rm -f
CC = clang++
CFLAGS = -Wall -Wextra -Werror -std=c++17


%.o: %.cpp
	${CC} ${CFLAGS} -c $< -o $@

.PHONY: all clean fclean re

all: ${NAME}

${NAME}: ${OBJS}
	${CC} ${CFLAGS} -o ${NAME} ${OBJS}

clean:
	${RM} ${OBJS}

fclean: clean
	${RM} ${NAME}

re: fclean all