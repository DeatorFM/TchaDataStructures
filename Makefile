CXX = cl
SHELL = cmd.exe

# path #
SRC_PATH = tests
BIN_PATH = bin

# exe #
BIN_NAME = runtest.exe
TARGET = $(BIN_PATH)/$(BIN_NAME)

# flags #
COMPILE_FLAGS = /nologo /std:c++23preview /EHsc /utf-8
DEF_FLAGS = /DHORIZONTAL_HEADER /DVERTICAL_HEADER /DNDEBUG
LINK_FLAGS = /nologo
INCLUDES = /I include

# lists #
SOURCES = tests/tests.cpp
HEADERS = $(wildcard include/*.hpp)

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	@if not exist $(BIN_PATH) mkdir $(BIN_PATH)
	$(CXX) $(COMPILE_FLAGS) $(DEF_FLAGS) $(INCLUDES) $(SOURCES) /Fo:$(BIN_PATH)/ /Fe:$(BIN_PATH)/$(BIN_NAME)

test: $(TARGET)
	$(BIN_PATH)\$(BIN_NAME)

clean:
	@if exist $(BIN_PATH) rmdir /s /q $(BIN_PATH)