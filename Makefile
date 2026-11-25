NAME=codexion
DEBUG=test
SRC_DIR= src
SRC_FILES= main.c parsing.c time.c utils.c coder.c shared.c dongles.c priority_queue.c init.c coder_utils.c
INCLUDE_DIR=include
SRC= $(SRC_FILES:%=$(SRC_DIR)/%)

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread -I$(INCLUDE_DIR) #-fsanitize=thread

OBJ_DIR = obj
OBJ = $(SRC_FILES:%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

debug: $(DEBUG)

$(DEBUG): $(SRC)
	$(CC) -g $(CFLAGS) $^ -o $(DEBUG)
