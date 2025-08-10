#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <windows.h>

#define MAX_USERNAME_LENGTH 50
#define MAX_PASSWORD_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 15
#define MAX_TRAIN_NAME_LEN 50
#define MAX_CITY_NAME_LEN 50
#define MAX_DATE_LEN 11
#define MAX_LINE_LEN 100
#define MAX_PASSENGERS 5
#define MAX_FRIEND_NAME_LEN 50
#define PNR_LENGTH 11

typedef struct {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char friendName[MAX_FRIEND_NAME_LEN]; 
} User;

struct Passenger {
    char name[MAX_CITY_NAME_LEN];
    int age;
    char gender;
    char phoneNumber[MAX_PHONE_LENGTH];
    char seat[10];
};

struct Train {
    char no[6];
    char name[MAX_TRAIN_NAME_LEN];
    char origin[MAX_CITY_NAME_LEN];
    char destination[MAX_CITY_NAME_LEN];
    char date[MAX_DATE_LEN];
    char time[6];
    int class1A;
    int class2A;
    int class3A;
    int classSL;
    int classCC;
    int class2S;
    int classLadies;
};

int generateRandomAmount();
void signup();
int isUsernameTaken(char *username);
int isPasswordUsed(char *password);
int validatePassword(char *password);
void login();
void newPage(char *username,char* loggedInPassword);
void orderFood(char *username, char *loggedInPassword);
void viewShops(char* username,char* loggedInPassword);
void displaySelectedItems(char *username, char *loggedInPassword, char **selectedItems, double *selectedPrices, int numItems);
void viewProfile(char *username);
void cancelTicket();
void trim(char *str);
void printCentered(const char *text, const char *color, int width);
void printLine(const char *text1, const char *text2, const char *color1, const char *color2, int width);
void viewTicketDetails();
void forgotPassword();
void trainBookingSystem(char*username,char* loggedInPassword);
int getRandomAmount(int minAmount, int maxAmount);
int calculateTotalAmount(int numPassengers, int seatAmounts[]);
int updateAmountInFile1(char *username, float totalAmounts, float newAmount, char *trainNo, char *trainName, char *origin, char *destination, char *date, char *time, char *classChoice,char waitListTicket[10], struct Passenger passengers[], int numPassengers, char mobileNumber[]);
void processPayment1(float totalAmounts, char *username, char *loggedInPassword, char *trainNo, char *trainName, char *origin, char *destination, char *date, char *time, char *classChoice, char selectedSeats[MAX_PASSENGERS][6], struct Passenger passengers[], int numPassengers, char mobileNumber[]);
int updateAmountInFile(char *username, float totalAmounts, float newAmount, char *pnr, char *trainNo, char *trainName, char *origin, char *destination, char *date, char *time, char *classChoice, char selectedSeats[][6], struct Passenger passengers[], int numPassengers, char mobileNumber[]);
void processPayment(char *username,float totalAmounts,  char *loggedInPassword,char* trainNo,char *trainName,char *origin,char* destination,char* date,char* time, char *classChoice, char selectedSeats[MAX_PASSENGERS][6],struct Passenger passengers[], int numPassengers, char mobileNumber[]);
char *generatePNR();
void bookTicket(char *trainNo, char *origin, char *destination, char *date,char *username,char *loggedInPassword);
int isSeatAvailable(char *trainNo, char *classChoice, char *seat);
void addToWaitingList(char *trainNo, char *classChoice,char mobileNumber[], int numPassengers);
void displayAvailableTrains(char *origin, char *destination, char *date,char *username, char *loggedInPassword);
void clearScreen();
void displayAvailableSeats(char *trainNo, char *classChoice, int numPassengers);
void removeSelectedSeats(char *trainNo, char *classChoice, char selectedSeats[][6], int numSelectedSeats);
int countAvailableSeats(char *trainNo, char *classChoice);

User users[100];
int userCount = 0;

int main() 
{
	srand((unsigned int)time(NULL)); // Seed the random number generator with current time
    
    char choice;

    printf("\033[1;36mWelcome to the Train Booking System\033[0m\n");

    do 
	{
        printf("\n\033[1;32m1. Login\n");
        printf("\n2. Sign Up\033[0m\n");
        printf("\nEnter your choice: ");
        scanf(" %c", &choice);
        clearScreen();
		printf("\033[1;36mWelcome to the Train Booking System\033[0m\n");
		
        switch (choice) 
		{
            case '1':
                login();// Handle login
                break;
            case '2':
                signup(); // Call signup function
                break;
            default:
                printf("\033[1;31mInvalid choice\033[0m\n");
        }
    } 
	while (choice != '1');

    return 0;
}

int generateRandomAmount() 
{
    // Generate random amount between 5000 and 7000
    return rand() % (7000 - 5000 + 1) + 5000;
}

void signup() 
{
    if (userCount >= 100) 
	{
        printf("\033[1;31mCannot add more users\033[0m\n");
        return;
    }

    User newUser;

    // Prompt for username and check if it's unique
    do 
	{
        printf("\nEnter username: ");
        scanf("%s", newUser.username);

        if (isUsernameTaken(newUser.username)) 
		{
            printf("Username '%s' is already taken. Please choose a different username.\n", newUser.username);
        }
    } 
	while (isUsernameTaken(newUser.username));

    // Prompt for password and check if it's unique
    do 
	{
        printf("Enter password: ");
        scanf("%s", newUser.password);

        if (!validatePassword(newUser.password)) {
            printf("\033[31mPASSWORD SHOULD CONTAIN AT LEAST 1 SPECIAL CHARACTER, DIGIT, UPPERCASE\033[0m\n");
        } 
        else if (isPasswordUsed(newUser.password)) {
            printf("THIS PASSWORD IS ALREADY USED. PLEASE TRY ANOTHER.\n");
    }
    } 
    
	while (isPasswordUsed(newUser.password) || !validatePassword(newUser.password));

    printf("Enter email: ");
    scanf("%s", newUser.email);

    printf("Enter your childhood friend's name: ");
    scanf("%s", newUser.friendName);

    // Store new user data in the users array
    char loggedInPassword[MAX_PASSWORD_LENGTH];
    strcpy(loggedInPassword, newUser.password);
    char username[MAX_USERNAME_LENGTH];
    strcpy(username, newUser.username);
    strcpy(users[userCount].username, newUser.username);
    strcpy(users[userCount].password, newUser.password);
    strcpy(users[userCount].email, newUser.email);
    strcpy(users[userCount].friendName, newUser.friendName);

    userCount++;

    // Store new user data in the file userdata.txt
    FILE *file = fopen("userdata.txt", "a");
    if (file == NULL) 
	{
        printf("\033[1;31mError opening file\033[0m\n");
        return;
    }

    fprintf(file, "%s %s %s %s\n", newUser.username, newUser.password, newUser.email, newUser.friendName);
    fclose(file);

    printf("\033[1;32mSign up successful\033[0m\n");
    
    // Create a new file for the user
    char filename[MAX_USERNAME_LENGTH + 5]; // Room for ".txt" and null terminator
    snprintf(filename, sizeof(filename), "%s.txt", newUser.username);

    FILE *files = fopen(filename, "w");
    if (files == NULL) 
	{
        printf("\033[1;31mError creating user file\033[0m\n");
        return;
    }
    
    // Generate random amount for the user
    int amount = generateRandomAmount();

    fprintf(files, "Username: %s\nPassword: %s\nEmail: %s\nFriend's Name: %s\nAmount: %d\n",
            newUser.username, newUser.password, newUser.email, newUser.friendName,amount);
    fclose(files);

    trainBookingSystem(username,loggedInPassword);

    // Optionally proceed to train booking system or other functionality
}
// Function to validate password strength
int validatePassword(char *password) 
{
    int length = strlen(password);
    int hasSpecialChar = 0, hasDigit = 0, hasUpper = 0;

    for (int i = 0; i < length; ++i) 
	{
        if (!isalnum(password[i])) 
		{
            hasSpecialChar = 1;
        }
        if (isdigit(password[i])) 
		{
            hasDigit = 1;
        }
        if (isupper(password[i])) 
		{
            hasUpper = 1;
        }
    }

    return (length >= 8 && hasSpecialChar && hasDigit && hasUpper);
}
// Function to check if a username is already taken
int isUsernameTaken(char *username) 
{
    FILE *file = fopen("userdata.txt", "r");
    if (file == NULL) 
	{
        printf("\033[1;31mError opening file\033[0m\n");
        return 0; // Assume username not taken on file error
    }

    char fileUsername[MAX_USERNAME_LENGTH];
    char filePassword[MAX_PASSWORD_LENGTH];
    char fileEmail[MAX_EMAIL_LENGTH];
    char fileFriendName[MAX_FRIEND_NAME_LEN];

    while (fscanf(file, "%s %s %s %s", fileUsername, filePassword, fileEmail, fileFriendName) == 4) {
        if (strcmp(fileUsername, username) == 0) {
        	
            fclose(file);
            return 1; // Username found, already taken
        }
    }

    fclose(file);
    return 0; // Username not found, available
}
// Function to check if a password is already used
int isPasswordUsed(char *password) 
{
    FILE *file = fopen("userdata.txt", "r");
    if (file == NULL) {
        printf("\033[1;31mError opening file\033[0m\n");
        return 0; // Assume password not used on file error
    }

    char fileUsername[MAX_USERNAME_LENGTH];
    char filePassword[MAX_PASSWORD_LENGTH];
    char fileEmail[MAX_EMAIL_LENGTH];
    char fileFriendName[MAX_FRIEND_NAME_LEN];

    while (fscanf(file, "%s %s %s %s", fileUsername, filePassword, fileEmail, fileFriendName) == 4) 
	{
        if (strcmp(filePassword, password) == 0) 
		{
            fclose(file);
            return 1; // Password found, already used
        }
    }

    fclose(file);
    return 0; // Password not found, not used
}

