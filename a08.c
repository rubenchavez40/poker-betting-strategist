// Author: Ruben Chavez
// 9/26/24
// Betting hepler/probability calculator for poker
// will return a probability of having a winning 
// hand only if user doesn't fold beforehand 
// which the program accounts for.
// This is based based off of the strength of
// the hand, and the cards unveiled at any
// given stage (initial hand, flop, turn, river)
// and will give you updated probability 
// based suggestions such as the amount of chips
// to play based on the amount you currently hold
// Disclaimer: this code does not account for:
// 3 or 4 of a kind, flush, royal flush
// But if you have one of these hands go all in!

 

#include <stdio.h>
#include <math.h> 

// Function declarations
// Function to calculate the probability of winning based on hand strength
double calculate_probability(int hand_strength);

// Function to suggest how much to bet based on probability and total money
double bet_suggestion(double probability, double total_money);

// Function to evaluate the strength of the initial hand (1 to 10 scale)
int evaluate_initial_hand(int card1, int card2);

// Function to update hand strength based on community cards
int update_hand_strength(int current_hand_strength, int community_cards[]);

// Function to detect if a straight exists among the cards
int detect_straight(int cards[], int size);

// Function to print the status of the game (stage, probability, suggested bet)
void print_status(const char* stage, double probability, double bet);

// Function to get valid card input from the user (between 1 and 13)
int get_valid_card();

// Function to get valid total money input from the user (between 1 and 999,999)
double get_valid_money();

// Function to ask the user if they want to fold their hand
int ask_if_fold();

int main() {
    // Variables to store the player's cards, hand strength, and community cards
    int card1, card2, hand_strength;
     // Community cards on the board (flop, turn, river)
    int community_cards[5]; 
    
    // Variables to store the player's total money, probability of winning, and suggested bet
    double total_money, probability, bet;
    
    int i; 
    // Variable to track if the player has folded
    int folded = 0;  

    // Ask the user for their total amount of money and validate the input
    total_money = get_valid_money();

    // Initial hand evaluation
    printf("Enter your first card (number between 1 and 13, with 1 being Ace): ");
    card1 = get_valid_card();
    
    printf("Enter your second card (number between 1 and 13, with 1 being Ace): ");
    card2 = get_valid_card();

    // Evaluate the strength of the initial hand
    hand_strength = evaluate_initial_hand(card1, card2);

    // Calculate the probability of winning and suggest a bet
    probability = calculate_probability(hand_strength);
    bet = bet_suggestion(probability, total_money);
    
    // Display the game status at the initial hand stage
    print_status("Initial Hand", probability, bet);

    // Ask the user if they want to fold
    if (ask_if_fold()) {
        printf("You folded. Game over.\n");
        // Exit the program if the player folds
        return 0;  
    }

    //  After the flop ask for initial 3 community cards
    printf("Enter the 3 community cards (numbers between 1 and 13): ");
    for (i = 0; i < 3; i++) {
        community_cards[i] = get_valid_card();
    }

    // Update hand strength based on the community cards
    hand_strength = update_hand_strength(hand_strength, community_cards);

    // Recalculate the probability of winning and suggest a bet
    probability = calculate_probability(hand_strength);
    bet = bet_suggestion(probability, total_money);
    
    // Display the game status after the flop 
    print_status("Flop", probability, bet);

    // Ask the user if they want to fold again
    if (ask_if_fold()) {
        printf("You folded. Game over.\n");
        return 0; 
    }

    // After the turn ask for 4th community card
    printf("Enter the 4th community card (number between 1 and 13): ");
    community_cards[3] = get_valid_card();

    // Update hand strength based on the 4th community card
    hand_strength = update_hand_strength(hand_strength, community_cards);

    // Recalculate the probability of winning and suggest a bet
    probability = calculate_probability(hand_strength);
    bet = bet_suggestion(probability, total_money);
    
    // Display the game status after the turn
    print_status("Turn", probability, bet);

    // Ask the user if they want to fold again
    if (ask_if_fold()) {
        printf("You folded. Game over.\n");
        return 0;  
    }

    // After the river ask for 5th and final community card
    printf("Enter the 5th community card (number between 1 and 13): ");
    community_cards[4] = get_valid_card();

    // Update hand strength based on the final community card
    hand_strength = update_hand_strength(hand_strength, community_cards);

    // Recalculate the probability of winning and suggest a bet
    probability = calculate_probability(hand_strength);
    bet = bet_suggestion(probability, total_money);
    
    // Display the final game status after the river
    print_status("River", probability, bet);

    return 0;
}

