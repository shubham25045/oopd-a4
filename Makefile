# ================================
#   University ERP (C++ Project)
# ================================

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pthread

# Automatically detect all .cpp files in the folder
SRCS = $(wildcard *.cpp)

# Convert all .cpp into .o
OBJS = $(SRCS:.cpp=.o)

# Output binary
TARGET = erp_project

# Default rule
all: $(TARGET)

# Link object files
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Compile rule for each .cpp
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -f $(OBJS) $(TARGET)

# Run the program
run: all
	./$(TARGET)
