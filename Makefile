CXX = g++
CXXFLAGS = -O2 -Wall -Werror -Wextra -std=c++17 -Iinclude
LDFLAGS =

EXE = hw-02_huffman
EXETEST = $(EXE)_test
SRCDIR = src
OBJDIR = obj

TESTDIR = test

OBJECTS = $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.o,$(wildcard $(SRCDIR)/*.cpp))
TESTOBJECTS = $(OBJDIR)/archive_stats.o $(OBJDIR)/huffman_encoder.o $(OBJDIR)/huffman_decoder.o $(OBJDIR)/huffman_archiver.o $(OBJDIR)/binary_io_helper.o $(OBJDIR)/huffman_tree.o $(OBJDIR)/test.o

all: $(EXE)

$(EXE): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(EXE) $(LDFLAGS)

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c -MMD -o $@ $<

$(OBJDIR)/test.o: $(TESTDIR)/test.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c -MMD -o $@ $<

include $(wildcard $(OBJDIR)/*.d)

$(OBJDIR):
	mkdir -p $(OBJDIR)

clean:
	rm -rf $(OBJDIR) $(EXE)

test: $(EXETEST)

$(EXETEST): $(TESTOBJECTS)
	$(CXX) $(TESTOBJECTS) -o $(EXETEST) $(LDFLAGS)

.PHONY: clean all test