// Function to ask if the user wants to fold
// Returns 1 if the user folds, 0 if they want to continue
int ask_if_fold() {
    char response;
    printf("Do you want to fold? (y/n): ");
    
    // Get the first character response from the user
    response = getchar();
    
    // Clear the input buffer after getting the response
    while (getchar() != '\n');  

    // Process the response and return accordingly
    if (response == 'y' || response == 'Y') {
       // User chose to fold
        return 1;  
    }
    // User chose to continue
    return 0;  
}

// Function to get a valid card input from the user (between 1 and 13)
int get_valid_card() {
    int card;
    while (1) {
        if (scanf("%d", &card) != 1 || card < 1 || card > 13) {
            printf("Invalid input. Enter a valid card number between 1 and 13: ");
          // CLears input buffer
            while (getchar() != '\n');  
        } else {
            break;
        }
    }
    return card;
}


// Function to get a valid total money input (between 1 and 999,999)
double get_valid_money() {
    int money;  
    while (1) {
        printf("Enter the total amount of money you have (between 1 and 999,999): ");
        if (scanf("%d", &money) != 1 || money < 1 || money > 999999) {
            printf("Invalid input. Please enter a whole number between 1 and 999,999.\n");
           // Clear the input buffer
            while (getchar() != '\n');  
        } else {
            break;
        }
    }
     // Return money as a double for consistency in other parts of the program
    return (double)money; 
}

// Function to calculate the probabiliy of winning based on hand strength
// Uses pow(), sqrt(), and log() for probability calculations
double calculate_probability(int hand_strength) {
    double base_probability = (double)hand_strength / 10.0;
    
    // Cap probability at 100% and use sqrt() and log() to modify probability
    return fmin(pow(base_probability, 2) * sqrt(log(hand_strength + 1)), 1.0);
}

// Function to suggest how much to bet based on probability and total money
// Ensures the bet does not exceed the total amount of money and is a whole number
double bet_suggestion(double probability, double total_money) {
    double suggested_bet;
    
    // Use exp() to model exponential increase in betting size for high probabilities
    if (probability > 0.75) {
        suggested_bet = total_money * exp(probability);
    } else if (probability > 0.5) {
        suggested_bet = total_money * 0.3;
    } else if (probability > 0.3) {
        suggested_bet = total_money * 0.1;
    } else {
       // Suggest no bet if probability is low
        suggested_bet = 0; 
    }

    // Ensure the bet is a whole number and does not exceed the total amount of money
    // Round down to nearest whole number
    suggested_bet = floor(suggested_bet);  
    if (suggested_bet > total_money) {
        // Cap the bet at the user's total money
        suggested_bet = total_money;  
    }
   // Return the final bet amount
    return suggested_bet;  
}

// Function to evaluate the initial hand strength (scale of 1 to 10)
int evaluate_initial_hand(int card1, int card2) {
  // Pair of Aces, strongest hand
    if (card1 == 1 && card2 == 1) return 10;  
   // One Ace, strong hand
    if (card1 == 1 || card2 == 1) return 7;  
    // Pair of other cards
    if (card1 == card2) return 8;  
    // High cards (King, Queen, Jack) 
    if (card1 >= 10 || card2 >= 10) return 6; 
    // Default hand strength for everything else
    return 4; 
}

// Function to detect if a straight exists among the cards
// Returns 1 if a straight is detected, 0 otherwise
int detect_straight(int cards[], int size) {
    // Array to count occurrences of each card value (Ace to King)
    int count[14] = {0}; 

    // Count occurrences of each card in the community and hand cards
    for (int i = 0; i < size; i++) {
        // Increment the count for each card value
        count[cards[i]]++;  
    }

    // Check for consecutive card values (straight)
    for (int i = 1; i <= 10; i++) {
        if (count[i] && count[i+1] && count[i+2] && count[i+3] && count[i+4]) {
            // Straight detected
            return 1;
        }
    }
    
    // No straight found
    return 0;  
}


// Function to update hand strength based on community cards
// Returns updated hand strength (max 10 for strongest hand)
int update_hand_strength(int current_hand_strength, int community_cards[]) {
    if (detect_straight(community_cards, 5)) {
       // Assign highest strength for a straight
        return 10;  
    }
    return current_hand_strength + 2;  
}

// Function to print the status of the game stage
// Displays the stage, winning probability, and suggested bet
void print_status(const char* stage, double probability, double bet) {
    printf("%s Stage\n", stage);
   // Display as percentage
    printf("Probability of winning: %.2f%%\n", probability * 100);  
    printf("Suggested bet: %.2f\n", bet);
}

