#CC = gcc
#CFLAGS = -Wall -Wextra -O2
#LIBS = -lgpiod -lpthread
#TARGET = cli
#SRC = src/main.c src/cli.c src/gpio.c src/bg_thread.c src/command.c
#
#all: $(TARGET)
#
#$(TARGET): $(SRC)
#	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LIBS)
#
#run: $(TARGET)
#	./$(TARGET)
#
#clean:
#	rm -f $(TARGET)


CC = gcc
CFLAGS = -Wall -Wextra -O2
LIBS = -lgpiod -lpthread

TARGET = cli
SRC = src/main.c src/cli.c src/gpio.c src/bg_thread.c src/command.c
OBJ = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ) $(LIBS)

# Правило для компиляции каждого .c в .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(OBJ)


