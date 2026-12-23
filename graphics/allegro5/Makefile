NAME	:= arcade_allegro5.so
LOCAL_SRC_FILE := src.mk

-include	$(LOCAL_SRC_FILE)

LOCAL_SRC	:= $(addprefix src/, $(LOCAL_SRC))

SRC	+= $(LOCAL_SRC)
OBJ	:= $(SRC:.cpp=.o)

CC	:= g++
CFLAGS	+= -fPIC -std=c++20 -Wall -Wextra
CPPFLAGS	+= -MMD -I .
LDFLAGS	+= -lallegro_image -lallegro_main -lallegro_font -lallegro -lallegro_primitives -lallegro_ttf
CPPFLAGS	+= $(INCLUDES)

$(NAME): $(OBJ)
	$(CC) -shared $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o:	%.cpp
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

fclean:
	$(RM) $(NAME)

-include $(OBJ:.o=.d)

.PHONY: fclean
