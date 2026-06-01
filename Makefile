all: skku_sh
skku_sh: Directory.o Entry.o File.o main.o
	g++ -W -Wall -o skku_sh Directory.o Entry.o File.o main.o

Directory.o: Directory.cc
	g++ -W -Wall -c -o Directory.o Directory.cc

Entry.o: Entry.cc
	g++ -W -Wall -c -o Entry.o Entry.cc

File.o: File.cc
	g++ -W -Wall -c -o File.o File.cc

main.o: main.cc
	g++ -W -Wall -c -o main.o main.cc

clean:
	rm -rf *.o skku_sh