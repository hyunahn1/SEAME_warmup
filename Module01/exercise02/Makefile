# **************************************************************************** #
#                                                                              #
#    Makefile - Exercise 02: Software Defined Car (Full OOP)                  #
#                                                                              #
# **************************************************************************** #

NAME		= oop_car_demo

CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++17

SRCS		= main.cpp \
			  Vehicle.cpp \
			  Engine.cpp \
			  Car.cpp \
			  SportsCar.cpp \
			  ElectricCar.cpp

OBJS		= $(SRCS:.cpp=.o)

HEADERS		= IVehicle.hpp \
			  Vehicle.hpp \
			  Engine.hpp \
			  Car.hpp \
			  SportsCar.hpp \
			  ElectricCar.hpp

all: $(NAME)

$(NAME): $(OBJS)
	@echo " Linking $(NAME)..."
	@$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)
	@echo " Build successful!"

%.o: %.cpp $(HEADERS)
	@echo " Compiling $<..."
	@$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	@echo " Cleaning object files..."
	@rm -f $(OBJS)

fclean: clean
	@echo " Cleaning executable..."
	@rm -f $(NAME)

re: fclean all

run: $(NAME)
	@echo "\n Running $(NAME)...\n"
	@./$(NAME)

.PHONY: all clean fclean re run

