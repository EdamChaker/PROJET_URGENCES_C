CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = urgences

SRCS = main.c structures.c affichage.c admission.c gestion_files.c consultation.c statistiques.c fichier.c
OBJS = $(SRCS:.c=.o)
HEADERS = structures.h affichage.h admission.h gestion_files.h consultation.h statistiques.h fichier.h urgences.h

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe

.PHONY: all run clean