void login() 
{
	
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    char fileUsername[MAX_USERNAME_LENGTH];
    char filePassword[MAX_PASSWORD_LENGTH];
    char fileEmail[MAX_EMAIL_LENGTH];
    char filePhone[MAX_PHONE_LENGTH];

    printf("\nEnter username: ");
    scanf("%s", username);
    printf("Enter password: ");
    scanf("%s", password);

    FILE *file = fopen("userdata.txt", "r");
    if (file == NULL) 
	{
        printf("\033[1;31mError opening file\033[0m\n");
        return;
    }

    while (fscanf(file, "%s %s %s %s", fileUsername, filePassword, fileEmail, filePhone) != EOF) 
	{
        if (strcmp(fileUsername, username) == 0 && strcmp(filePassword, password) == 0) 
		{
            printf("\033[1;32mLogin successful\033[0m\n");
            // Store the password for further use (if needed)
            char loggedInPassword[MAX_PASSWORD_LENGTH];
            strcpy(loggedInPassword, password);
            fclose(file);
            // Navigate to the new page after successful login
            newPage(username,loggedInPassword);
            return;
        }
    }

    fclose(file);
    printf("\033[1;31mInvalid username or password\033[0m\n");
    forgotPassword();
}


void forgotPassword() 
{
    char choice;
    char username[MAX_USERNAME_LENGTH];
    char friendName[MAX_FRIEND_NAME_LEN]; // Updated for friend's name
    char fileUsername[MAX_USERNAME_LENGTH];
    char filePassword[MAX_PASSWORD_LENGTH];
    char fileEmail[MAX_EMAIL_LENGTH];
    char fileFriendName[MAX_FRIEND_NAME_LEN];

    printf("\nForgot your password?\n");
    printf("\033[1;32m1. Yes\n");
    printf("2. No\033[0m\n");
    printf("Enter your choice: ");
    scanf(" %c", &choice);

    if (choice == '1') 
	{
        printf("\nEnter your username: ");
        scanf("%s", username);
        printf("\nEnter your childhood friend's name: ");
        scanf("%s", friendName);

        FILE *file = fopen("userdata.txt", "r");
        if (file == NULL) 
		{
            printf("\033[1;31mError opening file\033[0m\n");
            return;
        }

        while (fscanf(file, "%s %s %s %s", fileUsername, filePassword, fileEmail, fileFriendName) == 4) 
		{
            if (strcmp(fileUsername, username) == 0 && strcmp(fileFriendName, friendName) == 0) 
			{
                printf("Your password is: %s\n", filePassword);
                fclose(file);
				login();
			}
        }

        fclose(file);
        printf("\033[1;31mInvalid username or childhood friend's name\033[0m\n");
    }
    else
	{
    	clearScreen();
    	main();
	}
	
}

void newPage(char *username, char *loggedInPassword) 
{
    char choice;
	clearScreen();
    printf("\033[1;36mWelcome, %s!\033[0m\n", username);
    printf("\n\033[1;32m1. Book a ticket\n");
    printf("2. Cancel a ticket\n");
    printf("3. View ticket details\n");
	printf("4. View Profile\n");
	printf("5. Traveling Food\n\033[0m");
    printf("\nEnter your choice: ");
    scanf(" %c", &choice);

    switch (choice) 
	{
        case '1':
            trainBookingSystem(username,loggedInPassword);
            break;
        case '2':
            cancelTicket();
            break;
        case '3':
            viewTicketDetails();
            break;
        case '4':
            viewProfile(username);
            break;
        case '5':
            orderFood(username,loggedInPassword);
            break;
        default:
		{
            login();
    	}
	}
}

void orderFood(char *username, char *loggedInPassword) 
{
    clearScreen();
    printf("\033[1;36mTraveling Food Menu\033[0m\n");
    printf("\n\033[1;32m1. View Shops\n");
    printf("\n2. Return to Main Menu\033[0m\n");
    printf("\nEnter your choice: ");

    int choice;
    scanf("%d", &choice);

    switch (choice) 
	{
        case 1:
            viewShops(username,loggedInPassword);
            break;
        case 2:
            newPage(username,loggedInPassword);
            break;
        default:
		{
            printf("\nInvalid choice. Returning to main menu...\n");
            newPage(username,loggedInPassword);
            break;
        }
    }
}

void viewShops(char *username, char *loggedInPassword) 
{
    clearScreen();
    // Prompt user to enter additional details
    char phoneNumber[20];
    char trainNumber[20];
    char seatNumber[20];

    printf("\n\033[1;33mEnter your phone number: ");
    scanf("%s", phoneNumber);

    printf("Enter train number: ");
    scanf("%s", trainNumber);

    printf("Enter seat number: ");
    scanf("%s", seatNumber);
    
    clearScreen();

    printf("\033[1;36mAvailable Shops\033[0m\n");
    
    // Open the food_shops.txt file
    FILE *shopsFile = fopen("food_shops.txt", "r");
    if (shopsFile == NULL) 
	{
        printf("\033[1;31mError: Unable to open file food_shops.txt.\n\033[0m\n");
        return;
    }

    char shopName[100];
    int shopCount = 0;

    // Read each line from the file and display shop names
    while (fgets(shopName, sizeof(shopName), shopsFile) != NULL) 
	{
        shopCount++;
        // Print shop number and name
        printf("\n\033[1;33m%d. %s\033[0m", shopCount, shopName + 2); // Skip the number and dot (e.g., "1. ")
    }

    fclose(shopsFile);

    printf("\033[1;33m\n\n%d. Return to Main Menu\n", shopCount + 1);
    printf("\nEnter your choice: ");
    int choice;
    scanf("%d", &choice);

    if (choice >= 1 && choice <= shopCount) 
	{
        // Re-open the food_shops.txt to find the selected shop
        FILE *shopsFile = fopen("food_shops.txt", "r");
        if (shopsFile == NULL) 
		{
            printf("\033[1;31mError: Unable to open file food_shops.txt.\n\033[0m\n");
            return;
        }

        char shopName[100];
        int currentShop = 0;

        // Find the selected shop name based on the user's choice
        while (currentShop < choice && fgets(shopName, sizeof(shopName), shopsFile) != NULL) 
		{
            currentShop++;
        }

        fclose(shopsFile);

        // Remove the number and dot prefix from shopName
        char *shopNameClean = shopName + 2; // Skip the number and dot (e.g., "1. ")
        // Replace newline character at the end
        shopNameClean[strcspn(shopNameClean, "\n")] = '\0';

        // Construct shop file name based on the cleaned shop name
        char shopFileName[150]; // Adjust size to accommodate longer shop names
        snprintf(shopFileName, sizeof(shopFileName), "%s.txt", shopNameClean);

        // Open the selected shop file
        FILE *shopFile = fopen(shopFileName, "r");
        if (shopFile == NULL) 
		{
            fprintf(stderr, "\033[1;31mError: Unable to open shop file %s - %s\n\033[0m\n", shopFileName, strerror(errno));
            return;
        }

        char menuItem[200];
        int menuItemCount = 0;

        // Read and display the menu items for the selected shop
        clearScreen();
        printf("\033[1;36m%s Menu\033[0m\n", shopNameClean); // Display cleaned shop name
        while (fgets(menuItem, sizeof(menuItem), shopFile) != NULL) 
		{
            printf("\033[1;33m%d. %s\033[0m", ++menuItemCount, menuItem);
        }

        fclose(shopFile);

        // Ask user to choose items
        printf("\n\n\033[1;33mEnter item numbers you want to order (separated by spaces): \033[0m");

        int numItems = 0;
        int selectedItems[100]; // Array to store selected item numbers
        do 
		{
            scanf("%d", &selectedItems[numItems]);
            numItems++;
        } 
		while (getchar() != '\n');

        // Allocate memory for selected items and prices dynamically
        char **selectedItemsNames = (char **)malloc(numItems * sizeof(char *));
        double *selectedItemsPrices = (double *)malloc(numItems * sizeof(double));

        // Re-open shop file to get item names and prices
        shopFile = fopen(shopFileName, "r");
        if (shopFile == NULL) 
		{
            fprintf(stderr, "\033[1;31mError: Unable to open shop file %s - %s\n\033[0m\n", shopFileName, strerror(errno));
            return;
        }

        menuItemCount = 0;
        // Read and store item names and prices based on user's selection
        while (fgets(menuItem, sizeof(menuItem), shopFile) != NULL) 
		{
            menuItemCount++;
            // Remove newline character at the end
            menuItem[strcspn(menuItem, "\n")] = '\0';

            for (int i = 0; i < numItems; i++) 
			{
                if (selectedItems[i] == menuItemCount) 
				{
                    // Allocate memory and copy item name
                    selectedItemsNames[i] = (char *)malloc(strlen(menuItem) + 1);
                    strcpy(selectedItemsNames[i], menuItem);

                    // Find the price in the menu item string and convert it to double
                    char *priceStr = strrchr(menuItem, 'R');
                    if (priceStr != NULL) 
					{
                        selectedItemsPrices[i] = atof(priceStr + 2); // Convert price to double, skipping "Rs"
                    } 
					else {
                        selectedItemsPrices[i] = 0.0; // Default price if not found
                    }
                }
            }
        }

        fclose(shopFile);

        // Call displaySelectedItems to display selected items and total amount
        displaySelectedItems(username, loggedInPassword, selectedItemsNames, selectedItemsPrices, numItems);

        // Free allocated memory for selected items
        for (int i = 0; i < numItems; i++) 
		{
            free(selectedItemsNames[i]);
        }
        free(selectedItemsNames);
        free(selectedItemsPrices);
    } 
	else if (choice == shopCount + 1) 
	{
        printf("\n\033[1;33mReturning to main menu...\n");
        // Delay for 2 seconds before returning to main menu
        Sleep(2000);
        newPage(username, loggedInPassword);
    } 
	else 
	{
        printf("\n\033[1;31mInvalid choice. Returning to main menu...\n");
        // Delay for 2 seconds before returning to main menu
        Sleep(2000);
        newPage(username, loggedInPassword);
    }
}

