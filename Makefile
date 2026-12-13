# -*- MakeFile -*-
#target: dependencies
#	action (mind to use tab!!!)

CC = g++

CFLAGS = -Wall -Wextra -Weffc++ -Wcast-align -Wcast-qual -Wctor-dtor-privacy -Wempty-body -Wfloat-equal -Wformat-security -Wformat=2 \
-Wignored-qualifiers -Winit-self -Winline -Wlogical-op -Wmain -Wmissing-declarations -Wno-missing-field-initializers -Wmissing-include-dirs -Wnon-virtual-dtor \
-Woverloaded-virtual -Wpointer-arith -Wredundant-decls -Wshadow -Wsign-promo -Wstack-usage=8192 -Wstrict-aliasing -Wstrict-null-sentinel \
-Wswitch-default -Wtype-limits -Wundef -Wunreachable-code -Wwrite-strings -fexceptions -g -pipe -D_DEBUG -D_EJUDGE_CLIENT_SIDE \
-D_EJC -Wno-format -Wno-format-security \
-MMD 

# -MMD created .d file with header files target depends on
 
SOURCES = main.cpp                        \
		  $(wildcard backend/*.cpp)       \
		  $(wildcard common/*.cpp)        \
		  $(wildcard frontend/*.cpp)      \
		  $(wildcard middleend/*.cpp)     \
		  $(wildcard utils/*.cpp)         

OBJECTS = $(addprefix build/, $(SOURCES:.cpp=.o))  # literally - split SOURCES into words and then replace every .cpp suffix with .o suffix

DEPENDENCIES = $(OBJECTS:.o=.d)

all: build/main.exe

build/main.exe: $(OBJECTS) # @ is the name of the target
	@$(CC) $(OBJECTS) -o $@

build/%.o: %.cpp  # % stands for pattern, -c - stop before linker
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) -c $< -o $@

-include $(DEPENDENCIES)

# inserts all of the text from DEPENDENCIES files

run:
	./build/main.exe

clean:
	@rm -rf $(OBJECTS) build/main.exe

