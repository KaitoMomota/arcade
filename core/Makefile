
NAME	:= arcade

LOCAL_SRC	:=
LOCAL_SRC	:= $(addprefix src/, $(LOCAL_SRC))

SRC	+= $(LOCAL_SRC)
OBJ	:= $(SRC:.cpp=.o)

CC	:= g++
CFLAGS	:= -std=c++20 -Wall -Wextra
CPPFLAGS	:= -I .
LDFLAGS	:=
CPPFLAGS	+= $(INCLUDES)

%.cpp:	%.o
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<
