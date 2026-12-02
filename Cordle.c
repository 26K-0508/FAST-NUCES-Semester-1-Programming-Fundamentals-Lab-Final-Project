#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>
#include <ctype.h>

#define GREEN  "\033[1;30;42m"
#define YELLOW "\033[1;30;43m"
#define GREY   "\033[1;37;100m"
#define RESET  "\033[0m"

#define NORMAL_DIFF 1
#define HARD_DIFF 2
#define EXTREME_DIFF 3
#define NORMAL_TRIES 6
#define HARD_TRIES 4
#define EXTREME_TRIES 4

//Function to choose difficulty
int diffchoice(int *diff){
	int tries, c;

	printf("\n========================================\n");
	printf("\tChoose your difficulty!\n%d\t-\tNormal\n%d\t-\tHard\n%d\t-\tExtreme\n", NORMAL_DIFF, HARD_DIFF, EXTREME_DIFF);
	printf("========================================\n\n");
	printf("Choice: ");

	//check for input and clear text input buffer
	if(scanf("%d", diff) != 1){
		*diff = 0;
	}
	do{
		c=getchar();
	}while(c != '\n' && c != EOF);

	//Choose Maximum number of tries based on difficulty choice
	switch(*diff){
		case NORMAL_DIFF:
			tries = NORMAL_TRIES;
			break;
		case HARD_DIFF:
			tries = HARD_TRIES;
			break;
		case EXTREME_DIFF:
			tries = EXTREME_TRIES;
			break;
		default:
			printf("Invalid choice. Defaulting to Normal mode.\n");
			*diff = NORMAL_DIFF;
			tries = NORMAL_TRIES;
	}
	return tries;
}

//Function to Enter guess
char *guessinput(char *guess, char valid[][6], int count){
	char input[32];
	bool val;

	//Loop for valid input
	do{
		val = true;
		printf("\nEnter guess: ");
		if(scanf("%31s", input) != 1){
			exit(1);
		}

		//Check for valid length
		if(strlen(input) != 5){
			printf("Please enter exactly 5 letters.\n");
			val = false;
		}else{
			//Default the guess to lowercase
			for(int i=0; i<5; i++){
				guess[i] = tolower((unsigned char)input[i]);
			}
			guess[5] = '\0';

			//Check that the guess is a valid word
			val = false;
			for(int i=0; i<count; i++){
				if(strcmp(guess, valid[i])==0){
					val = true;
					break;
				}
			}
			if(!val){
				printf("Not in word list. Try again.\n");
			}
		}
	}while(!val);

	return guess;
}

//Function to find misplaced letters (where applicable)
void findmisplaced(const char *guess, const char *word, bool misplaced[5]){
	bool used[5];

	//Mark correct letters as used and exclude them from the misplaced check
	for(int i=0; i<5; i++){
		misplaced[i] = false;
		used[i] = (guess[i]==word[i]);
	}

	//Mark misplaced letters (each answer letter counts only once)
	for(int i=0; i<5; i++){
		if(guess[i]==word[i]) continue;
		for(int j=0; j<5; j++){
			if(!used[j] && guess[i]==word[j]){
				used[j] = true;
				misplaced[i] = true;
				break;
			}
		}
	}
}

//Function to print Guess results/letters as Wordle Blocks
void printletters(const char *guess, const char *word, int diff){
	bool misplaced[5] = {false};

	if(diff!=EXTREME_DIFF){
		findmisplaced(guess, word, misplaced);
	}

	for(int i=0; i<5; i++){
		const char *color;
		if(guess[i]==word[i]){
			color = GREEN;
		}else if(misplaced[i]){
			color = YELLOW;
		}else{
			color = GREY;
		}
		printf("%s %c %s ", color, toupper((unsigned char)guess[i]), RESET);
	}
	printf("\n\n");
}

//Function to print final message and stats
void finalmessage(int diff, int triesTaken, bool found, const char *word){
	const char *diffname;
	switch(diff){
		case NORMAL_DIFF:
			diffname = "Normal";
			break;
		case HARD_DIFF:
			diffname = "Hard";
			break;
		case EXTREME_DIFF:
			diffname = "Extreme";
			break;
		default:
			diffname = "Normal";
			break;
	}

	if(!found){
		printf("\n========================================\n");
		printf("\t\tGAME OVER!\n");
		printf("========================================\n");
	}

	printf("\n========================================\n");
	printf("\tThe word was: %s\n", word);
	printf("\n\tDifficulty: %s\n", diffname);
	printf("\tTries taken: %d\n", triesTaken);
	printf("\tResult: %s\n", found ? "Correct!" : "Incorrect");
	printf("\n\tThanks for playing!\n");
	printf("========================================\n");
}

int main(){
	system("");

	char words[1500][6], valid[8000][6], guess[6]; //Files have uneven numbers of words, so array lengths were rounded up
	int wordcount=0, validcount=0, diff, tries=0, maxtries;
	bool found=false;

	// Randomiser
	srand(time(NULL));

	FILE *wordfile = fopen("words.txt", "r");
	FILE *validfile = fopen("valid.txt", "r");
	// FILE pointer to read the file, fopen opens file, r is reading the file
	if (wordfile == NULL || validfile == NULL) {// If the file is not found
		printf("Error opening words.txt or valid.txt\n");
		return 1;
	}
	while (wordcount < 1500 && fscanf(wordfile, "%5s", words[wordcount]) == 1)
	{
		wordcount++;
	}
	while (validcount < 8000 && fscanf(validfile, "%5s", valid[validcount]) == 1)
	{
		validcount++;
	}
	// this function lets us print stuff into the array we made, 5 is the max length of the word, and count is the index of the array
		
	fclose(wordfile);
	fclose(validfile);
	if(wordcount == 0 || validcount == 0){
		printf("No words found in words.txt or valid.txt\n");
		return 1;
	}
	
	int choice = rand() % wordcount; //Chooses a random index

	printf("##################################################\n");
	printf("###    ####    ####    ####    #### #######     ##\n");
	printf("## ####### #### ### ### ### ### ### ####### ######\n");
	printf("## ####### #### ###    #### ### ### #######    ###\n");
	printf("## ####### #### ### ## #### ### ### ####### ######\n");
	printf("###    ####    #### ### ###    ####     ###     ##\n");
	printf("##################################################\n");
	
	printf("\n====================================================\n");
	printf("\tA Project by Sannan, Ali and Sufyan\n");
	printf("====================================================\n\n");
	
	//Calling Difficulty function
	maxtries = diffchoice(&diff);

	printf("\n========================================\n");
	printf("Guess the Word in %d tries or less!\n", maxtries);
	printf("========================================\n");
	
	// Guess Loop
	do{
		guessinput(guess, valid, validcount);
		printletters(guess, words[choice], diff);

		//Check for correct guess
		if(strcmp(guess, words[choice])==0){
			found = true;
			printf("\n========================================\n");
			printf("\tCONGRATULATIONS!\n");
			printf("========================================\n");
		}

		//Change the number of tries
		tries++;
		if(!found && tries<maxtries){
			printf("Tries left: %d\n", maxtries - tries);
		}
		printf("\n========================================\n");
	}while(tries<maxtries && found==false);

	//Display Final Message
	finalmessage(diff, tries, found, words[choice]);

	system("pause");
	return 0;
}
