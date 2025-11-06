CC = g++
CFLAGS = -g -I. -Wall
TARGET = lab10
SRCS = AsterCoker_Lab10.cpp
OBJS = $(SRCS:.cpp=.o)
all = $(TARGET)
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)
	rm $(OBJS)
%.o: %.cpp
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	rm -f $(TARGET) $(OBJS)
