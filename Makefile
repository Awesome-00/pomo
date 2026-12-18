CXXFLAGS = -std=c++17 -Wall -Wextra

pomo: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o pomo -lncursesw