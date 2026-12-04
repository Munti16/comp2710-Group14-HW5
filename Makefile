all: main

main:
	g++ -std=c++11 main.cpp -o a.out

clean:
	rm -f *.o *.out
