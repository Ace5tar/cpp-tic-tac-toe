
/*
Belle Biery
9/23/25
Tic-Tac-Toe emulator for two players
https://www.w3schools.com/cpp/cpp_ref_cstring.asp
*/

#include <iostream>
#include <cstring>

using namespace std;

void prtBoard(char ** boardState);
void resetBoard(char** board);
char* getPos(char** board);
void takeTurn(char** board, char curTurn, int* scores);
char checkState(char** board);


int main() {

	// double pointer representing the board
	char** board = new char*[3];
	// scores - index 0 is X and index 1 is O
	int* scores = new int[2];
	// set scores to 0
	scores[0] = 0;
	scores[1] = 0;
	// whether or not we chose to play again
	char playing = 'y';
	// while we choose to play
	while (playing == 'y') {
		// reset board to empty state
		resetBoard(board);
		// print the board status
		prtBoard(board);
		cout << "X, you may begin!" << endl;
		// Begin recursive function with X
		takeTurn(board, 'X', scores);
		// Print current score
		cout << "Current score is" << endl;
		cout << "X: " << scores[0] << " - O: " << scores[1] << endl; 
		// Ask to play again
		cout << "Play again? (y/n)" << endl;
		cin >> playing;
	}
	// delete heap memory
	for(int i = 0; i < 3; ++i) {
		delete[] board[i];
	
	}
	delete[] board;
	delete[] scores;
	return 0;

}

// prints out double pointer with letters and numbers on side and top
void prtBoard(char** boardState) {
	char boardStr[17];
	// the first line
	const char* firstLine = "123\n";
	// char pointer with abc each followed by null terminator 
	const char* abc = "a\0b\0c";
	// must initialize boardStr with at least one non-null char for strcat to work
	boardStr[0] = ' ';	
	boardStr[1] = '\0';
	// append the first line
	strcat(boardStr, firstLine);

	// for each line
	for(int i = 0; i < 3; ++i) {
		// append a, b, or c
		strcat(boardStr, abc + (2 * i));
		// append the board state of that line
		strcat(boardStr, boardState[i]);
		// create a new line
		strcat(boardStr, "\n");
	}
	// print out boad state
	cout << endl << boardStr << endl;

}

// Resets the board to blank
void resetBoard(char** board) {

	for(int i = 0; i < 3; ++i){
		// each line is 4 char long
		board[i] = new char[4];	
		for(int j = 0; j < 3; ++j){
			// Set first 3 char to ' ' individually
			board[i][j] = ' ';
		}
		// Set the last char to null terminator
		board[i][3] = '\0';
	}
}

// Gets user inputs and returns a pointer to the specified grid position 
char* getPos(char** board) {
	
	// input variable
	char index[3];

	// index of the position
	int xpos;
	int ypos;
	
	cout << "Please choose a position." << endl;
	cin >> index;

	// switch block for the x position
	switch (index[0]) {

		case 'a':
			xpos = 0;
			break;
		case 'b':
			xpos = 1;
			break;
		case 'c':
			xpos = 2;
			break;
	}

	// switch block for the y position
	switch (index[1]) {
	
		case '1':
			ypos = 0;
			break;
		case '2':
			ypos = 1;
			break;
		case '3':
			ypos = 2;
			break;

	}

	// return a pointer to the correct x position
	return &board[xpos][ypos];

}	
	
void takeTurn(char** board, char curTurn, int* scores) {
	// have player choose a position
	char* pos = getPos(board);
	// if the position is taken, return and run func again
	if (*pos != ' ') {
		cout << "That position is invalid!" << endl;
		takeTurn(board, curTurn, scores);
		return;
	}
	// set the position to whos turn it is 
	*pos = curTurn;
	
	// Print the board
	prtBoard(board);

	// check if there are any winners or if it is a tie
	switch (checkState(board)) {
	
		case 'X':
			cout << "X wins!" << endl;
			scores[0] += 1;
			return;
		case 'O':
			cout << "O wins!" << endl;
			scores[1] += 1; 
			return;
		case 'T':
			cout << "It's a tie!" << endl;
			return;
	}

	// run func again with other player as curTurn
	if (curTurn == 'X') { 
		cout << "It is now O's turn to play!" << endl;
		takeTurn(board, 'O', scores); 
	}
	else { 
		cout << "It is now X's turn to play!" << endl;
		takeTurn(board, 'X', scores); 
	}

}

// Checks the board to see if the game has ended, and if so who has wone
char checkState(char** board) {
	
	char temp[4];
	temp[4] = '\0';

	//Check for horizontal wins
	for(int i = 0; i < 3; ++i) {
	
		if(strcmp(board[i], "XXX") == 0) {return 'X';}
		if(strcmp(board[i], "OOO") == 0) {return 'O';}
	
	}

	//Check for Vertical wins
	for(int i = 0; i < 3; ++i) {
	
		temp[0] = board[0][i];
		temp[1] = board[1][i];
		temp[2] = board[2][i];

		if(strcmp(temp, "XXX") == 0) {return 'X';}
		if(strcmp(temp, "OOO") == 0) {return 'O';}
	}

	//Check for diagonal wins
	
		temp[0] = board[0][0];
		temp[1] = board[1][1];
		temp[2] = board[2][2];

		if(strcmp(temp, "XXX") == 0) {return 'X';}
		if(strcmp(temp, "OOO") == 0) {return 'O';}

		temp[0] = board[0][2];
		temp[1] = board[1][1];
		temp[2] = board[2][0];

		if(strcmp(temp, "XXX") == 0) {return 'X';}
		if(strcmp(temp, "OOO") == 0) {return 'O';}
	
	//Check for tie
	for (int i = 0; i < 3; ++i){
		for(int j = 0; j < 3; ++j) {
			if (board[i][j] == ' ') {return ' ';}
		}
	}

	return 'T';

}

