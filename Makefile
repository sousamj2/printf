#******************************************************************************#
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: marisous <marisous@student.42lisb...>      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/05 11:20:42 by marisous          #+#    #+#              #
#    Updated: 2026/12/19 17:03:46 by marisous         ###   ########.fr        #
#                                                                              #
#******************************************************************************#

DEBUG = 1
WALLOW = 0
SHELL := /bin/bash
NMEM	= 0


CC	= cc
CFLAGS	= -Wall -Wextra -Werror $(addprefix -I, $(INC_FOLDERS))
ifeq ($(WALLOW),1)
	CFLAGS	= -Wall -Wextra $(addprefix -I, $(INC_FOLDERS))
endif
ifeq ($(DEBUG),1)
	CFLAGS	+= -g -O0
endif

# MALLOC	= -Wl,--wrap=malloc,--wrap=free

# CFLAGS	+= $(MALLOC) -DCHECK_MEM_NUM=$(NMEM)

NAME	= libftprintf.a

INC_FOLDERS	= libft
SRC_FOLDER_1	= libft
SRC_FOLDER_2	= .

OBJ_FOLDER	= objs

PART_1	= 	strlen memset bzero toupper tolower \
		strnstr atoi calloc isdigit strlcpy \
		strdup putchar_fd putstr_fd strncmp

PART_2	= 	printf ubasetoa striter \
		number_handler number_handler_utils \
		string_handler variadic_handler

SRCS1	=	$(addsuffix .c, $(addprefix ft_, $(PART_1)))
SRCS2	=	$(addsuffix .c, $(addprefix ft_, $(PART_2)))
SRCS	=	$(addprefix $(SRC_FOLDER_1)/, $(SRCS1))	\
		$(addprefix $(SRC_FOLDER_2)/, $(SRCS2))
OBJS	= 	$(addprefix $(OBJ_FOLDER)/, 	$(SRCS1:.c=.o) \
						$(SRCS2:.c=.o))

all: $(NAME)

$(NAME): $(OBJS)
	@# r for insert/[r]eplace object files.
	@# c for [c]reating the file if it does not exist.
	@# s create the [s]ymbol index.
	ar rcs $(NAME) $(OBJS)

objs/%.o: $(SRC_FOLDER_1)/%.c
	@mkdir -p objs/
	$(CC) $(CFLAGS) -c $^ -o $@
objs/%.o: $(SRC_FOLDER_2)/%.c
	@mkdir -p objs/
	$(CC) $(CFLAGS) -c $^ -o $@

clean:
	rm -rf $(OBJ_FOLDER)

fclean: clean
	rm -f $(NAME)

re: fclean all

bonus: all

.PHONY: all clean fclean re bonus norm eclean test run

test:
	@echo NAME=$(NAME)
	@echo OBJS=$(OBJS)
	@echo SRCS=$(SRCS)

norm:
	norminette $(SRCS) libft/libft.h ft_printf.h | grep -v ": OK!" ; status=$${PIPESTATUS[0]} ; exit $$status
	@echo Norminette: all OK!

eclean:
	rm -fv compile_commands.json
	bear -- make
	$(MAKE) fclean

run: $(NAME)
	$(CC) $(CFLAGS) $^ -o run
	valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=1 --track-origins=yes -s ./run
	@# rm -f run

