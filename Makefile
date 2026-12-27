CXXFLAGS = -std=c++17 -Wall -Wextra

pomo: main.cpp font.h
	$(CXX) $(CXXFLAGS) main.cpp -o pomo -lncursesw

PREFIX ?= $(HOME)/.
PREFIX ?= $(HOME)/.local

install: pomo
	install -Dm755 pomo $(PREFIX)/bin/pomolocal

install: pomo
	install -Dm755 pomo $(PREFIX)/bin/pomo