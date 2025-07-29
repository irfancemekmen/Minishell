# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/10/16 14:12:43 by iekmen            #+#    #+#              #
#    Updated: 2025/07/25 16:36:06 by iekmen           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libft.a
CC = cc
CFLAGS = -Wall -Wextra -Werror
OBJ_DIR = ../build/libft/

SRC = ft_atoi.c	\
ft_bzero.c		\
ft_isalnum.c	\
ft_isalpha.c	\
ft_isascii.c	\
ft_isdigit.c	\
ft_isprint.c	\
ft_memchr.c		\
ft_memcmp.c		\
ft_memmove.c	\
ft_memcpy.c		\
ft_memset.c		\
ft_strrchr.c	\
ft_itoa.c		\
ft_strchr.c		\
ft_strlcpy.c	\
ft_putchar_fd.c	\
ft_putstr_fd.c	\
ft_putendl_fd.c	\
ft_strdup.c		\
ft_calloc.c		\
ft_putnbr_fd.c	\
ft_strlen.c		\
ft_strncmp.c	\
ft_strtrim.c	\
ft_strnstr.c	\
ft_substr.c		\
ft_strjoin.c 	\
ft_split.c		\
ft_tolower.c	\
ft_toupper.c	\
ft_strlcat.c	\
ft_striteri.c	\
ft_strmapi.c

OBJ = $(addprefix $(OBJ_DIR), $(SRC:.c=.o))

all:	$(NAME)

$(NAME):	$(OBJ)
	@ar rcs $(NAME) $(OBJ)

$(OBJ_DIR)%.o: %.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -rf $(OBJ)

fclean:	clean
	@rm -rf $(NAME)

re:	fclean $(NAME)

.PHONY:	all clean fclean re
