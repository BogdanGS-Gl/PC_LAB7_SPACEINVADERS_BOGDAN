Project Members:
-Bogdan Glavan, FAF-261

Project Name: Space Invaders
Dependencies: None
Compiler preferred: MinGW GCC (because of the used <windows.h> library)

contributions: every requirement done by myself; logistical implementations,
such as hiding cursor and printing frames symmetrically, as well as replacing variable names uses throughout project after updates, done with help of AI.


implemented modules: 
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

implemented functions:
-draw screen & display score board(lives, score, level)
-draw & update projectiles
-draw player and enemies
-move enemies
-update player state(incl. invincibility)
-update enemy state
-update game state(after winning, levelling up, quitting)
-player controls
-randomized enemy fire
-progressive difficulty(incl. more enemies, faster enemy movement, higher score, 
more frequent enemy fire)
-defeat conditions(incl. enemy border & losing all 3 lives)


tests done:
context: X - completed and working || \ - not completed/partially working || X* - completed, with slight modifications.


X Hold fire and confirm the cooldown, projectile capacity, and safe slot reuse.
X Destroy enemies on the left and right edges and verify that the surviving formation controls turning.
X Check that enemies descend once per edge contact and cannot repeatedly descend while touching the edge.
X Test multiple bullets near one enemy and confirm correct removal and scoring.
X Hit the player with several bullets close together; verify the invulnerability interval.
\ Verify that enemy shots originate only from a living bottom-most enemy in a nonempty column. Explanation: bullets originate from any living enemy; not bottom-most.
\ Clear a wave with bullets still on screen; verify safe transition and no leftover bullets. Explanation: In some test cases, bullets carry over to future levels.
X* Play through all waves and restart under a memory checker; confirm the enemy array and bullet pools are freed with no leaks. *there is no wave limit.
X Test both defeat conditions, final victory, pause during invulnerability, and a complete restart.

github repo: https://github.com/BogdanGS-Gl/PC_LAB7_SPACEINVADERS_BOGDAN/tree/main

note:
-Github repo does not contain any meaningful project updates. 
I made the project in 3 days. Updates from day to day include:
1. Setting up screen and player presentation, player controls, bullets and frame updating
2. Creating enemy struct and completing enemy movement.
3. Making it possible for enemies to shoot, invincibility, win/lose conditions, scorekeeping, difficulty progression
and finishing touches to custom variables.