void displaySelectedItems(char *username, char *loggedInPassword, char **selectedItems, double *selectedPrices, int numItems) 
{
    clearScreen();
    printf("\033[1;36mSelected Items\033[0m\n\n");
    double totalAmount = 0.0;
    char confirmChoice;

    // Display selected items and their prices
    for (int i = 0; i < numItems; i++) 
	{
        printf("\033[1;33m%s - Rs%.2f\033[0m\n", selectedItems[i], selectedPrices[i]);
        totalAmount += selectedPrices[i];
    }

    // Calculate and display the tax amount
    double taxAmount = totalAmount * 0.058;
    printf("\n\n\t\033[1;33mTax Amount                                 : Rs%.2f\033[0m\n", taxAmount);

    // Calculate the total amount including tax
    double totalAmountWithTax = totalAmount + taxAmount;
    printf("\t\033[1;33mTotal Amount (including tax)               : Rs%.2f\033[0m\n", totalAmountWithTax);
    
    printf("\n\n\033[1;31mNOTE: ONCE YOU HAVE COMPLETED THE PAYMENT, THERE WILL BE NO CANCELLATION OF FOOD ORDERS.\033[0m\n");

    
    // Confirm with user before proceeding
    
    printf("\n\033[1;37mAre you sure you want to proceed with payment? (Y/N): \033[0m");
    scanf(" %c", &confirmChoice);

    if (confirmChoice != 'Y' && confirmChoice != 'y') 
	{
        printf("\n\033[1;31mPayment cancelled. Returning to main menu...\033[0m\n");
        Sleep(2000); // Pause for 2 seconds before returning to main menu
        return;
    }


    printf("\n\033[1;37mEnter your password to proceed with payment: \033[0m");               
    char enteredPassword[50];
    scanf("%s", enteredPassword);

    if (strcmp(enteredPassword, loggedInPassword) != 0) 
	{
        printf("\n\033[1;31mIncorrect password. Returning to main menu...\033[0m\n");
        Sleep(2000); // Pause for 2 seconds before returning to main menu
        return;
    }

    // Open the user's file to read the current balance
    char userFileName[100];
    snprintf(userFileName, sizeof(userFileName), "%s.txt", username);
    FILE *userFile = fopen(userFileName, "r+");
    if (userFile == NULL) 
	{
        fprintf(stderr, "\033[1;31mError: Unable to open user file %s - %s\n\033[0m\n", userFileName, strerror(errno));
        return;
    }

    char line[200];
    double currentAmount = 0.0;
    long amountLinePos = 0;
    long amountStartPos = -1;

    // Find and read the line containing current amount
    while (fgets(line, sizeof(line), userFile) != NULL) 
	{
        if (strncmp(line, "Amount:", 7) == 0) 
		{
            sscanf(line, "Amount: %lf", &currentAmount);
            amountLinePos = ftell(userFile) - strlen(line);
            amountStartPos = amountLinePos + 7; // Position after "Amount: "
            break;
        }
    }

    // Calculate the new balance after deducting total amount with tax
    double newAmount = currentAmount - totalAmountWithTax;
    if (newAmount < 0) 
	{
        printf("\n\033[1;31mInsufficient funds. Transaction cannot be completed.\033[0m\n");
    } 
	else 
	{
        // Rewind to the amount start position and update the amount
        fseek(userFile, amountStartPos, SEEK_SET);
        fprintf(userFile, "%.2f\n", newAmount);
        printf("\n\033[1;32mTransaction successful! New balance: Rs%.2f\033[0m\n", newAmount);
    }

    fclose(userFile);
	printf("\n\033[1;32mYOUR ORDER IS SUCCESSFUL! YOU WILL RECEIVE IT AT THE NEXT STATION.\033[0m\n");
    // Pause to let the user read output before clearing screen
    printf("\n\033[1;32mPress enter to continue...\033[0m\n");
    while (getchar() != '\n');
    getchar(); // Wait for user to press enter

    // Clear the screen before returning to main menu
    clearScreen();
    login();
}

// Function to view profile if the password is correct
void viewProfile(char *username) 
{
    clearScreen();
    char filename[50];
    FILE *file;
    char line[256];
    char storedPassword[256];
    char enteredPassword[256];
    char amountLine[256];
    int currentAmount;

    // Construct the filename
    snprintf(filename, sizeof(filename), "%s.txt", username);

    // Open the file for reading
    file = fopen(filename, "r");
    if (file == NULL) 
	{
        printf("\n\033[1;31mError: Could not open file %s\n", filename);
        return;
    }

    // Read the password from the file (assuming password is on the second line)
    fgets(line, sizeof(line), file); // Skip the first line (name)
    fgets(line, sizeof(line), file); // Read the password line
    clearScreen();

    // Extract the password from the line
    sscanf(line, "Password: %s", storedPassword);

    // Prompt the user to enter the password
    printf("\n\033[1;36mEnter password: ");
    scanf("%s", enteredPassword);

    // Compare entered password with the stored password
    if (strcmp(storedPassword, enteredPassword) == 0) 
	{
        // Password is correct, display the profile
        clearScreen();
        printf("\n\n\033[1;36m%s Profile :\n ", username);
        rewind(file); // Reset file pointer to the beginning
        int lineCount = 0;
        while (fgets(line, sizeof(line), file) && lineCount < 5) 
		{
            printf("\n\033[1;33m%s\n", line);
            lineCount++;
        }
        
        // Ask if the user wants to add money to the wallet
        char choice;
        printf("\n\033[1;32mDo you want to add money to the wallet? (y/n): ");
        scanf(" %c", &choice); // Note the space before %c to consume any leftover newline character

        if (choice == 'y' || choice == 'Y') 
		{
            // Prompt the user to enter the password again
            clearScreen();
            printf("\n\033[1;36mEnter password : ");
            scanf("%s", enteredPassword);

            // Compare entered password with the stored password again
            if (strcmp(storedPassword, enteredPassword) == 0) 
			{
                // Password is correct, proceed to add money
                printf("\n\033[1;33mEnter the amount to add : ");
                int addAmount;
                scanf("%d", &addAmount);

                if (addAmount > 0 && addAmount <= 7000) 
				{
                    // Find the current amount in the file and update it
                    rewind(file);
                    while (fgets(line, sizeof(line), file)) 
					{
                        if (sscanf(line, "Amount: %d", &currentAmount) == 1) 
						{
                            currentAmount += addAmount;
                            break;
                        }
                    }

                    // Write the updated amount back to the file
                    FILE *tempFile = fopen("temp.txt", "w");
                    rewind(file);
                    while (fgets(line, sizeof(line), file)) 
					{
                        if (strstr(line, "Amount:") != NULL) 
						{
                            fprintf(tempFile, "Amount: %d\n", currentAmount);
                        } 
						else 
						{
                            fputs(line, tempFile);
                        }
                    }
                    fclose(file);
                    fclose(tempFile);

                    // Replace the original file with the updated file
                    remove(filename);
                    rename("temp.txt", filename);

                    printf("\n\033[1;32mAmount successfully added.\nNew amount: %d\n", currentAmount);
                } 
				else 
				{
                    printf("\n\033[1;31mError: Amount must be less than or equal to 7000.\n");
                }
            } 
			else 
			{
                printf("\n\033[1;31mError: Incorrect password\n");
            }
        }
    } 
	else 
	{
        // Password is incorrect
        printf("\n\033[1;31mError: Incorrect password\n");
    }

    // Close the file
    fclose(file);
    login();
}


