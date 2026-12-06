CC = g++
CFLAGS = -std=c++11 -Wall -Wextra
DEPFLAGS = -MMD -MP
INCLUDES = -Iinclude

SRCDIR = src
OBJDIR = obj
BINDIR = bin

SOURCES = $(wildcard $(SRCDIR)/*.cpp)
OBJECTS = $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.o,$(SOURCES))
DEPS = $(OBJECTS:.o=.d)

EXEC = $(BINDIR)/tp3.out
INPUT = input.txt
OUTPUT = output.txt

all: pastas $(EXEC)

pastas:
	mkdir -p $(OBJDIR) $(BINDIR)

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	$(CC) $(CFLAGS) $(INCLUDES) $(DEPFLAGS) -c $< -o $@

-include $(DEPS)

$(EXEC): $(OBJECTS)
	$(CC) $(CFLAGS) $^ -o $@


clean:
	rm -f $(OBJDIR)/*.o $(OBJDIR)/*.d $(EXEC)