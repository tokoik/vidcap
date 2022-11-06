OBJECTS	= $(patsubst %.cpp,%.o,$(SOURCES))
CXXFLAGS	= --std=c++17 -pthread -g -Wall \
	`pkg-config opencv4 --cflags`
LDLIBS	= `pkg-config opencv4 --libs`

.PHONY: clean
vidcap:	vidcap.cpp
clean:
	-$(RM) $(TARGET) *.o lib/*.o *~ .*~ *.bak a.out core
