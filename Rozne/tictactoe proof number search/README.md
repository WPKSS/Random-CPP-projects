tic tac toe solver but with proof number search instead of min max algorithm

Game engine is able to:

    generate all possible moves
    Evaluate the game - is game over? Who won the game?
    Solve the given NMK game state: assuming both players play optimally, who will win the current game?

The program supports 3 commands:

GEN_ALL_POS_MOV N M K ActivePlayer - genarates all possible moves with their number

GEN_ALL_POS_MOV_CUT_IF_GAME_OVER N M K ActivePlayer - genarates all possible moves with their number. If one od the moves is winning or ending a game, only the first mobe is generated

SOLVE_GAME_STATE N M K ActivePlayer - solve the game giving one response: FIRST_PLAYER_WINS, SECOND_PLAYER_WINS, BOTH_PLAYERS_TIE.