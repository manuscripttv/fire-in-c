# fire in c

lets build DOOM fire in c

## plan

- use ncurses and game loop
- keep one heat for every screen cell
- heat the bottom row and then draw it
- each cell copies the one below, cooled
- add wind, color and the space key

## steps

- get basic ncurses template up
- open and close screen done
- loop until q
- grid of heats
    - getmaxyx is a macro. it fills height then width
    - calloc gives width X height bytes
- draw function
- heat rises
    - top row first, so each row reads the old row below it
    - nothing cools yet, so a solid wall climbs up
- cool as it rises
- lets turn on colors
- colors by heat
- space puts the fire out
