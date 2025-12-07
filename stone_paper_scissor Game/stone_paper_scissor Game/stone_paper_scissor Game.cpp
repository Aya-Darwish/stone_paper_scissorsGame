#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;

// enums for help user to choice, and for help winner to be defined: 
enum enChoices {stone = 1, paper = 2, scissors = 3};
enum enWinner {user = 1, computer = 2, draw = 3};

//struct for each round: 
struct stRoundInfo {
	short round_number = 0;
	enChoices user_choice;
	enChoices computer_choice;
	enWinner winner;
	string winner_name;
};

// struct for all the gama rounds information: 
struct stGameResult{
	short rounds_number = 0;
	short user_won_times = 0;
	short computer_won_times = 0;
	short draw_times = 0;
	enWinner Game_winner;
	string Winner_name = "";
};


// ask user about the rounds number you want to play: 
int HowManyRoundsYouWantToPlay() {
	int rounds_number = 0;
	
	while (rounds_number < 1 || rounds_number > 10) {
		cout << "How many rounds you want to play: " << endl;
		cin >> rounds_number;
	}
	return rounds_number;
}

// create a random number to help computer choice: 
int CreateRandomNumber(int from, int to) {
	return rand() % (to - from + 1) + from;
}

// get the user choice according to the enum above: 
enChoices GetTheUserChoicesNumber() {
	short choices = 0;
	while (choices < 1 || choices > 3) {
		cout << "Please enter you choice: [1]stone, [2]paper, [3]scissors: ";
		cin >> choices;
	}
	
	return (enChoices)choices;
}

// get computer choice by using random number:
enChoices GetComputerRandomChocies(int from, int to) {
	return (enChoices)CreateRandomNumber(from, to);
}


// when the players choice their choices are enum and want to turn it into strings by this function: 
string turnChoicesIntoName(enChoices choice) {
	string arrGameChoice[3] = { "stone", "paper", "scissors" };
	return arrGameChoice[choice - 1];
}

// each round has a winner but who is he: 
enWinner WhoWonTheRound(stRoundInfo RoundInfo) {
	if (RoundInfo.user_choice == RoundInfo.computer_choice) return enWinner::draw;
	if ((RoundInfo.user_choice == stone && RoundInfo.computer_choice == scissors) ||
		(RoundInfo.user_choice == paper && RoundInfo.computer_choice == stone) ||
		(RoundInfo.user_choice == scissors && RoundInfo.computer_choice == paper))
		return enWinner::user;
	else
		return enWinner::computer;
}

// the final winner of the game: 
enWinner WhoWonTheGame(short Player1WinTimes, short ComputerWinTimes)
{
	if (Player1WinTimes > ComputerWinTimes) return enWinner::user;
	else if (ComputerWinTimes > Player1WinTimes) return enWinner::computer;
	else return enWinner::draw;
}

// winner is a enum, but what is his name: 
string WinnerName(enWinner winner) {
	string arrWinnerName[3] = { "user", "computer", "draw" };
	return arrWinnerName[winner - 1];
}

// get gamee final results:  
stGameResult TheFinalResult( int rounds_number, int computer_won_times, int user_won_times, int draw_times) {
	stGameResult game_result;
	game_result.rounds_number = rounds_number;
	game_result.user_won_times = user_won_times;
	game_result.computer_won_times = computer_won_times;
	game_result.draw_times = draw_times;
	game_result.Game_winner = WhoWonTheGame(user_won_times, computer_won_times);
	game_result.Winner_name = WinnerName(game_result.Game_winner);
	
	return game_result;
}

// set colors to each winner, to set it on screen when the winner is.... : 
void SetWinnerScreenColor(enWinner winner) {
	if (winner == enWinner::user) {
		system("color 2F");
	}
	else if (winner == enWinner::computer) {
		system("color 4F");
	}
	else {
		system("color 6F");
	}
}
// print round info result information, it is for each rounds:
void PrintRoundResult(stRoundInfo roundInfo) {
	
	cout << "\n--------------- Round [" << roundInfo.round_number << "]---------------" << endl;
	cout << "player choices: " << turnChoicesIntoName(roundInfo.user_choice) << endl;
	cout << "computer choices: " << turnChoicesIntoName(roundInfo.computer_choice) << endl;
	cout << "round winner: " << roundInfo.winner_name << endl;
	cout << "------------------------------" << endl;
	
	SetWinnerScreenColor(roundInfo.winner);
}

// start for loop foreachc round, and run some functions inside is: 
stGameResult StartTheGame(int rounds_number) {
	stRoundInfo round_info;
	short user_won_times = 0, computer_won_times = 0, draw_times = 0;

	for (int round = 1; round <= rounds_number; round++) {
		cout << "\nRound [" << round << "] begins:\n";
		round_info.round_number = round;
		round_info.user_choice = GetTheUserChoicesNumber();
		round_info.computer_choice = GetComputerRandomChocies(1, 3);
		round_info.winner = WhoWonTheRound(round_info);
		round_info.winner_name = WinnerName(round_info.winner);

		if (round_info.winner == enWinner::user) {
			user_won_times++;
		}
		else if (round_info.winner == enWinner::computer) {
			computer_won_times++;
		}
		else {
			draw_times++;
			}
		PrintRoundResult(round_info);
		
	}
	return TheFinalResult(rounds_number, computer_won_times, user_won_times, draw_times);
}

// just show game over screen, why? because you perhaps want to improve it later: 
void ShowGameOverScreen() {
	cout << "---------------------------------------------" << endl;
	cout << "++ Game Over ++" << endl;
	cout << "---------------------------------------------" << endl;
}

// show game final results inforamtion, it is for all the game: 
void ShowFinalGameResult(stGameResult game_result) {
	cout << "Game Rounds: " << game_result.rounds_number << endl;
	cout << "Player won times: " << game_result.user_won_times << endl;
	cout << "Computer won times: " << game_result.computer_won_times << endl;
	cout << "draw times: " << game_result.draw_times << endl;
	cout << "Final winner: " << game_result.Winner_name << endl;

	SetWinnerScreenColor(game_result.Game_winner);
}

// want to play more times, this prosedure will help you to that forever until you say not: 
void RePlaying() {
	char play_again = 'Y';

	do {
		stGameResult GameResult = StartTheGame(HowManyRoundsYouWantToPlay());
		ShowGameOverScreen();
		ShowFinalGameResult(GameResult);
		cout << "Do you want to play again Y/ N: ";
		cin >> play_again;


	} while (play_again == 'y' || play_again == 'Y');
}


int main() {
	srand((int)time(NULL));
	RePlaying();
}