FLAGS=-Wshadow -Winit-self -Wredundant-decls -Wcast-align -Wundef -Wfloat-equal -Winline -Wunreachable-code -Wmissing-declarations -Wmissing-include-dirs -Wswitch-enum -Wswitch-default -Weffc++ -Wmain -Wextra -Wall -g -pipe -fexceptions -Wcast-qual -Wconversion -Wctor-dtor-privacy -Wempty-body -Wformat-security -Wformat=2 -Wignored-qualifiers -Wlogical-op -Wno-missing-field-initializers -Wnon-virtual-dtor -Woverloaded-virtual -Wpointer-arith -Wsign-promo -Wstack-usage=8192 -Wstrict-aliasing -Wstrict-null-sentinel -Wtype-limits -Wwrite-strings -Werror=vla -D_DEBUG -D_EJUDGE_CLIENT_SIDE

all: diff

diff : main.o buffer.o diff.o diff_dump.o diff_input.o mathematics.o diff_tex.o reading.o
	g++ main.o buffer.o diff.o diff_input.o diff_dump.o mathematics.o diff_tex.o reading.o -o diff $(FLAGS)

main.o : main.cpp diff.h diff_struct.h diff_dump.h diff_tex.h reading.h
	g++ main.cpp -c $(FLAGS)

buffer.o : lib/onegin/buffer.cpp lib/onegin/buffer.h
	g++ -c lib/onegin/buffer.cpp $(FLAGS)

diff.o : diff.cpp  diff.h diff_struct.h diff_dump.h lib/math/mathematics.h dsl.h diff_tex.h random_frases.h
	g++ -c diff.cpp $(FLAGS)

diff_dump.o : diff_dump.cpp diff_dump.h diff_struct.h
	g++ -c diff_dump.cpp $(FLAGS)

diff_input.o : diff_input.cpp lib/onegin/buffer.h diff_struct.h diff_dump.h
	g++ -c diff_input.cpp $(FLAGS)

mathematics.o : lib/math/mathematics.cpp lib/math/mathematics.h
	g++ -c lib/math/mathematics.cpp $(FLAGS)

diff_tex.o : diff_tex.cpp diff_struct.h dsl.h diff_tex.h
	g++ -c diff_tex.cpp $(FLAGS)

reading.o : reading.cpp diff.h diff_struct.h diff_dump.h dsl.h lib/onegin/buffer.h
	g++ -c reading.cpp $(FLAGS)

.PHONY: clean

clean:
	rm -f *.o