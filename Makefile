CXX=g++
CXX_LANG_FLAGS=-std=c++0x
CXX_WARN_FLAGS=-Wall

SRC_DIR = src

TARGET_DIR = ./

SRC_INCLUDE = include
INCLUDE = -I/${SRC_INCLUDE} -I/usr/include/
LIBDIR  = -L/usr/lib/
LIBRARIES = -lX11 -lXi -lXmu -lglut -lGL -lGLU -lm

CXXFLAGS= $(CXX_LANG_FLAGS) $(CXX_WARN_FLAGS) $(INCLUDE)

TARGET = ./car

all: $(TARGET)
	$(TARGET)

%.o: %.cpp
	$(CXX) $(CXX_FLAGS) -c $< $(LIBRARIES) -o $@ $(LIBDIR)

$(TARGET): $(SRC_DIR)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(LIBDIR) $(LIBRARIES) $^ \
	$(SRC_DIR)/*.cpp

.PHONY: clean
clean:
	rm -rf *~ $(SRC_DIR)/*.o $(TARGET)