void cancelTicket() 
{
    clearScreen();
    char input[20];
    char pnr[20], phone[20], phoneFromPnr[20], userPhone[20], userName[20];
    int found = 0;
    
    // Prompt user for PNR number or phone number
    printf("\n\033[1;36mEnter PNR number or phone number used for booking:\033[0m ");
    scanf("%s", input);

    clearScreen();
    // Open the PNR number file
    FILE *pnrFile = fopen("pnr_number.txt", "r");
    if (pnrFile == NULL) 
	{
        printf("\n\033[1;31mError: Could not open pnr_number.txt file.\033[0m\n");
        return;
    }

    // Open a temporary file to write updated PNR entries
    FILE *tempPnrFile = fopen("temp_pnr_number.txt", "w");
    if (tempPnrFile == NULL) 
	{
        printf("\n\033[1;31mError: Could not create temporary file.\033[0m\n");
        fclose(pnrFile);
        return;
    }

    // Check if the input is present in pnr_number.txt
    while (fscanf(pnrFile, "%[^|]|%s\n", pnr, phoneFromPnr) != EOF) 
	{
        if (strcmp(input, pnr) == 0 || strcmp(input, phoneFromPnr) == 0) 
		{
            strcpy(phone, phoneFromPnr);
            found = 1;
        } 
		else 
		{
            fprintf(tempPnrFile, "%s|%s\n", pnr, phoneFromPnr); // Write back non-matching entries
        }
    }
    fclose(pnrFile);
    fclose(tempPnrFile);

    // Remove the original file and rename the temporary file
    remove("pnr_number.txt");
    rename("temp_pnr_number.txt", "pnr_number.txt");

    if (!found) 
	{
        printf("\n\033[1;36mNo matching PNR or phone number found.\n\033[0m\n");
        return;
    }

    // Open the booking details file
    FILE *bookingFile = fopen("Booking_details.txt", "r");
    if (bookingFile == NULL) 
	{
        printf("\n\033[1;31mError: Could not open Booking_details.txt file.\033[0m\n");
        return;
    }

    // Open a temporary file to write updated booking entries
    FILE *tempBookingFile = fopen("temp_booking_details.txt", "w");
    if (tempBookingFile == NULL) 
	{
        printf("\n\033[1;31mError: Could not create temporary file.\033[0m\n");
        fclose(bookingFile);
        return;
    }

    found = 0;
    // Check if the phone number is present in Booking_details.txt
    while (fscanf(bookingFile, "%[^|]|%s\n", userName, userPhone) != EOF) 
	{
        if (strcmp(phone, userPhone) == 0) 
		{
            found = 1;
        } 
		else 
		{
            fprintf(tempBookingFile, "%s|%s\n", userName, userPhone); // Write back non-matching entries
        }
    }
    fclose(bookingFile);
    fclose(tempBookingFile);

    // Remove the original file and rename the temporary file
    remove("Booking_details.txt");
    rename("temp_booking_details.txt", "Booking_details.txt");

    if (!found) 
	{
        printf("\n\033[1;31mPhone number not found in booking details.\033[0m\n");
        return;
    }

    // Ask the user if they really want to cancel the ticket
    char confirmation;
    printf("\n\033[1;36mDo you really want to cancel the ticket? (y/n): \033[0m");
    scanf(" %c", &confirmation);

    if (confirmation != 'y' && confirmation != 'Y') 
	{
        printf("\n\033[1;36mTicket cancellation aborted.\033[0m\n");
        return;
    }
    clearScreen();    

    // Prompt for password
    char enteredPassword[50];
    printf("\n\033[1;35mEnter your password:\033[0m ");
    scanf("%s", enteredPassword);
    clearScreen();

    // Open the user's file
    char userFileName[25];
    snprintf(userFileName, sizeof(userFileName), "%s.txt", userName);
    FILE *userFile = fopen(userFileName, "r+");
    if (userFile == NULL) 
	{
        printf("\n\033[1;31mError: Could not open user file %s.\033[0m\n", userFileName);
        return;
    }

    // Read the user file content
    fseek(userFile, 0, SEEK_END);
    long fileSize = ftell(userFile);
    fseek(userFile, 0, SEEK_SET);
    char *fileContent = (char *)malloc(fileSize + 1);
    fread(fileContent, 1, fileSize, userFile);
    fileContent[fileSize] = '\0';

    // Extract email and friend's name from the user file
    char userEmail[50] = "";
    char userFriendName[50] = "";
    char *emailStart = strstr(fileContent, "Email: ");
    char *friendNameStart = strstr(fileContent, "Friend's Name: ");
    if (emailStart) 
	{
        sscanf(emailStart, "Email: %[^\n]", userEmail);
    }
    if (friendNameStart) 
	{
        sscanf(friendNameStart, "Friend's Name: %[^\n]", userFriendName);
    }

    // Extract total amount from the user file for cancellation charges
    double totalAmount;
    char *totalAmountStart = strstr(fileContent, "TOTAL AMOUNT:");
    if (totalAmountStart) 
	{
        sscanf(totalAmountStart, "TOTAL AMOUNT: %lf", &totalAmount);
    } 
	else 
	{
        printf("\n\033[1;31mTotal amount not found in user file.\033[0m\n");
        fclose(userFile);
        free(fileContent);
        return;
    }

    // Extract current amount in the user file
    double currentAmount;
    char *currentAmountStart = strstr(fileContent, "Amount: ");
    if (currentAmountStart) 
	{
        sscanf(currentAmountStart, "Amount: %lf", &currentAmount);
    } 
	else 
	{
        printf("\n\033[1;31mCurrent amount not found in user file.\033[0m\n");
        fclose(userFile);
        free(fileContent);
        return;
    }

    // Calculate cancellation charge and refund amount
    double cancellationCharge = totalAmount * 0.15;
    double refundAmount = totalAmount - cancellationCharge;

    // Show cancellation details
    printf("\n\033[1;32mCANCELLATION STATUS         : CANCELLED\033[0m\n");
    printf("\n\033[1;33mBALANCE BEFORE CANCELLATION : %.2lf\033[0m\n", currentAmount);
    printf("\n\033[1;33mCANCELLATION CHARGE         : %.2lf\033[0m\n", cancellationCharge);
    printf("\n\033[1;33mREFUND AMOUNT               : %.2lf\033[0m\n", refundAmount);

    // Update amount in the user file
    currentAmount += refundAmount;
    char updatedAmount[50];
    snprintf(updatedAmount, sizeof(updatedAmount), "Amount: %.2lf", currentAmount);
    strncpy(currentAmountStart, updatedAmount, strlen(updatedAmount));

    // Show balance after cancellation
    printf("\n\033[1;33mBALANCE AFTER CANCELLATION  : %.2lf\033[0m\n", currentAmount);

    // Extract train number and class from the user file for seat update
    char trainNo[10], trainClass[10];
    char *trainNoStart = strstr(fileContent, "Train No: ");
    char *trainClassStart = strstr(fileContent, "Class: ");
    if (trainNoStart && trainClassStart) 
	{
        sscanf(trainNoStart, "Train No: %s", trainNo);
        sscanf(trainClassStart, "Class: %s", trainClass);
    } 
	else 
	{
        printf("\n\033[1;31mTrain number or class not found in user file.\033[0m\n");
        fclose(userFile);
        free(fileContent);
        return;
    }

    // Extract seat number from the user file
    char seatNumber[20];
    char *seatNumberStart = strstr(fileContent, "Seat: ");
    if (seatNumberStart) 
	{
        sscanf(seatNumberStart, "Seat: %s", seatNumber);
    } 
	else 
	{
        printf("\n\033[1;31mSeat number not found in user file.\033[0m\n");
        fclose(userFile);
        free(fileContent);
        return;
    }
	    // Update train seats file with cancelled seat
    char trainSeatsFileName[30];
    snprintf(trainSeatsFileName, sizeof(trainSeatsFileName), "%s_%s_seats.txt", trainNo, trainClass);

    FILE *trainSeatsFile = fopen(trainSeatsFileName, "a");
    if (trainSeatsFile == NULL) 
	{
        printf("\n\033[1;31mError: Could not open train seats file %s.\033[0m\n", trainSeatsFileName);
        fclose(userFile);
        free(fileContent);
        return;
    }
    fprintf(trainSeatsFile, "%s\n", seatNumber);
    fclose(trainSeatsFile);

    // Remove non-essential data from the user file
    fseek(userFile, 0, SEEK_SET);
    fprintf(userFile, "Username: %s\n", userName);
    fprintf(userFile, "Password: %s\n", enteredPassword);
    fprintf(userFile, "Email: %s\n", userEmail);  // Include email if available
    fprintf(userFile, "Friend's Name: %s\n", userFriendName);  // Include friend's name if available
    fprintf(userFile, "Amount: %.2lf\n", currentAmount);

    // Close and free resources
    fclose(userFile);
    free(fileContent);

    // Show final confirmation message
    printf("\n\033[1;36mTicket cancellation successful.\033[0m\n");

    // Now truncate the user file to keep only the first five lines
    FILE *finalUserFile = fopen(userFileName, "r+");
    if (finalUserFile == NULL) 
	{
        printf("\n\033[1;31mError: Could not reopen user file %s for truncation.\033[0m\n", userFileName);
        return;
    }

    // Truncate the file to keep only the first five lines
    char line[100];
    int lineCount = 0;
    fseek(finalUserFile, 0, SEEK_SET);
    FILE *tempFile = fopen("temp_user_file.txt", "w");
    if (tempFile == NULL) 
	{
        printf("\n\033[1;31mError: Could not create temporary file for truncation.\033[0m\n");
        fclose(finalUserFile);
        return;
    }

    while (fgets(line, sizeof(line), finalUserFile)) 
	{
        if (lineCount < 5) 
		{
            fprintf(tempFile, "%s", line);
            lineCount++;
        } 
		else 
		{
            break;
        }
    }

    fclose(finalUserFile);
    fclose(tempFile);

    // Remove the original file and rename the temporary file
    remove(userFileName);
    rename("temp_user_file.txt", userFileName);
    login();
}

void trim(char *str) 
{
    while (isspace((unsigned char)*str)) 
	{
        str++;
    }

    if (*str == 0) 
	{
        return;
    }

    char *end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) 
	{
        end--;
    }

    *(end + 1) = '\0';
}

void printCentered(const char *text, const char *color, int width) 
{
    int len = strlen(text);
    int pad = (width - len - 2) / 2; // Calculate padding for centering
    printf("%s+", color); // Top-left corner of the box
    for (int i = 0; i < width - 2; i++) 
	{
        printf("-"); // Top border
    }
    printf("+\n");

    printf("%s�", color); // Left border of the box
    for (int i = 0; i < pad; i++) 
	{
        printf(" "); // Padding before text
    }
    printf("%s", text); // Print centered text
    for (int i = 0; i < width - pad - len - 2; i++) 
	{
        printf(" "); // Padding after text
    }
    printf("�\n");

    printf("%s+", color); // Bottom-left corner of the box
    for (int i = 0; i < width - 2; i++) 
	{
        printf("-"); // Bottom border
    }
    printf("+\n");
    printf("\033[0m"); // Reset color
}

void printLine(const char *text1, const char *text2, const char *color1, const char *color2, int width) 
{
    int len1 = strlen(text1);
    int len2 = strlen(text2);
    int pad = (width - (len1 + len2 + 5)) / 2; // Adjust padding for line format
    printf("%s� %s", color1, text1);
    for (int i = 0; i < pad; i++) 
	{
        printf(" ");
    }
    printf(": %s", color2);
    printf("%s", text2);
    for (int i = 0; i < width - pad - len1 - len2 - 5; i++) 
	{
        printf(" ");
    }
    printf("�\n");
    printf("\033[0m"); // Reset color
}

