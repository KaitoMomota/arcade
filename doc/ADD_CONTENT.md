# Add new game in Arcade

## Makefile management
1. Add the name of your game in the *GAME_LIST* macro of the root Makefile
2. Copy the game_template directory (located in the games directory) and
rename with exactly the same name as above.
3. Open the Makefile in that new directory and change the NAME macro to
 "arcade\_[YOUR\_GAME\_NAME]\_.so"
4. Implement your game as said in *Implementation* and add sources to
LOCAL_SRC macro

## Implementation
1. Create a class inheriting from AGameModule
2. Implement all non already-implemented methods of that abstract
3. Good luck !

# Add new graphical library in Arcade

## Makefile management
1. Add the name of your lib in the *DISPLAY_LIST* macro of the root Makefile
2. Copy the display_template directory (located in the graphicals directory) and
rename with exactly the same name as above.
3. Open the Makefile in that new directory and change the NAME macro to
 "arcade\_[YOUR\_LIB\_NAME]\_.so"
4. Implement your library as said in *Implementation* and add sources to
LOCAL_SRC macro

## Implementation
1. Create a class inheriting from ADisplayModule
2. Implement all non already-implemented methods of that abstract
3. Good luck !
