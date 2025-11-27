/*********************************************
* Programmer: Linuka Jayasinghe
* Date completed: November 02, 2024
* Implementation of game Yahtzee
* YAHTZEE
**********************************************/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Defining constants
#define NUM_OF_DICE 5
#define NUM_OF_SCORING_CATAGORIES 13
#define BONUS_POINTS_THRESHOLD 63
#define BONUS 35

/* Function declarations */
void roll_dice(int dice[]);
void keep_dice(int dice[], int rolls_left);
void display_dice(int dice[]);
void choose_scoring_category(int dice[], int player_used_categories[], int player_scores[]);
void display_score_table(int player_scores[], int computer_scores[]);
int calc_total_score(int scores[]);
int calc_score_of_singles(int player_scores[]);
int check_bonus(int player_scores[]);
void player_turn(int dice[], int roll_limit, int player_used_categories[], int player_scores[]);
void computer_turn(int dice[], int roll_limit, int computer_used_categories[], int computer_scores[]);
// Scoring functions
int score_single_numbers (int dice[], int number);
int score_three_of_a_kind(int dice[]);
int score_four_of_a_kind(int dice[]);
int score_full_house(int dice[]);
int score_small_straight(int dice[]);
int score_large_straight(int dice[]);
int score_chance(int dice[]);
int score_yahtzee(int dice[]);