void viewTicketDetails() 
{
    char phoneNumber[MAX_PHONE_LENGTH];
    char username[MAX_USERNAME_LENGTH];
    char trainNumber[10];
    char trainName[MAX_TRAIN_NAME_LEN];
    char origin[MAX_CITY_NAME_LEN];
    char destination[MAX_CITY_NAME_LEN];
    char date[MAX_DATE_LEN];
    char time[MAX_DATE_LEN];
    char trainClass[5];
    struct Passenger passengers[MAX_PASSENGERS];
    int numPassengers = 0;
    float totalAmount = 0.0;
    char pnr[PNR_LENGTH];
	clearScreen();
    printf("Enter your phone number used during booking: ");
    scanf("%s", phoneNumber);
    clearScreen();

    FILE *bookingFile = fopen("Booking_details.txt", "r");
    if (bookingFile == NULL) 
	{
        printf("Error opening booking details file.\n");
        return;
    }

    int found = 0;
    char filePhoneNumber[MAX_PHONE_LENGTH];
    while (fscanf(bookingFile, "%[^|]|%s\n", username, filePhoneNumber) == 2) 
	{
        if (strcmp(filePhoneNumber, phoneNumber) == 0) 
		{
            found = 1;
            break;
        }
    }
    fclose(bookingFile);

    if (!found) 
	{
        printf("Phone number not found in booking records.\n");
        return;
    }

    printf("Phone number found in booking records.\n");
    clearScreen();

    char filename[100];
    snprintf(filename, sizeof(filename), "%s.txt", username);
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("\033[1;31mError: Unable to open user file\033[0m\n");
        return;
    }

    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file)) 
	{
        buffer[strcspn(buffer, "\n")] = '\0';

        char *token = strtok(buffer, ":");
        if (token != NULL) 
		{
            trim(token);
            if (strcmp(token, "PNR") == 0) 
			{
                token = strtok(NULL, "");
                if (token != NULL) 
				{
                    trim(token);
                    strncpy(pnr, token, PNR_LENGTH - 1);
                    pnr[PNR_LENGTH - 1] = '\0';
                }
            }
			else if (strcmp(token, "Train No") == 0) 
			 {
                token = strtok(NULL, "");
                if (token != NULL) {
                    trim(token);
                    strncpy(trainNumber, token, sizeof(trainNumber) - 1);
                    trainNumber[sizeof(trainNumber) - 1] = '\0';
                }
            } 
			else if (strcmp(token, "Train Name") == 0) 
			{
                token = strtok(NULL, "");
                if (token != NULL) 
				{
                    trim(token);
                    strncpy(trainName, token, sizeof(trainName) - 1);
                    trainName[sizeof(trainName) - 1] = '\0';
                }
            } 
			else if (strcmp(token, "Origin") == 0) 
			{
                token = strtok(NULL, "");
                if (token != NULL) 
				{
                    trim(token);
                    strncpy(origin, token, sizeof(origin) - 1);
                    origin[sizeof(origin) - 1] = '\0';
                }
            } 
			else if (strcmp(token, "Destination") == 0) 
			{
                token = strtok(NULL, "");
                if (token != NULL) 
				{
                    trim(token);
                    strncpy(destination, token, sizeof(destination) - 1);
                    destination[sizeof(destination) - 1] = '\0';
                }
            } 
			else if (strcmp(token, "Date") == 0) 
			{
                token = strtok(NULL, "");
                if (token != NULL) 
				{
                    trim(token);
                    strncpy(date, token, sizeof(date) - 1);
                    date[sizeof(date) - 1] = '\0';
                }
            } 
			else if (strcmp(token, "Time") == 0) 
			{
                token = strtok(NULL, "");
                if (token != NULL) 
				{
                    trim(token);
                    strncpy(time, token, sizeof(time) - 1);
                    time[sizeof(time) - 1] = '\0';
                }
            } 
			else if (strcmp(token, "Class") == 0) 
			{
                token = strtok(NULL, "");
                if (token != NULL) 
				{
                    trim(token);
                    strncpy(trainClass, token, sizeof(trainClass) - 1);
                    trainClass[sizeof(trainClass) - 1] = '\0';
                }
            } 
			else if (strcmp(token, "Passenger Details") == 0) 
			{
                while (fgets(buffer, sizeof(buffer), file)) 
				{
                    buffer[strcspn(buffer, "\n")] = '\0';

                    if (strcmp(buffer, "") == 0) 
					{
                        break;
                    }

                    struct Passenger *passenger = &passengers[numPassengers];
                    if (strncmp(buffer, "Passenger ", 10) == 0) 
					{
                        sscanf(buffer, "  Passenger %*d - Name: %[A-Za-z ], Age: %d, Gender: %c, Seat: %[A-Za-z0-9 ]",
                               passenger->name, &passenger->age, &passenger->gender, passenger->seat);

                        trim(passenger->name);
                        trim(passenger->seat);

                        numPassengers++;
                    }
                }
            }
        }
    }

    // Read the total amount
    rewind(file); // Go back to the start of the file to read the total amount
    while (fgets(buffer, sizeof(buffer), file)) 
	{
        // Remove newline character if present
        buffer[strcspn(buffer, "\n")] = '\0';

        if (strncmp(buffer, "TOTAL AMOUNT:", 13) == 0) 
		{
            char *amountStr = buffer + 13; // Move pointer to after "TOTAL AMOUNT:"
            trim(amountStr);
            totalAmount = atof(amountStr);
            break; // Exit loop after finding the total amount
        }
    }

    fclose(file);


	int width = 80;

    // Print headers
    printCentered("ONLINE TRAIN TICKET", "\033[1;34m", width);

    printCentered("TICKET DETAILS", "\033[1;33m", width);
    printLine("PNR            ", pnr, "\033[1;36m", "\033[1;37m", width);
    printLine("Train Number", trainNumber, "\033[1;36m", "\033[1;37m", width);
    printLine("Train Name             ", trainName, "\033[1;36m", "\033[1;37m", width);
    printLine("Origin      ", origin, "\033[1;36m", "\033[1;37m", width);
    printLine("Destination ", destination, "\033[1;36m", "\033[1;37m", width);
    printLine("Date           ", date, "\033[1;36m", "\033[1;37m", width);
    printLine("Time       ", time, "\033[1;36m", "\033[1;37m", width);
    printLine("Class   ", trainClass, "\033[1;36m", "\033[1;37m", width);
    char totalAmountStr[50];
    snprintf(totalAmountStr, sizeof(totalAmountStr), "%.2f INR", totalAmount);
    printLine("Total Amount    ", totalAmountStr, "\033[1;36m", "\033[1;37m", width);

    printCentered("PASSENGERS DETAILS", "\033[1;33m", width);
    if (numPassengers == 0) 
	{
        printCentered("No passenger details found.", "\033[1;31m", width);
    } 
	else 
	{
        for (int i = 0; i < numPassengers; ++i) 
		{
            printf("\033[1;32mPassenger %d:\033[0m\n", i + 1);
            printf("\033[1;36m    Name  :\033[0m \033[1;37m%s\033[0m\n", passengers[i].name);
            printf("\033[1;36m    Age   :\033[0m \033[1;37m%d\033[0m\n", passengers[i].age);
            printf("\033[1;36m    Gender:\033[0m \033[1;37m%c\033[0m\n", passengers[i].gender);
            printf("\033[1;36m    Seat  :\033[0m \033[1;37m%s\033[0m\n", passengers[i].seat);
        }
    }
    login();
}


int getRandomAmount(int minAmount, int maxAmount) 
{
    // Generate a random amount within the specified range
    int range = maxAmount - minAmount + 1;
    int baseAmount = minAmount + (rand() % range);

    // Ensure adjusted amount does not exceed maxAmount
    return baseAmount <= maxAmount ? baseAmount : maxAmount;
}

int calculateTotalAmount(int numPassengers, int seatAmounts[]) 
{
    int totalAmount = 0;
    for (int i = 0; i < numPassengers; i++) 
	{
        totalAmount += seatAmounts[i];
    }
    return totalAmount;
}

int getAmountFromFile(char *username) 
{
    char filename[50];
    snprintf(filename, sizeof(filename), "%s.txt", username);
    FILE *file = fopen(filename, "r");
    if (file == NULL) 
	{
        printf("\033[1;31mError: Unable to open user file\033[0m\n");
        return -1;
    }

    char line[256];
    int amount = -1;
    while (fgets(line, sizeof(line), file)) 
	{
        if (strncmp(line, "Amount: ", 8) == 0) 
		{
            sscanf(line + 8, "%d", &amount);
            break;
        }
    }
    fclose(file);
    return amount;
}
// Function to update user amount in file and append booking details
int updateAmountInFile(char *username, float totalAmounts, float newAmount, char *pnr, char *trainNo, char *trainName, char *origin, char *destination, char *date, char *time, char *classChoice, char selectedSeats[][6], struct Passenger passengers[], int numPassengers, char mobileNumber[]) {
    char filename[50];
    snprintf(filename, sizeof(filename), "%s.txt", username);
    FILE *file = fopen(filename, "r");
    if (file == NULL) 
	{
        printf("\033[1;31mError: Unable to open user file\033[0m\n");
        return -1;
    }

    FILE *tempFile = fopen("temp_user.txt", "w");
    if (tempFile == NULL) {
        printf("\033[1;31mError: Unable to open temp file\033[0m\n");
        fclose(file);
        return -1;
    }

    char line[256];
    int amountUpdated = 0;
    while (fgets(line, sizeof(line), file)) 
	{
        if (strncmp(line, "Amount: ", 8) == 0) 
		{
            fprintf(tempFile, "Amount: %.2f\n", newAmount);  // Use %.2f for float
            amountUpdated = 1;
        } 
		else 
		{
            fputs(line, tempFile);
        }
    }

    if (!amountUpdated) 
	{
        // If the amount line wasn't found, append it at the end
        fprintf(tempFile, "Amount: %.2f\n", newAmount);
    }


    // Append booking details
    fprintf(tempFile, "PNR: %s\n", pnr);
    fprintf(tempFile, "Train No: %s\n", trainNo);
    fprintf(tempFile, "Train Name: %s\n", trainName);
    fprintf(tempFile, "Origin: %s\n", origin);
    fprintf(tempFile, "Destination: %s\n", destination);
    fprintf(tempFile, "Date: %s\n", date);
    fprintf(tempFile, "Time: %s\n", time);
    fprintf(tempFile, "Class: %s\n", classChoice);
    fprintf(tempFile, "Passenger Details:\n");
    for (int i = 0; i < numPassengers; i++) 
	{
        fprintf(tempFile, "Passenger %d - Name: %s, Age: %d, Gender: %c, Seat: %s\n", i + 1, passengers[i].name, passengers[i].age, passengers[i].gender,selectedSeats[i]);
    }
    fprintf(file, "Mobile Number: %s\n", mobileNumber);
    fprintf(file, "Amount: %d\n", newAmount);
    fprintf(tempFile, "TOTAL AMOUNT:%.2f\n",totalAmounts);
    
    fprintf(tempFile, "\n");

    fclose(file);
    fclose(tempFile);

    remove(filename);
    rename("temp_user.txt", filename);

    return 0;
}


