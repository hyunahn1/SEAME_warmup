NAME		= audi_r8

CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++14

# Source files
SRCS		= main.cpp \
			  Car.cpp \
			  parts/Engine.cpp \
			  parts/Wheel.cpp \
			  parts/Brake.cpp \
			  parts/Transmission.cpp \
			  parts/Suspension.cpp \
			  parts/FuelTank.cpp

OBJS		= $(SRCS:.cpp=.o)

# Header files
HEADERS		= IPart.hpp \
			  Car.hpp \
			  parts/Engine.hpp \
			  parts/Wheel.hpp \
			  parts/Brake.hpp \
			  parts/Transmission.hpp \
			  parts/Suspension.hpp \
			  parts/FuelTank.hpp

# Colors for output
COLOR_RESET	= \033[0m
COLOR_GREEN	= \033[32m
COLOR_YELLOW= \033[33m
COLOR_BLUE	= \033[34m

all: $(NAME)

$(NAME): $(OBJS)
	@echo "$(COLOR_BLUE) Linking $(NAME)...$(COLOR_RESET)"
	@$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)
	@echo "$(COLOR_GREEN) Build successful!$(COLOR_RESET)"
	@echo "$(COLOR_YELLOW)Run with: make run$(COLOR_RESET)"

%.o: %.cpp $(HEADERS)
	@echo "$(COLOR_BLUE) Compiling $<...$(COLOR_RESET)"
	@$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	@echo "$(COLOR_YELLOW) Cleaning object files...$(COLOR_RESET)"
	@rm -f $(OBJS)

fclean: clean
	@echo "$(COLOR_YELLOW) Cleaning executable...$(COLOR_RESET)"
	@rm -f $(NAME)

re: fclean all

run: $(NAME)
	@echo "\n$(COLOR_GREEN) Running Audi R8 V10 Performance Demo...$(COLOR_RESET)\n"
	@./$(NAME)

.PHONY: all clean fclean re run

