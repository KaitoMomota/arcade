NAME	:= arcade_sdl2.so
LOCAL_SRC_FILE := src.mk

-include	$(LOCAL_SRC_FILE)

LOCAL_SRC	:= $(addprefix src/, $(LOCAL_SRC))

SRC	+= $(LOCAL_SRC)
OBJ	:= $(SRC:.cpp=.o)

CC	:= g++
CFLAGS	+= -fPIC -std=c++20 -Wall -Wextra
CPPFLAGS	+= -MMD -I .
LDFLAGS	+= -lSDL2 -lSDL2_image -lSDL2_ttf
CPPFLAGS	+= $(INCLUDES)

$(NAME): $(OBJ)
	$(CC) -shared $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o:	%.cpp
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

fclean:
	$(RM) $(NAME)

-include $(OBJ:.o=.d)

.PHONY: fclean