void processPayment(float totalAmounts, char *username, char *loggedInPassword, char *trainNo, char *trainName, char *origin, char *destination, char *date, char *time, char *classChoice, char selectedSeats[MAX_PASSENGERS][6], struct Passenger passengers[], int numPassengers, char mobileNumber[]) 
{
    char enteredPassword[50];
    printf("\n\033[1;33mTotal amount to be paid: %.2f INR\033[0m\n", totalAmounts);
  
enterpassword:
    printf("\n\033[1;35mEnter your password to proceed with the payment: \033[0m");
    scanf("%s", enteredPassword);
    clearScreen();

    if (strcmp(enteredPassword, loggedInPassword) == 0) 
	{
        float currentAmount = getAmountFromFile(username);
        if (currentAmount < 0) 
		{
            printf("\033[1;31mError: Unable to retrieve user balance\033[0m\n");
            return;
        }

        if (currentAmount >= totalAmounts) 
		{
            float newAmount = currentAmount - totalAmounts;
            char *pnr = generatePNR(); // Generate PNR once
            printf("\n\033[1;36mGenerated PNR: %s\033[0m\n", pnr);

            if (updateAmountInFile(username, totalAmounts, newAmount, pnr, trainNo, trainName, origin, destination, date, time, classChoice, selectedSeats, passengers, numPassengers, mobileNumber) == 0) 
			{
                printf("\n\033[1;36mProcessing payment...\033[0m\n");
                Sleep(2000); // Simulate payment processing

                printf("\n\033[1;36mPayment successful!\033[0m\n");
                printf("\n\033[1;36mNew balance: %.2f INR\033[0m\n", newAmount);

                // ConfiSSrm booking
                printf("\n\033[1;34mBOOKING CONFIRMED FOR TRAIN NO - %s  TRAINNAME - %s %s to %s ON %s\033[0m\n", trainNo, trainName, origin, destination, date);
                
                // Store username and mobile number in a separate file after successful booking
                FILE *userDetailsFile = fopen("Booking_details.txt", "a");
                if (userDetailsFile == NULL) 
				{
                    printf("\033[1;31mError: Unable to open user details file\033[0m\n");
                } 
				else 
				{
                    fprintf(userDetailsFile, "%s|%s\n", username, mobileNumber);
                    fclose(userDetailsFile);
                
                    // Store PNR and mobile number in pnr_number.txt
                    FILE *pnrFile = fopen("pnr_number.txt", "a");
                    if (pnrFile == NULL) 
					{
                        printf("\033[1;31mError: Unable to open pnr_number.txt\033[0m\n");
                    } else 
					{
                        fprintf(pnrFile, "%s|%s\n", pnr, mobileNumber);
                        fclose(pnrFile);
                    }
                }
            } 
			else 
			{
                printf("\033[1;31mError: Unable to update user balance or store booking details\033[0m\n");
            }

            free(pnr); // Free dynamically allocated memory
        } 
		else 
		{
            printf("\033[1;31mInsufficient balance\033[0m\n");
            return;
        }
    } 
	else 
	{
        printf("\033[1;31mIncorrect password\033[0m\n");
        char bookChoice1;
    enter1:
        printf("\n\033[1;36mDo you want to continue with booking? (Y/N): \033[0m");
        scanf(" %c", &bookChoice1);
        if (toupper(bookChoice1) == 'N') 
		{
            printf("Booking canceled.\n");
            return; // Exit the function
        } 
		else if (toupper(bookChoice1) == 'Y') 
		{
            goto enterpassword;
        } 
		else 
		{
            printf("Invalid choice.\n");
            goto enter1;
        }
    }
}



void processPayment1(float totalAmounts, char *username, char *loggedInPassword, char *trainNo, char *trainName, char *origin, char *destination, char *date, char *time, char *classChoice, char waitListTicket[10], struct Passenger passengers[], int numPassengers, char mobileNumber[]) 
{
    char enteredPassword[50];
    printf("\n\033[1;33mTotal amount to be paid: %.2f INR\033[0m\n", totalAmounts);
  
enterpassword:
    printf("\n\033[1;35mEnter your password to proceed with the payment: \033[0m");
    scanf("%s", enteredPassword);
    clearScreen();

    if (strcmp(enteredPassword, loggedInPassword) == 0) 
	{
        float currentAmount = getAmountFromFile(username);
        if (currentAmount < 0) 
		{
            printf("\033[1;31mError: Unable to retrieve user balance\033[0m\n");
            return;
        }

        if (currentAmount >= totalAmounts) 
		{
            float newAmount = currentAmount - totalAmounts;

            if (updateAmountInFile1(username, totalAmounts, newAmount, trainNo, trainName, origin, destination, date, time, classChoice, waitListTicket, passengers, numPassengers, mobileNumber) == 0) 
			{
                printf("\n\033[1;36mProcessing payment...\033[0m\n");
                Sleep(2000); // Simulate payment processing

                printf("\n\033[1;36mPayment successful!\033[0m\n");
                printf("\n\033[1;36mNew balance: %.2f INR\033[0m\n", newAmount);

                // ConfiSSrm booking
                printf("\n\033[1;34mBOOKING CONFIRMED FOR TRAIN NO - %s  TRAINNAME - %s %s to %s ON %s\033[0m\n", trainNo, trainName, origin, destination, date);
                
                // Store username and mobile number in a separate file after successful booking
                FILE *userDetailsFile = fopen("Booking_details.txt", "a");
                if (userDetailsFile == NULL) 
				{
                    printf("\033[1;31mError: Unable to open user details file\033[0m\n");
                } 
				else 
				{
                    fprintf(userDetailsFile, "%s|%s\n", username, mobileNumber);
                    fclose(userDetailsFile);
                
                    
                }
            } 
			else 
			{
                printf("\033[1;31mError: Unable to update user balance or store booking details\033[0m\n");
            }
        } 
		else 
		{
            printf("\033[1;31mInsufficient balance\033[0m\n");
            return;
        }
    } 
	else 
	{
        printf("\033[1;31mIncorrect password\033[0m\n");
        char bookChoice1;
    enter1:
        printf("\n\033[1;36mDo you want to continue with booking? (Y/N): \033[0m");
        scanf(" %c", &bookChoice1);
        if (toupper(bookChoice1) == 'N') 
		{
            printf("Booking canceled.\n");
            return; // Exit the function
        } 
		else if (toupper(bookChoice1) == 'Y') 
		{
            goto enterpassword;
        } 
		else 
		{
            printf("Invalid choice.\n");
            goto enter1;
        }
    }
}



// Function to update user amount in file and append booking details
int updateAmountInFile1(char *username, float totalAmounts, float newAmount, char *trainNo, char *trainName, char *origin, char *destination, char *date, char *time, char *classChoice,char waitListTicket[10], struct Passenger passengers[], int numPassengers, char mobileNumber[]) 
{
    char filename[50];
    snprintf(filename, sizeof(filename), "%s.txt", username);
    FILE *file = fopen(filename, "r");
    if (file == NULL) 
	{
        printf("\033[1;31mError: Unable to open user file\033[0m\n");
        return -1;
    }

    FILE *tempFile = fopen("temp_user.txt", "w");
    if (tempFile == NULL) {
        printf("\033[1;31mError: Unable to open temp file\033[0m\n");
        fclose(file);
        return -1;
    }

    char line[256];
    int amountUpdated = 0;
    while (fgets(line, sizeof(line), file)) 
	{
        if (strncmp(line, "Amount: ", 8) == 0) 
		{
            fprintf(tempFile, "Amount: %.2f\n", newAmount);  // Use %.2f for float
            amountUpdated = 1;
        } else 
		{
            fputs(line, tempFile);
        }
    }

    if (!amountUpdated) 
	{
        // If the amount line wasn't found, append it at the end
        fprintf(tempFile, "Amount: %.2f\n", newAmount);
    }


    // Append booking details
    fprintf(tempFile, "Train No: %s\n", trainNo);
    fprintf(tempFile, "Train Name: %s\n", trainName);
    fprintf(tempFile, "Origin: %s\n", origin);
    fprintf(tempFile, "Destination: %s\n", destination);
    fprintf(tempFile, "Date: %s\n", date);
    fprintf(tempFile, "Time: %s\n", time);
    fprintf(tempFile, "Class: %s\n", classChoice);
    fprintf(tempFile, "Passenger Details:\n");
    for (int i = 0; i < numPassengers; i++) 
	{
        fprintf(tempFile, "Passenger %d - Name: %s, Age: %d, Gender: %c, Seat: %s\n", i + 1, passengers[i].name, passengers[i].age, passengers[i].gender,waitListTicket);
    }
    fprintf(file, "Mobile Number: %s\n", mobileNumber);
    fprintf(file, "Amount: %d\n", newAmount);
    fprintf(tempFile, "TOTAL AMOUNT:%.2f\n",totalAmounts);
    
    fprintf(tempFile, "\n");

    fclose(file);
    fclose(tempFile);

    remove(filename);
    rename("temp_user.txt", filename);

    return 0;
}


// Function to generate a unique PNR
char *generatePNR() 
{
    char *pnr = (char *)malloc(11 * sizeof(char)); // Allocate memory for PNR (10 characters + '\0')
    if (pnr == NULL) 
	{
        printf("\033[1;31mError: Memory allocation failed for PNR\033[0m\n");
        return NULL;
    }

    // Generate PNR based on current time and random number
    srand((unsigned)time(NULL));
    char firstChar = 'A' + rand() % 26; // Random uppercase alphabet (A-Z)
    int prs = rand() % 1000;      // Random PRS (3 digits)
    int randomNum = rand() % 1000000; // 6-digit random number
    sprintf(pnr, "%c%03d%06d", firstChar, prs, randomNum); // Format as specified

    return pnr;
}


