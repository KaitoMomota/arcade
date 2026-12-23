ROOT	:= $(shell 'pwd')

GAME_LIST	:= minesweeper invaders
DISPLAY_LIST	:= sdl2 ncurses allegro5

CORE_DIR	:= core
LIB_DIR		:= lib
GAME_DIR	:= games
DISPLAY_DIR	:= graphics

SHARED_SRC	:= $(ROOT)/shared/src/

GAME_SRC	:= api/Plugin.cpp render_obj/Objects.cpp\
 render_obj/Transform.cpp
GAME_INCLUDES	:= api/ event/ render_obj/

GAME_SRC	:= $(addprefix $(SHARED_SRC), $(GAME_SRC))
GAME_INCLUDES	:= $(addprefix $(SHARED_SRC), $(GAME_INCLUDES))
GAME_INCLUDES	:= $(addprefix -I , $(GAME_INCLUDES))

DISPLAY_SRC		:= api/Plugin.cpp\
 render_obj/Objects.cpp render_obj/Transform.cpp\
 api/ADisplayModule.cpp
DISPLAY_INCLUDES	:= api/ event/ render_obj/

DISPLAY_SRC	:= $(addprefix $(SHARED_SRC), $(DISPLAY_SRC))
DISPLAY_INCLUDES	:= $(addprefix $(SHARED_SRC), $(DISPLAY_INCLUDES))
DISPLAY_INCLUDES	:= $(addprefix -I , $(DISPLAY_INCLUDES))

CORE_SRC		:= api/Plugin.cpp event/EventManager.cpp\
 render_obj/Objects.cpp render_obj/Transform.cpp api/GUI.cpp
CORE_INCLUDES	:= api/ event/ render_obj/

CORE_SRC	:= $(addprefix $(SHARED_SRC), $(CORE_SRC))
CORE_INCLUDES	:= $(addprefix $(SHARED_SRC), $(CORE_INCLUDES))
CORE_INCLUDES	:= $(addprefix -I , $(CORE_INCLUDES))

all: core games graphicals

core: arcade
games: $(GAME_LIST)
graphicals: $(DISPLAY_LIST)

$(GAME_LIST):
	@mkdir -p $(ROOT)/$(LIB_DIR)
	SRC="$(GAME_SRC)" INCLUDES="$(GAME_INCLUDES)" \
	$(MAKE) -C $(GAME_DIR)/$@/ arcade_$@.so
	$(RM) $(LIB_DIR)/arcade_$@.so
	ln -s $(ROOT)/$(GAME_DIR)/$@/arcade_$@.so $(LIB_DIR)/arcade_$@.so

arcade:
	SRC="$(CORE_SRC)" INCLUDES="$(CORE_INCLUDES)" \
	$(MAKE) -C $(CORE_DIR)/ $@
	$(RM) $@
	ln -s $(ROOT)/$(CORE_DIR)/$@ $@

$(DISPLAY_LIST):
	@mkdir -p $(ROOT)/$(LIB_DIR)
	SRC="$(DISPLAY_SRC)" INCLUDES="$(DISPLAY_INCLUDES)" \
	$(MAKE) -C $(DISPLAY_DIR)/$@/ arcade_$@.so
	$(RM) $(LIB_DIR)/arcade_$@.so
	ln -s $(ROOT)/$(DISPLAY_DIR)/$@/arcade_$@.so $(LIB_DIR)/arcade_$@.so

clean:
	find . -name "*.o" -exec $(RM) {} \;
	find . -name "*.d" -exec $(RM) {} \;
fclean:
	$(MAKE) -C $(CORE_DIR) fclean
	$(subst *, , $(addprefix $(MAKE)*-C*$(GAME_DIR)/,\
		$(addsuffix *fclean;, $(GAME_LIST))))
	$(subst *, , $(addprefix $(MAKE)*-C*$(DISPLAY_DIR)/,\
		$(addsuffix *fclean;, $(DISPLAY_LIST))))
	$(RM) arcade
	$(RM) $(GAME_LIST)
	$(RM) $(DISPLAY_LIST)
clear: clean fclean

re: clear
	$(MAKE) all -j

valgrind: clear
	CFLAGS="-g3" $(MAKE) all

libasan: clear
	CFLAGS="-g3 -fsanitize=address" $(MAKE) all

alias:
	@git config --local alias.poulet "pull --rebase" --replace-all
	@echo "git poulet is your friend :)"

.PHONY: core games graphicals $(GAME_LIST) $(DISPLAY_LIST) clear arcade re valgrind\
 alias
