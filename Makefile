CXX = g++
CXXFLAGS = -std=c++11 -pthread
outputs: main.o
	$(CXX) $(CXXFLAGS) -o assignment_6 main.o

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp

clean:
	rm -f *.o assignment_6