void bookTicket(char *trainNo, char *origin, char *destination, char *date, char *username, char *loggedInPassword) {
    int numPassengers;
    char classChoice[8];
    char mobileNumber[MAX_PHONE_LENGTH];
    char selectedSeats[MAX_PASSENGERS][6];

    FILE *file = fopen("train_details.txt", "r");
    if (file == NULL) {
        printf("\033[1;31mError: Unable to open file\033[0m\n");
        return;
    }

    struct Train train;
    int found = 0;
    char trainName[100];
    char time[10];

    while (fscanf(file, "%5[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%d|%d|%d|%d|%d|%d|%d\n",
                  train.no, train.name, train.origin, train.destination, train.date, train.time,
                  &train.class1A, &train.class2A, &train.class3A, &train.classSL, &train.classCC,
                  &train.class2S, &train.classLadies) == 13) 
				  {
        if (strcmp(train.no, trainNo) == 0) 
		{
            found = 1;
            strcpy(trainName, train.name);
            strcpy(time, train.time);
            clearScreen();

            printf("\n\033[1;36mEnter Passenger Details for Train No. %s %s - %s to %s on %s:\n", trainNo, train.name, train.origin, train.destination, train.date);

            // Ask for the number of passengers
            printf("\nEnter the number of passengers: ");
            scanf("%d", &numPassengers);
            struct Passenger passengers[numPassengers];

            // Input passenger details
            for (int i = 0; i < numPassengers; i++) {
                printf("\nPassenger %d details:\n", i + 1);
                printf("Name: ");
                scanf("%s", passengers[i].name);
                printf("Age: ");
                scanf("%d", &passengers[i].age);
                printf("Gender (M/F): ");
                scanf(" %c", &passengers[i].gender);
            }

            // Ask for the mobile number for sending ticket details
            printf("\nEnter your mobile number for sending ticket details: ");
            scanf("%s", mobileNumber);
            clearScreen();

            // Generate and display prices for each class
            int price1A = getRandomAmount(3001, 5499);
            int price2A = getRandomAmount(1901, 3000);
            int price3A = getRandomAmount(1001, 1899);
            int priceSL = getRandomAmount(499, 999);
            int priceCC = getRandomAmount(499, 899);
            int price2S = getRandomAmount(121, 299);
            int priceLadies = getRandomAmount(151, 377);

            float pricePerSeat; // Declare pricePerSeat outside the while loop

            while (1) {
                printf("\n\033[1;36mAvailable Seats and Prices for Train No. %s - %s - %s to %s on %s:\n",
                       trainNo, train.name, train.origin, train.destination, train.date);
                printf("-------------------------------------------\n");
                printf("| Class    | Available Seats | Price (INR)|\n");
                printf("-------------------------------------------\n");
                printf("| 1A       | %-15d | %-10d |\n", train.class1A, price1A);
                printf("| 2A       | %-15d | %-10d |\n", train.class2A, price2A);
                printf("| 3A       | %-15d | %-10d |\n", train.class3A, price3A);
                printf("| SL       | %-15d | %-10d |\n", train.classSL, priceSL);
                printf("| CC       | %-15d | %-10d |\n", train.classCC, priceCC);
                printf("| 2S       | %-15d | %-10d |\n", train.class2S, price2S);
                printf("| Ladies   | %-15d | %-10d |\n", train.classLadies, priceLadies);
                printf("-------------------------------------------\n");

                // Ask user for the class they want to choose
                printf("\nEnter the class you want to choose: ");
                scanf("%s", classChoice);

                // Check if the chosen class has enough available seats
                int *classPtr;

                if (strcasecmp(classChoice, "1A") == 0) 
				{
                    classPtr = &train.class1A;
                    pricePerSeat = price1A;
                } 
				else if (strcasecmp(classChoice, "2A") == 0) 
				{
                    classPtr = &train.class2A;
                    pricePerSeat = price2A;
                } 
				else if (strcasecmp(classChoice, "3A") == 0) 
				{
                    classPtr = &train.class3A;
                    pricePerSeat = price3A;
                } 
				else if (strcasecmp(classChoice, "SL") == 0) 
				{
                    classPtr = &train.classSL;
                    pricePerSeat = priceSL;
                } 
				else if (strcasecmp(classChoice, "CC") == 0) 
				{
                    classPtr = &train.classCC;
                    pricePerSeat = priceCC;
                } 
				else if (strcasecmp(classChoice, "2S") == 0) 
				{
                    classPtr = &train.class2S;
                    pricePerSeat = price2S;
                } 
				else if (strcasecmp(classChoice, "Ladies") == 0) 
				{
                    classPtr = &train.classLadies;
                    pricePerSeat = priceLadies;
                } 
				else 
				{
                    printf("\033[1;31mInvalid class choice\033[0m\n");
                    continue; // Ask the class choice again
                }

                // Check if there are enough available seats in the chosen class
                if (*classPtr >= numPassengers) 
				{
                    *classPtr -= numPassengers;

                    // Display available seats in the chosen class
                    displayAvailableSeats(trainNo, classChoice, numPassengers);

                    char bookChoice;
                    enter:
                    printf("\n\033[1;36mDo you want to proceed with booking? (Y/N): \033[0m");
                    scanf(" %c", &bookChoice);

                    if (toupper(bookChoice) == 'N') 
					{
                        printf("Booking canceled.\n");
                        fclose(file);
                        return; // Exit the function
                    } 
					else if (toupper(bookChoice) == 'Y') 
					{
                        // Collect chosen seats
                        for (int i = 0; i < numPassengers; i++) 
						{
                            printf("Enter seat number for passenger %d: ", i + 1);
                            scanf("%s", selectedSeats[i]);

                            // Check if the selected seat exists in the available seats file
                            if (!isSeatAvailable(trainNo, classChoice, selectedSeats[i])) {
                                printf("\033[1;31mSeat %s is not available.\033[0m\n", selectedSeats[i]);
                            }
                        }
                        break; // Exit the loop and proceed with booking
                    } 
					else 
					{
                        printf("Invalid choice.\n");
                        goto enter;
                    }
                } 
				else 
				{
                    char waitListChoice;
                    printf("\n\033[1;36mNot enough seats available in this class. Do you want to be added to the waiting list? (Y/N): \033[0m");
                    scanf(" %c", &waitListChoice);

                    if (toupper(waitListChoice) == 'N') 
					{
                        printf("Booking canceled.\n");
                        fclose(file);
                        return; // Exit the function
                    } 
					else if (toupper(waitListChoice) == 'Y') 
					{
                        float tax = 0.05 * (numPassengers * pricePerSeat);
                        float totalAmounts = tax + (numPassengers * pricePerSeat);
                    
                        char filename[50];
					    snprintf(filename, sizeof(filename), "%s_%s_waiting_list.txt", trainNo, classChoice);
					
					    FILE *file = fopen(filename, "a+");
					    if (file == NULL) 
						{
					        printf("\033[1;31mError: Unable to open waiting list file\033[0m\n");
					        return;
					    }
					
					    int waitListNumber = 1;
					    char line[100];
					    while (fgets(line, sizeof(line), file)) 
						{
					        waitListNumber++;
					    }
					
					    for (int i = 0; i < numPassengers; i++) 
						{
					        char waitListTicket[10];
					        snprintf(waitListTicket, sizeof(waitListTicket), "%s%02dWL", classChoice, waitListNumber + i);
					
                        processPayment1(totalAmounts, username, loggedInPassword, trainNo, trainName, origin, destination, date, time, classChoice, waitListTicket , passengers, numPassengers, mobileNumber);
                        addToWaitingList(trainNo, classChoice,mobileNumber,numPassengers);
                        printf("\033[1;32mPassengers added to the waiting list.\033[0m\n");
                        fclose(file);
                        return; // Exit the function after adding to waiting list
                    }
					} else 
					{
                        printf("Invalid choice.\n");
                    }
                }
            }

            // Deduct seats and update the train details file
            FILE *tempFile = fopen("temp_train_details.txt", "w");
            if (tempFile == NULL) {
                printf("\033[1;31mError: Unable to open temp file\033[0m\n");
                fclose(file);
                return;
            }
            rewind(file); // Reset file pointer to beginning
			char line[256];
            while (fgets(line, sizeof(line), file)) 
			{
                char tempTrainNo[6];
                sscanf(line, "%5[^|]", tempTrainNo);

                if (strcmp(tempTrainNo, trainNo) != 0) 
				{
                    fprintf(tempFile, "%s", line);
                } else 
				{
                    fprintf(tempFile, "%s|%s|%s|%s|%s|%s|%d|%d|%d|%d|%d|%d|%d\n",
                            train.no, train.name, train.origin, train.destination, train.date, train.time,
                            train.class1A, train.class2A, train.class3A, train.classSL, train.classCC,
                            train.class2S, train.classLadies);
                }
            }

            fclose(file);
            fclose(tempFile);

            remove("train_details.txt");
            rename("temp_train_details.txt", "train_details.txt");

            float tax = 0.05 * (numPassengers * pricePerSeat);
            float totalAmounts = tax + (numPassengers * pricePerSeat);
			clearScreen();
            printf("\033[1;33mPrice per seat: %.2f\033[0m\n\n", pricePerSeat);
            printf("\033[1;33mTAX AMOUNT: %.2f\033[0m\n", tax);
            processPayment(totalAmounts, username, loggedInPassword, trainNo, trainName, origin, destination, date, time, classChoice, selectedSeats, passengers, numPassengers, mobileNumber);
        }
    }

    if (!found) 
	{
        printf("\033[1;31mTrain number %s not found\033[0m\n", trainNo);
    }

    fclose(file);
}

int isSeatAvailable(char *trainNo, char *classChoice, char *seat) {
    char filename[20];
    snprintf(filename, sizeof(filename), "%s_%s_seats.txt", trainNo, classChoice);

    FILE *file = fopen(filename, "r");
    if (file == NULL) 
	{
        return 0; // File not found or unable to open
    }

    char availableSeat[6];

    while (fscanf(file, "%s", availableSeat) != EOF) 
	{
        if (strcmp(availableSeat, seat) == 0) 
		{
            fclose(file);
            return 1; // Seat found
        }
    }

    fclose(file);
    return 0; // Seat not found
}

void addToWaitingList(char *trainNo, char *classChoice, char mobileNumber[], int numPassengers) 
{
    char filename[50];
    snprintf(filename, sizeof(filename), "%s_%s_waiting_list.txt", trainNo, classChoice);

    FILE *file = fopen(filename, "a+");
    if (file == NULL) 
	{
        printf("\033[1;31mError: Unable to open waiting list file\033[0m\n");
        return;
    }

    int waitListNumber = 1;
    char line[100];
    while (fgets(line, sizeof(line), file)) 
	{
        waitListNumber++;
    }

    for (int i = 0; i < numPassengers; i++) 
	{
        char waitListTicket[10];
        snprintf(waitListTicket, sizeof(waitListTicket), "%s%02dWL", classChoice, waitListNumber + i);
        fprintf(file, "%d|%s|%s|%s|%s\n", waitListNumber + i, trainNo, classChoice, waitListTicket, mobileNumber);
        printf("\033[1;32mPassenger added to the waiting list with ticket number %s\033[0m\n", waitListTicket);
    }

    fclose(file);
}

