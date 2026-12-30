#include<stdio.h>

typedef struct{
    char Question[250];
    char options[4][100];
    char keyLetter;
    int rewardValue;
} QuizItem;

typedef struct{
    char fullName[50];
    int totalWinnings;
    int wrongCount;      
    int hasSeventyFive;   
    int hasAudienceVote;  
    int hasSkipPass;     
} Contestant;

void displayMainMenu() {
    printf("\n========================================\n");
    printf("   THE MILLIONAIRE CHALLENGE (PRO)\n");
    printf("========================================\n");
    printf("1. Start Game\n");
    printf("2. View Rules\n");
    printf("3. View Prize Table\n");
    printf("Enter your choice: ");
}

void displayPrizeTable(QuizItem bank[]) {
    printf("\n========================================\n");
    printf("              PRIZE TABLE\n");
    printf("========================================\n");
    for(int i=0; i<10; i++) {
        printf("Level %2d  |  Rs. %d\n", i + 1, bank[i].rewardValue);
    }
    printf("========================================\n\n");
}

void loadQuestionBank(QuizItem bank[]) {
	
    bank[0] = (QuizItem){
        "Q1 [Basic]: Which header file is required for printf() and scanf() in C?",
        {"A. conio.h", "B. stdio.h", "C. math.h", "D. stdlib.h"},
        'B', 1000
   };
    bank[1] = (QuizItem){
        "Q2 [Basic]: What is the index of the first element in a C array?",
        {"A. 1", "B. -1", "C. 0", "D. 2"},
        'C', 5000
    };
    bank[2] = (QuizItem){
        "Q3 [Basic]: Which loop is guaranteed to execute at least once?",
        {"A. for", "B. while", "C. do-while", "D. nested loop"},
        'C', 10000
    };

    bank[3] = (QuizItem){
        "Q4 [Intermediate]: What will 'printf(\"%d\", 5 / 2);' output in C?",
        {"A. 2.5", "B. 3", "C. 2", "D. 0"},
        'C', 25000
    };
    bank[4] = (QuizItem){
        "Q5 [Intermediate]: Which operator accesses a structure member using a POINTER?",
        {"A. . (dot)", "B. -> (arrow)", "C. & (ampersand)", "D. * (asterisk)"},
        'B', 50000
    };
    bank[5] = (QuizItem){
        "Q6 [Intermediate]: Which character always marks the end of a string in C?",
        {"A. '\\n'", "B. ' '", "C. '\\0'", "D. 'EOF'"},
        'C', 100000
    };

    bank[6] = (QuizItem){
        "Q7 [Intermediate]: What does 'strcmp(\"abc\", \"abc\")' return in C?",
        {"A. 1", "B. -1", "C. 0", "D. True"},
        'C', 100000
    };
    
    bank[7] = (QuizItem){
        "Q8 [Advanced]: If 'int x = 10; int *p = &x;', what does '*p' give you?",
        {"A. Address of x", "B. Value of x (10)", "C. Address of p", "D. Size of x"},
        'B', 500000
    };
   bank[8] = (QuizItem){
        "Q9 [Advanced]: What does 'int x = 0; if (x = 5) printf(\"Yes\"); else printf(\"No\");' print?",
        {"A. No", "B. Yes", "C. Compiler Error", "D. Nothing"},
        'B', 750000
    };

    bank[9] = (QuizItem){
        "Q10 [FINAL]: Given 'int arr[5] = {2, 4, 6, 8, 10}; int *p = arr + 1;', what is '*(p + 2) + p[0]'?",
        {"A. 10", "B. 12", "C. 14", "D. 16"},
        'B', 1000000
    };
}

void triggerSeventyFive(QuizItem *activeItem, Contestant *heroPtr)  //
 {
    int rightSlot = activeItem->keyLetter - 'A'; 
    int dropSlot = -1;

    for(int i=0; i<4; i++) {
        if (i != rightSlot) {
            dropSlot = i;
            break;
        }
    }

    printf("\n 75/25 LIFELINE ACTIVATED (1 wrong option removed) \n");
    for(int optIdx=0; optIdx<4; optIdx++) {
        if(optIdx != dropSlot) {					
            printf("%s\n", activeItem->options[optIdx]);
        }
    }
    heroPtr->hasSeventyFive = 0;
}

void triggerAudienceVote(QuizItem *activeItem, Contestant *heroPtr) {
    int rightSlot= activeItem->keyLetter - 'A';
    int wrongVotes[3]= {29, 21, 7};
    int wIdx=0;

    printf("\n--- AUDIENCE POLL RESULTS ---\n");
    for(int vIdx=0; vIdx<4; vIdx++) 
	 {
        if(vIdx == rightSlot) {
            printf("%c: 43%%\n", 'A'+ vIdx);
        } else {
            printf("%c: %d%% \n", 'A'+ vIdx, wrongVotes[wIdx]);
            wIdx++;
        }
    }
    heroPtr->hasAudienceVote =0;
}

