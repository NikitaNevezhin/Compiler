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

SOURCES = main.cpp \
		  utils/StringTools.cpp utils/FloatTools.cpp utils/FileTools.cpp \
		  tree/tree_general.cpp tree/tree_graph_dump.cpp \
		  diff/expr_parser.cpp diff/calc.cpp diff/lexer.cpp diff/simplifier.cpp \
		  common/op_calc.cpp common/op_table.cpp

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