void displayAvailableSeats(char *trainNo, char *classChoice, int numPassengers) 
{
    char filename[50];
    snprintf(filename, sizeof(filename), "%s_%s_seats.txt", trainNo, classChoice);

    FILE *file = fopen(filename, "r");
    if (file == NULL) 
	{
        printf("\033[1;31mError: Unable to open seats file\033[0m\n");
        return;
    }

    printf("\n\033[1;36mAvailable seats in class %s:\033[0m\n", classChoice);
    char seat[6];
    while (fscanf(file, "%s", seat) != EOF) 
	{
        printf("%s ", seat);
    }
    printf("\n");

    fclose(file);
}



void clearScreen() 
{
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
}

void removeSelectedSeats(char *trainNo, char *classChoice, char selectedSeats[][6], int numSelectedSeats) 
{
    char filename[20];
    snprintf(filename, sizeof(filename), "%s_%s_seats.txt", trainNo, classChoice);

    FILE *file = fopen(filename, "r");
    if (file == NULL) 
	{
        printf("\033[1;31mError: Unable to open file %s\033[0m\n", filename);
        return;
    }

    char seat[6];
    int found;

    // Create a temporary file to store remaining seats
    FILE *tempFile = fopen("temp_seats.txt", "w");
    if (tempFile == NULL) 
	{
        printf("\033[1;31mError: Unable to create temporary file\033[0m\n");
        fclose(file);
        return;
    }

    while (fscanf(file, "%s", seat) != EOF) 
	{
        found = 0;
        for (int i = 0; i < numSelectedSeats; i++) 
		{
            if (strcmp(seat, selectedSeats[i]) == 0) 
			{
                found = 1;
                break;
            }
        }
        if (!found) 
		{
            fprintf(tempFile, "%s\n", seat);
        }
    }

    fclose(file);
    fclose(tempFile);

    // Replace the original file with the temporary file
    remove(filename);
    rename("temp_seats.txt", filename);

    // Update the count of available seats in the train details file
    char trainDetailsFilename[20];
    FILE *trainDetailsFile = fopen("train_details.txt", "r");
    if (trainDetailsFile == NULL) 
	{
        printf("\033[1;31mError: Unable to open file %s\033[0m\n", trainDetailsFilename);
        return;
    }

    char tempTrainDetailsFilename[20];
    snprintf(tempTrainDetailsFilename, sizeof(tempTrainDetailsFilename), "temp_%s_details.txt", trainNo);
    FILE *tempTrainDetailsFile = fopen(tempTrainDetailsFilename, "w");
    if (tempTrainDetailsFile == NULL) 
	{
        printf("\033[1;31mError: Unable to create temporary file\033[0m\n");
        fclose(trainDetailsFile);
        return;
    }

    char line[MAX_LINE_LEN];
    while (fgets(line, sizeof(line), trainDetailsFile)) 
	{
        struct Train train;
        if (sscanf(line, "%5[^|]|%49[^|]|%49[^|]|%49[^|]|%10[^|]|%5[^|]|%d|%d|%d|%d|%d|%d|%d", 
			train.no, train.name, train.origin, train.destination, train.date, train.time, 
            &train.class1A, &train.class2A, &train.class3A, &train.classSL, &train.classCC, 
            &train.class2S, &train.classLadies) == 13) 
			{

            // Update the count of available seats for the chosen class
            if (strcmp(classChoice, "1A") == 0) {
                train.class1A -= numSelectedSeats;
            } 
			else if (strcmp(classChoice, "2A") == 0) 
			{
                train.class2A -= numSelectedSeats;
            } 
			else if (strcmp(classChoice, "3A") == 0) 
			{
                train.class3A -= numSelectedSeats;
            } 
			else if (strcmp(classChoice, "SL") == 0) 
			{
                train.classSL -= numSelectedSeats;
            } 
			else if (strcmp(classChoice, "CC") == 0) 
			{
                train.classCC -= numSelectedSeats;
            } 
			else if (strcmp(classChoice, "2S") == 0) 
			{
                train.class2S -= numSelectedSeats;
            } 		
			else if (strcmp(classChoice, "Ladies") == 0) 
			{
                train.classLadies -= numSelectedSeats;
            }
        }

        // Write the updated train details to the temporary file
        fprintf(tempTrainDetailsFile, "%s|%s|%s|%s|%s|%s|%d|%d|%d|%d|%d|%d|%d\n", 
            train.no, train.name, train.origin, train.destination, train.date, train.time, 
            train.class1A, train.class2A, train.class3A, train.classSL, train.classCC, 
            train.class2S, train.classLadies);
    }

    fclose(trainDetailsFile);
    fclose(tempTrainDetailsFile);

    // Replace the original train details file with the temporary file
    remove(trainDetailsFilename);
    rename(tempTrainDetailsFilename, trainDetailsFilename);
}

int countAvailableSeats(char *trainNo, char *classChoice) 
{
    char filename[20];
    snprintf(filename, sizeof(filename), "%s_%s_seats.txt", trainNo, classChoice);

    FILE *file = fopen(filename, "r");
    if (file == NULL) 
	{
        return 0; // File not found or unable to open
    }

    int count = 0;
    char seat[6];

    while (fscanf(file, "%s", seat) != EOF) 
	{
        count++;
    }

    fclose(file);
    return count;
}

void trainBookingSystem(  char *username,char *loggedInPassword) 
{
    char origin[MAX_CITY_NAME_LEN];
    char destination[MAX_CITY_NAME_LEN];
    char date[MAX_DATE_LEN];

    clearScreen();
    printf("\n\033[1;36mTrain Booking System\033[0m\n");
    printf("Enter origin city: ");
    scanf("%s", origin);
    printf("Enter destination city: ");
    scanf("%s", destination);
    printf("Enter date of travel (YYYY-MM-DD): ");
    scanf("%s", date);

    displayAvailableTrains(origin, destination, date,username,loggedInPassword);
}

void displayAvailableTrains(char *origin, char *destination, char *date,char *username,char *loggedInPassword) 
{
    clearScreen();
    FILE *file = fopen("train_details.txt", "r");
    if (file == NULL) 
	{
        printf("\033[1;31mError: Unable to open file\033[0m\n");
        return;
    }

    char line[MAX_LINE_LEN];
    int foundGivenDate = 0;
    int foundLaterDate = 0;
    char printedTrains[100][6]; // Array to store printed train numbers
    int printedCount = 0;

    // Print table headers for trains on the given date
    printf("\n\033[1;36mAvailable Trains for %s to %s on %s:\n", origin, destination, date);
    printf("------------------------------------------------------------------------------------\n");
    printf("| Train No. | Train Name        | Origin    | Destination | Date       | Time       |\n");
    printf("------------------------------------------------------------------------------------\n");

    while (fgets(line, sizeof(line), file)) 
	{
        struct Train train;

        // Ensure correct parsing of the line
        if (sscanf(line, "%5[^|]|%49[^|]|%49[^|]|%49[^|]|%10[^|]|%5[^|]", train.no, train.name, train.origin, train.destination, train.date, train.time) == 6) 
		{
            // Check if train matches the given origin, destination, and date
            int originComparison = strcasecmp(train.origin, origin);
            int destinationComparison = strcasecmp(train.destination, destination);
            int dateComparison = strcmp(train.date, date);

            if (originComparison == 0 && destinationComparison == 0) 
			{
                if (dateComparison == 0) 
				{
                    foundGivenDate = 1;

                    // Check if train number is already printed
                    int alreadyPrinted = 0;
                    for (int i = 0; i < printedCount; i++) 
					{
                        if (strcmp(train.no, printedTrains[i]) == 0) 
						{
                            alreadyPrinted = 1;
                            break;
                        }
                    }
                    if (!alreadyPrinted) 
					{
                        printf("| %-10s| %-18s| %-10s| %-12s| %-11s| %-10s |\n", train.no, train.name, train.origin, train.destination, train.date, train.time);
                        strcpy(printedTrains[printedCount], train.no); // Store printed train number
                        printedCount++;
                    }
                } 
				else if (dateComparison > 0) 
				{
                    foundLaterDate = 1;
                }
            }
        }
    }

    printf("------------------------------------------------------------------------------------\n");
    if (!foundGivenDate) 
	{
        printf("\033[1;31mNo trains found for the given date.\033[0m\n");
    }

    fclose(file);

    if (foundLaterDate)
	{
        // Print table headers for trains with later dates
        printf("\n\033[1;36mTrains with later dates for %s to %s:\n", origin, destination);
        printf("------------------------------------------------------------------------------------\n");
        printf("| Train No. | Train Name        | Origin    | Destination | Date       | Time       |\n");
        printf("------------------------------------------------------------------------------------\n");

        file = fopen("train_details.txt", "r");
        if (file == NULL) 
		{
            printf("\033[1;31mError: Unable to open file\033[0m\n");
            return;
        }

        while (fgets(line, sizeof(line), file)) 
		{
            struct Train train;

            // Ensure correct parsing of the line
            if (sscanf(line, "%5[^|]|%49[^|]|%49[^|]|%49[^|]|%10[^|]|%5[^|]", train.no, train.name, train.origin, train.destination, train.date, train.time) == 6) 
			{
                // Check if train matches the given origin, destination, and later date
                int originComparison = strcasecmp(train.origin, origin);
                int destinationComparison = strcasecmp(train.destination, destination);
                int dateComparison = strcmp(train.date, date);

                if (originComparison == 0 && destinationComparison == 0 && dateComparison > 0) 
				{
                    printf("| %-10s| %-18s| %-10s| %-12s| %-11s| %-10s |\n", train.no, train.name, train.origin, train.destination, train.date, train.time);
                }
            }
        }

        printf("------------------------------------------------------------------------------------\n");
        fclose(file);
    }

    // Ask user if they want to book tickets
    char bookChoice;
    printf("\nDo you want to book tickets? (Y/N): ");
    scanf(" %c", &bookChoice);
    if (toupper(bookChoice) == 'N') 
	{
        printf("Exiting...\n");
        exit(0);
    } 
	else if (toupper(bookChoice) == 'Y') 
	{
        char trainNo[6];
        printf("\nEnter the train number to book tickets: ");
        scanf("%s", trainNo);
        bookTicket(trainNo, origin, destination, date,username,loggedInPassword);

    } 
	else 
	{
        printf("\033[1;31mInvalid choice\033[0m\n");
        
    }
}