void FResultupdate(Contestant *heroPtr) {
    FILE *recordFile = fopen("scores.txt", "a");
    if(recordFile != NULL) {
        fprintf(recordFile, "Player: %s | Won: Rs. %d\n", heroPtr->fullName, heroPtr->totalWinnings);
        fclose(recordFile);
        printf("(Your score has been saved to scores.txt!)\n");
    }
}

void runQuizSession(QuizItem bank[], Contestant *heroPtr) {
    char pickedLetter;
    int lifelinePick;

    printf("\nWelcome %s! Let's play! (You have 2 wrong-answer chances)\n", heroPtr->fullName);

    for(int roundNum=0; roundNum<10; roundNum++) {
        printf("\n----------------------------------------\n");
        printf("For Rs. %d | Wrong Answers: %d/2\n", bank[roundNum].rewardValue, heroPtr->wrongCount);
        printf("%s\n", bank[roundNum].Question);

        for(int lineIdx=0; lineIdx<4; lineIdx++) {
            printf("%s\n", bank[roundNum].options[lineIdx]);
        }

        printf("\nEnter your answer (A, B, C, D) or 'L' for Lifelines: ");
        scanf(" %c", &pickedLetter);

        if(pickedLetter >= 'a' && pickedLetter <= 'z') {
            pickedLetter = pickedLetter - 32;
        }						

        if (pickedLetter == 'L') {
            printf("\n--- AVAILABLE LIFELINES ---\n");
            if(heroPtr->hasSeventyFive)  printf("1. 75/25 (Remove 1 wrong option)\n");
            if(heroPtr->hasAudienceVote) printf("2. Audience Poll\n");
            if(heroPtr->hasSkipPass)    printf("3. Skip Question\n");
            printf("0. Cancel\n");

            printf("Choose lifeline: ");
            scanf("%d", &lifelinePick);

            switch(lifelinePick) {
                case 1:
                    if(heroPtr->hasSeventyFive) triggerSeventyFive(&bank[roundNum], heroPtr);
                    else printf("75/25 already used!\n");
                    break;
                    
                case 2:
                    if(heroPtr->hasAudienceVote) triggerAudienceVote(&bank[roundNum], heroPtr);
                    else printf("Audience Poll already used!\n");
                    break;
                    
                case 3:
                    if(heroPtr->hasSkipPass) {
                        printf("Question skipped! Moving on...\n");
                        heroPtr->hasSkipPass = 0;
                        heroPtr->totalWinnings = bank[roundNum].rewardValue;
                        continue; 
                    } else {
                        printf("Skip already used!\n");
                    }
                    break;
                default:
                    break;
            }

            printf("Enter your answer (A, B, C, or D): ");
            scanf(" %c", &pickedLetter);
            if(pickedLetter >= 'a' && pickedLetter <= 'z') {
                pickedLetter = pickedLetter - 32;
            }
        }

        if(pickedLetter == bank[roundNum].keyLetter) {
            heroPtr->totalWinnings = bank[roundNum].rewardValue;
            printf("CORRECT! Current Prize: Rs. %d\n", heroPtr->totalWinnings);
        } else{
            heroPtr->wrongCount++;
            printf("WRONG! Correct answer was %c.\n", bank[roundNum].keyLetter);

            if(heroPtr->wrongCount >= 2) {
                printf("2 Wrong Answers! Game Over! You take home Rs. %d\n", heroPtr->totalWinnings);
                FResultupdate(heroPtr);
                return;
            } else {
                printf("WARNING: That was wrong answer #1! You have 1 chance left.\n");
            }
        }
    }

    printf("\nCONGRATULATIONS %s! YOU WON Rs. %d!\n", heroPtr->fullName, heroPtr->totalWinnings);
    FResultupdate(heroPtr);
}

int main() {
    QuizItem questionVault[10];
    Contestant activeHero;
    int menuOption = 0;

    loadQuestionBank(questionVault);

    while(menuOption != 1) {
        displayMainMenu();
        scanf("%d", &menuOption);

        switch(menuOption) {
            case 1:
                printf("\nEnter your name: ");
                scanf(" %[^\n]s", activeHero.fullName);

                activeHero.totalWinnings = 0;
                activeHero.wrongCount = 0;
                activeHero.hasSeventyFive = 1;
                activeHero.hasAudienceVote = 1;
                activeHero.hasSkipPass = 1;

                runQuizSession(questionVault, &activeHero);
                break;

            case 2:
                printf("\n--- GAME RULES ---\n");
                printf("1. Answer 10 MCQs to win Rs. 1,000,000.\n");
                printf("2. Type 'L' during any question to view and use lifelines.\n");
                printf("3. 3 Lifelines available (once each): 75/25, Audience Poll, Skip.\n");
                printf("4. 75/25 removes 1 wrong option and leaves 3 options.\n");
                printf("5. 2 wrong answers will end the game!\n");
                printf("6. In each Question , only 1 lifeline can be used.\n\n");
                break;

            case 3:
                displayPrizeTable(questionVault);
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    
    return 0;
}
