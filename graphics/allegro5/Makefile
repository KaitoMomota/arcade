NAME	:= arcade_allegro5.so
LOCAL_SRC_FILE := src.mk

-include	$(LOCAL_SRC_FILE)

LOCAL_SRC	:= $(addprefix src/, $(LOCAL_SRC))

SRC	+= $(LOCAL_SRC)
OBJ	:= $(SRC:.cpp=.o)

CC	:= g++
CFLAGS	+= -fPIC -std=c++20 -Wall -Wextra
CPPFLAGS	:= -I .
LDFLAGS	:= -lallegro_image -lallegro_main -lallegro_ttf -lallegro_font -lallegro_audio -lallegro -lallegro_primitives
CPPFLAGS	+= $(INCLUDES)

$(NAME): $(OBJ)
	$(CC) -shared $(CFLAGS) $(LDFLAGS) -o $@ $^

%.o:	%.cpp
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

fclean:
	$(RM) $(NAME)

.PHONY: fclean
