NAME	:= arcade_allegro5.so

LOCAL_SRC	:=
LOCAL_SRC	:= $(addprefix src/, $(LOCAL_SRC))

SRC	+= $(LOCAL_SRC)
OBJ	:= $(SRC:.cpp=.o)

CC	:= g++
CFLAGS	+= -fPIC -std=c++20 -Wall -Wextras -lallegro
CPPFLAGS	:= -I .
LDFLAGS	:=
CPPFLAGS	+= $(INCLUDES)

$(NAME): $(OBJ)
	$(CC) -shared $(CFLAGS) $(LDFLAGS) -o $@ $^

%.o:	%.cpp
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

fclean:
	$(RM) $(NAME)

.PHONY: fclean
