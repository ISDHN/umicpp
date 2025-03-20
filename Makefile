CXX = icpx
LIB_FLAGS = -lhts -lz -lpthread -ltbb
CXX_FLAGS = 

DEBUG_FLAGS = -g -O0 -fno-omit-frame-pointer -fsanitize=address
RELEASE_FLAGS = -g -O3 -DNDEBUG -flto=auto

CPP_FILE = $(wildcard ./*.cpp)
OBJ_FILE = $(CPP_FILE:.cpp=.o)

FINAL = umicpp

all: release umicpp

release: CXX_FLAGS+=$(RELEASE_FLAGS)
release: umicpp

debug: CXX_FLAGS+=$(DEBUG_FLAGS)
debug: umicpp

umicpp: $(OBJ_FILE)
	$(CXX) $(CXX_FLAGS) -o $@ $^ $(LIB_FLAGS)

%.o: %.cpp
	@echo "+ CXX" $<
	@$(CXX) $(CXX_FLAGS) -c $< -o $@

clean:
	rm -f *.o $(FINAL)