int main(void) {
    int dice[NUM_OF_DICE];
    int roll_count; // Counter for the number of rolls
    const int roll_limit = 3; // Defining the roll limit
    int player_scores[NUM_OF_SCORING_CATAGORIES] = {0}; // Array to store human player scores for each category
    int player_used_categories[NUM_OF_SCORING_CATAGORIES] = {0}; // Array to track used categories by the player
    int computer_used_categories[NUM_OF_SCORING_CATAGORIES] = {0}; // Array to track used categories by the computer
    int computer_scores[NUM_OF_SCORING_CATAGORIES] = {0}; // Array to store computer AI scores for each category

    srand(time(NULL)); // Seed the random number generator using current time

    for (int round = 0; round < NUM_OF_SCORING_CATAGORIES; round++) {
        display_score_table(player_scores, computer_scores);
        printf("* ROUND %d *\n", round + 1); // Displaying round number
        printf("\n");
        
        player_turn(dice, roll_limit, player_used_categories, player_scores);
        computer_turn(dice, roll_limit, computer_used_categories, computer_scores);
    }

    // Calculate and display final scores and determine the winner
    int player_total_score = calc_total_score(player_scores);
    int computer_total_score = calc_total_score(computer_scores);

    printf("\n--- FINAL SCORES ---\n");
    printf("Your Total Score: %d\n", player_total_score);
    printf("Computer's Total Score: %d\n", computer_total_score);

    if (player_total_score > computer_total_score) {
        printf("Congratulations, you won!\n");
    } else if (computer_total_score > player_total_score) {
        printf("Computer won! Better luck next time.\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}

/* Function to calculate total score */
int calc_total_score(int scores[]) {
    int total = 0;
    for (int i = 0; i < NUM_OF_SCORING_CATAGORIES; i++) {
        total += scores[i];
    }
    return total;
}

/* Rolling 5 dice */
void roll_dice(int dice[]) {
    for (int i = 0; i < NUM_OF_DICE; i++) {
        dice[i] = rand() % 6 + 1; // Generating a random number between 1 and 6
    }
}

/* Choosing the dice to keep or re-roll */
void keep_dice(int dice[], int rolls_left) {
    int keep[NUM_OF_DICE];

    // Asking user which dice to be re-rolled and which dice to keep. (1 to keep, 0 to re-roll)
    printf("Enter 1 to keep the die, 0 to re-roll:\n");
    for (int i = 0; i < NUM_OF_DICE; i++) {
        int valid_input = 0; // Flag to check if input is valid
        while (!valid_input) {
            printf("Die %d (current value %d): ", i + 1, dice[i]);
            scanf("%d", &keep[i]);

            // Check if the input is either 0 or 1
            if (keep[i] == 0 || keep[i] == 1) {
                valid_input = 1; 
            }
            else {
                printf("Invalid input! Please enter 1 to keep or 0 to re-roll.\n");
                continue; // Continue prompting for valid input
            }
        }
    }
    printf("\n");
    
    // Re-rolling the unkept dice
    for (int i = 0; i < NUM_OF_DICE; i++) {
        if (keep[i] == 0) { // Check if the die is marked for re-roll
            dice[i] = rand() % 6 + 1; // Re-rolling the unneeded dice
        }
    }

    display_dice(dice); // Print the new values of the dice after re-rolling
}

/* Printing dice values */
void display_dice(int dice[]) {
    printf("Roll result: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", dice[i]); // Print each die's value
    }
    printf("\n\n"); // New line after printing all dice
}

/* Allow Player to choose a scoring category */
void choose_scoring_category(int dice[], int player_used_categories[], int player_scores[]) {
    int choice;
    
    printf("Choose a scoring category:\n");
    printf("--------------------------\n");
    printf("1.  Ones\n");
    printf("2.  Twos\n");
    printf("3.  Threes\n");
    printf("4.  Fours\n");
    printf("5.  Fives\n");
    printf("6.  Sixes\n");
    printf("7.  Three of a kind\n");
    printf("8.  Four of a kind\n");
    printf("9.  Full House\n");
    printf("10. Small Straight\n");
    printf("11. Large Straight\n");
    printf("12. Chance\n");
    printf("13. YAHTZEE\n");
    printf("--------------------------\n");

    int valid_choice = 0; // Flag to check if choice is valid
    while (!valid_choice) {
        printf("Choice: ");
        scanf("%d", &choice); // Get the user's choice

        // Check if the input is valid (between 1 and 13)
        if (choice >= 1 && choice <= NUM_OF_SCORING_CATAGORIES) {
            // Check if the category has already been used
            if (player_used_categories[choice - 1] == 0) {
                valid_choice = 1; // Input is valid
            }
            else {
                printf("You have already scored in this category! Choose another category.\n\n");
            }
        }
        else {
            printf("Invalid choice! Please choose a category between 1 and 13.\n");
        }
    }

    int score = 0; // Initialize score variable

    // Determine the score based on the chosen category
    switch (choice) {
    case 1:
        score = score_single_numbers(dice, 1);
        break;
    case 2:
        score = score_single_numbers(dice, 2);
        break;
    case 3:
        score = score_single_numbers(dice, 3);
        break;
    case 4:
        score = score_single_numbers(dice, 4);
        break;
    case 5:
        score = score_single_numbers(dice, 5);
        break;
    case 6:
        score = score_single_numbers(dice, 6);
        break;
    case 7:
        score = score_three_of_a_kind(dice);
        break;
    case 8:
        score = score_four_of_a_kind(dice);
        break;
    case 9:
        score = score_full_house(dice);
        break;
    case 10:
        score = score_small_straight(dice);
        break;
    case 11:
        score = score_large_straight(dice);
        break;
    case 12:
        score = score_chance(dice);
        break;
    case 13:
        score = score_yahtzee(dice);
        break;
    default:
        printf("Invalid choice!\n");
        break;
    }

    player_scores[choice - 1] = score; // Store the score for the chosen category
    player_used_categories[choice - 1] = 1; // Mark the category as used
    
    printf("%d points scored.\n", score); // Display the score
}

/* Scoring for single numbers (1 to 6) */
int score_single_numbers (int dice[], int number) {
    int score = 0; // Initialize score
    for (int i = 0; i < NUM_OF_DICE; i++) {
        if (dice[i] == number) { // Check if die value matches the chosen number
            score += number; // Add to the score
        }
    }
    return score; // Return the total score for that number
}

/* Three of a kind */
int score_three_of_a_kind(int dice[]) {
    for (int i = 1; i <= 6; i++) { // Check for each possible die value (1-6)
        int count = 0; // Count occurrences of the die value
        for (int j = 0; j < NUM_OF_DICE; j++) {
            if (dice[j] == i) {
                count++; // Increment count if die value matches
            }
            
        }
        if (count >= 3) { // If we have at least three of this die value
            int sum = 0; // Initialize sum for total score
            for (int j = 0; j < NUM_OF_DICE; j++) {
                sum += dice[j]; // Sum all dice values for scoring
            }
            return sum; // Return total score
        }
        
    }
    return 0; // Returning 0 when no three of a kind found.
}

/* Four of a kind */
int score_four_of_a_kind(int dice[]) {
    for (int i = 1; i <= 6; i++) {
        int count = 0;
        for (int j = 0; j < NUM_OF_DICE; j++) {
            if (dice[j] == i) {
                count++;
            }
        }
        if (count >= 4) {
            int sum = 0;
            for (int j = 0; j < NUM_OF_DICE; j++) {
                sum += dice[j];
            }
            return sum;
        }
    }
    return 0;
}

/* Full House */
int score_full_house(int dice[]) {
    int count[6] = {0};
    int three_of_a_kind = 0;
    int pair = 0;
    for (int i = 0; i < NUM_OF_DICE; i++) {
        count[dice[i] - 1]++;
    }
    for (int i = 0; i < 6; i++) {
        if (count[i] == 3) {
            three_of_a_kind = 1;
        }
        else if (count[i] == 2) {
            pair = 1;
        }
    }
    if (three_of_a_kind && pair) {
        return 25;
    }
    return 0;
}

/* Small Straight */
int score_small_straight(int dice[]) {
    int count[6] = {0}; 
    for (int i = 0; i < NUM_OF_DICE; i++) {
        count[dice[i] - 1]++;
    }
    if ((count[0] && count[1] && count[2] && count[3]) ||
        (count[1] && count[2] && count[3] && count[4]) ||
        (count[2] && count[3] && count[4] && count[5])) {
        return 30;
    }
    return 0;
}

/* Large Straight */
int score_large_straight(int dice[]) {
    int count[6] = {0};
    for (int i = 0; i < NUM_OF_DICE; i++) {
        count[dice[i] - 1]++;
    }
    if ((count[0] && count[1] && count[2] && count[3] && count[4]) ||
        (count[1] && count[2] && count[3] && count[4] && count[5])) {
        return 40;
    }
    return 0;
}

/* YAHTZEE */
int score_yahtzee(int dice[]) {
    for (int i = 1; i <= 6; i++) {
        int count = 0;
        for (int j = 0; j < NUM_OF_DICE; j++) {
            if (dice[j] == i) {
                count++;
            }
        }
        if (count == 5) {
            return 50;
        }
    }
    return 0;
}

/* Chance (sum of all dice) */
int score_chance(int dice[]) {
    int sum = 0;
    for (int i = 0; i < NUM_OF_DICE; i++) {
        sum += dice[i];
    }
    return sum;
}

/* Display score table */
void display_score_table(int player_scores[], int computer_scores[]) {
    printf("Score Table\n");
    printf("-----------\n");
    printf("Category           Player   Computer\n");
    printf("------------------------------------\n");
    for (int i = 0; i < NUM_OF_SCORING_CATAGORIES; i++) {
        printf("Category %d          %3d       %3d\n", i + 1, player_scores[i], computer_scores[i]);
    }
    printf("\n");
}

/* Player's turn */
void player_turn(int dice[], int roll_limit, int player_used_categories[], int player_scores[]) {
    printf("* Your turn *\n");

    int roll_count = 0;
    char reroll_choice; // Variable to store player's decision

    roll_dice(dice); // Initial roll
    display_dice(dice);

    // Allow player to roll up to the roll limit
    while (roll_count < roll_limit - 1) {
        roll_count++;

        // Ask the player if they want to re-roll
        printf("Do you want to re-roll the dice? (y/n): ");
        scanf(" %c", &reroll_choice); // Get player's decision

        // If the player chooses to re-roll, call keep_dice
        if (reroll_choice == 'y' || reroll_choice == 'Y') {
            keep_dice(dice, roll_limit - roll_count); // Re-roll or keep dice
        } else {
            // If player decides not to re-roll, exit the loop
            break;
        }
    }

    choose_scoring_category(dice, player_used_categories, player_scores); // Choose category and score
}


/* Computer AI's turn */
void computer_turn(int dice[], int roll_limit, int computer_used_categories[], int computer_scores[]) {
    printf("* Computer's turn *\n");

    int roll_count = 0; // Reset the roll count for the computer's turn

    // Initial roll
    roll_dice(dice);
    display_dice(dice);

    // AI logic for re-rolling based on current dice
    while (roll_count < roll_limit - 1) {
        roll_count++;
        // The computer will attempt to re-roll dice that do not form a high potential combination (e.g., three of a kind or a straight)
        int dice_to_keep[NUM_OF_DICE] = {0};
        
        // Example strategy: Keep dice that form part of three of a kind
        int dice_counts[6] = {0};  // Count how many times each number appears

        for (int i = 0; i < NUM_OF_DICE; i++) {
            dice_counts[dice[i] - 1]++;
        }

        // If there are three or more of a kind, keep them
        for (int i = 0; i < 6; i++) {
            if (dice_counts[i] >= 3) {
                for (int j = 0; j < NUM_OF_DICE; j++) {
                    if (dice[j] == i + 1) {
                        dice_to_keep[j] = 1;  // Mark the die to keep
                    }
                }
            }
        }

        // If not three of a kind, computer will attempt to form straights or a full house
        

        // Roll the dice that are not marked for keeping
        for (int i = 0; i < NUM_OF_DICE; i++) {
            if (dice_to_keep[i] == 0) {
                dice[i] = rand() % 6 + 1;  // Re-roll the unkept dice
            }
        }
        display_dice(dice); // Show the dice after the re-roll
    }

    // Smarter category selection based on current dice values
    int best_score = 0;
    int best_category = -1;

    // Evaluate all available categories and pick the one with the highest score
    for (int i = 1; i <= NUM_OF_SCORING_CATAGORIES; i++) {
        if (computer_used_categories[i - 1] == 0) {  // Check if the category is not used
            int score = 0;
            switch (i) {
                case 1:
                 score = score_single_numbers(dice, 1); 
                    break;
                case 2:
                 score = score_single_numbers(dice, 2); 
                    break;
                case 3: 
                 score = score_single_numbers(dice, 3); 
                    break;
                case 4:
                 score = score_single_numbers(dice, 4); 
                    break;
                case 5:
                 score = score_single_numbers(dice, 5); 
                    break;
                case 6:
                 score = score_single_numbers(dice, 6); 
                    break;
                case 7:
                 score = score_three_of_a_kind(dice); 
                    break;
                case 8:
                 score = score_four_of_a_kind(dice); 
                    break;
                case 9:
                 score = score_full_house(dice); 
                    break;
                case 10:
                 score = score_small_straight(dice); 
                    break;
                case 11:
                 score = score_large_straight(dice); 
                    break;
                case 12:
                 score = score_chance(dice); 
                    break;
                case 13:
                 score = score_yahtzee(dice); 
                    break;
            }

            if (score > best_score) {
                best_score = score;
                best_category = i;
            }
        }
    }

    // Assign the best score to the selected category
    if (best_category != -1) {
        computer_scores[best_category - 1] = best_score;
        computer_used_categories[best_category - 1] = 1;
        printf("Computer scored %d points in category %d.\n", best_score, best_category);
    } else {
        printf("Computer couldn't find a valid category to score.\n");
    }
}