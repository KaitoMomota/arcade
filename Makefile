ROOT	:= $(shell 'pwd')

GAME_LIST	:= minesweeper
DISPLAY_LIST	:= sdl2 ncurses vulkan

CORE_DIR	:= core
LIB_DIR		:= lib
GAME_DIR	:= games
DISPLAY_DIR	:= graphics

all: core games graphicals

core: arcade
games: $(GAME_LIST)
graphicals: $(DISPLAY_LIST)

$(GAME_LIST):
	$(MAKE) -C $(GAME_DIR)/$@/ arcade_$@.so
	$(RM) $(LIB_DIR)/arcade_$@.so
	ln -s $(ROOT)/$(GAME_DIR)/$@/arcade_$@.so $(LIB_DIR)/arcade_$@.so

arcade:
	$(MAKE) -C $(CORE_DIR)/ $@
	$(RM) $@
	ln -s $(ROOT)/$(CORE_DIR)/$@ $@

$(DISPLAY_LIST):
	$(MAKE) -C $(DISPLAY_DIR)/$@/ arcade_$@.so
	$(RM) $(LIB_DIR)/arcade_$@.so
	ln -s $(ROOT)/$(DISPLAY_DIR)/$@/arcade_$@.so $(LIB_DIR)/arcade_$@.so

.PHONY: core games graphicals $(GAME_LIST) $(DISPLAY_LIST)
