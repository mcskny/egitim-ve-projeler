CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2
INCLUDES  = -I../third_party

kume_islemleri: main.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) main.cpp -o kume_islemleri

clean:
	rm -f kume_islemleri

.PHONY: clean
