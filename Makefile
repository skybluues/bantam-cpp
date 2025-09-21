all: bantam

bantam: Main.cpp Parser.cpp Parselet.cpp Expression.h Lexer.h Parselet.h Parser.h Token.h
	g++ -o bantam Main.cpp Parser.cpp Parselet.cpp

clean:
	rm -f bantam
