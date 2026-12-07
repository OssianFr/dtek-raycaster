# dtek-raycaster

A pseudo-3D DOOM/Wolfenstein inspired game that runs with the help of a raycasting algorithm on the DTEK-V board, made for the course IS1500 at KTH. Made by Ossian Franzén and Frans Nygren. Some files are reused from Lab 3 in the course.

# Rules and winning conditions

The objective of the game is to navigate and escape from a maze while running from an enemy that is constantly chasing you. The enemy cannot be killed but can be stunned a short time if shot by the player. While stunned it cannot attack or move. If the enemy catches the player and manages to perform an attack, the player dies and have to restart from the beginning. The enemy can only attack when it is close to the player. The exit is marked by a green tile. Walk through the tile to win. There is a shortcut near the player spawn that leads directly to the exit, which you can find if you walk straight forwards. The maze can also be completed without the shortcut, which makes for a more interesting challenge.

# Controls

The player moves by using the swiches on the board:

`sw 9: walk forwards`

`sw 8: walk backwards`

`sw 1: look left`

`sw 0: look right`

The actions are performed if the corresponding switch is turned on.

The player shoots using the `button`. Note that there is a cooldown before you can shoot again.

# Start game

The user can choose to start the game normally or to render a specific scenario and print corresponding data, which was used in the performance analysis. The scenarios are:

1. No visible enemies

2. Visible enemy far away

3. Visible enemy close up

The user can also choose to quit the program. The choice depends on what swiches are currently turned on.

`sw 7` means start game normally

`sw 4` means start scenario. If this is the case, `sw 3` and `sw 2` togheter produces the binary value for which scenario to pick, where `sw 3` represents the most significant bit and `sw 2` the least significant bit. The available values are 1, 2 or 3.

`None` of these switches, or if there are conflicting choices (like if start game and render scenario are both selected at the same time), means quit

The 7-segment displays will display the current choice. They will show:

`play` for starting the game normally

`scen x` for rendering a scenario (where x is a number between 1 and 3)

`quit` for quitting the program

To comfirm the choice, press the button.

# Build

To build the program, navigate to the build directory. You can then choose between heavy or no compiler optimizations.

For heavy optimizations, use `make clean && make` or explicitly `make clean && make OPT=-O3`

For no optimizations, use `make clean && make OPT=-O0`

The game is then run from `main.bin`
