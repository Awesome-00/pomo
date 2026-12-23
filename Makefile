CXXFLAGS = -std=c++17 -Wall -Wextra

pomo: main.cpp font.h
	$(CXX) $(CXXFLAGS) main.cpp -o pomo -lncursesw