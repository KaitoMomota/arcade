NAME	:= arcade_ncurses.so

LOCAL_SRC	:= NCursesDisplayModule.cpp NCursesCache.cpp\
 KeyEventManager.cpp
LOCAL_SRC	:= $(addprefix src/, $(LOCAL_SRC))

SRC	+= $(LOCAL_SRC)
OBJ	:= $(SRC:.cpp=.o)

CC	:= g++
CFLAGS	+= -fPIC -std=c++20 -Wall -Wextra
CPPFLAGS	+= -MMD -I .
LDFLAGS	+= -lncursesw
CPPFLAGS	+= $(INCLUDES)

$(NAME): $(OBJ)
	$(CC) -shared $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o:	%.cpp
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

fclean:
	$(RM) $(NAME)

-include $(OBJ:.o=.d)

.PHONY: fclean
