LOCAL_SRC_FILE := src.mk
NAME	:= arcade

-include	$(LOCAL_SRC_FILE)

LOCAL_SRC	:= $(addprefix src/, $(LOCAL_SRC))

SRC	+= $(LOCAL_SRC)
OBJ	:= $(SRC:.cpp=.o)

CC	:= g++
CFLAGS	+= -fPIC -std=c++20 -Wall -Wextra -g3
CPPFLAGS	:= -I .
LDFLAGS	:=
CPPFLAGS	+= $(INCLUDES)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^

%.o:	%.cpp
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

fclean:
	$(RM) $(NAME)

.PHONY: fclean
