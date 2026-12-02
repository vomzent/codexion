NAME=codexion
# DEBUG=test
# SANITIZED_NAME=sanidexion
SRC_DIR= src
SRC_FILES= main.c parsing.c time.c utils.c coder.c shared.c dongles.c priority_queue.c init.c coder_utils.c
INCLUDE_DIR=include
SRC= $(SRC_FILES:%=$(SRC_DIR)/%)

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread -I$(INCLUDE_DIR) 
# SANITIZED = -fsanitize=thread

OBJ_DIR = obj
OBJ = $(SRC_FILES:%.c=$(OBJ_DIR)/%.o)

all: $(NAME)
$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $^ -o $(NAME)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@
$(OBJ_DIR):
	mkdir $@

clean:
	rm -rf $(OBJ_DIR)
fclean: clean
	rm -f $(NAME)
re: fclean all

# debug: $(DEBUG)
# $(DEBUG): $(SRC)
# 	$(CC) -g $(CFLAGS) $^ -o $(DEBUG)
#
# sanitized: $(SANITIZED_NAME)
# $(SANITIZED_NAME): $(SRC)
# 	$(CC) -g $(CFLAGS) $(SANITIZED) $^ -o $(SANITIZED_NAME)
.PHONY: all clean fclean re
