CXX      = g++
CXXFLAGS = -Wall -std=c++17 -Iinclude
OBJ      = main.o buku.o

perpustakaan: $(OBJ)
	$(CXX) $(OBJ) -o perpustakaan

main.o: src/main.cpp include/buku.h
	$(CXX) $(CXXFLAGS) -c src/main.cpp

buku.o: src/buku.cpp include/buku.h
	$(CXX) $(CXXFLAGS) -c src/buku.cpp

clean:
	rm -f *.o perpustakaan