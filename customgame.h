#ifndef CUSTOMGAME_H
#define CUSTOMGAME_H

// Custom game mode: the player chooses the board size (3x3 up to 7x7)
// and how many X's or O's in a row are needed to win (3 up to the board size).
// Runs its own full flow (setup -> play -> replay / play again) and returns
// when the player chooses to go back to the main menu.
void playCustomGame();

#endif