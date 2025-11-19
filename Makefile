# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: epetrill <epetrill@learner.42.tech>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/06 13:37:32 by etienne.pet       #+#    #+#              #
#    Updated: 2025/11/19 11:05:28 by epetrill         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

RM		=	rm -rf

CFLAGS	=	-Wall -Wextra -Werror -I./

CC		=	gcc

NAME	=	libftprintf.a

SRCS	=	./ft_printf.c 		./ft_printf_utils.c

OBJS	=	${SRCS:.c=.o}

$(NAME)	:	${OBJS}
			ar rcs ${NAME} ${OBJS}

all		:	${NAME}

%.o		:	%.c
			${CC} ${CFLAGS} -o $@ -c $<

clean	:
			${RM} ${OBJS} ${BOBJS}

fclean	:	clean
			${RM} ${NAME}

re		:	fclean all

.PHONY	:	clean all fclean re
