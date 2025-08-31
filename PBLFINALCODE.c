#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOGS 30
#define MAX_LOG_LENGTH 200

char stack[MAX_LOGS][MAX_LOG_LENGTH];
int top = -1;

struct user {
    char name[100];
    char username[20];
    char password[15];
};

char *quotes[] = {
    "\"This too shall pass.\"",
    "\"Every emotion is valid.\"",
    "\"You're doing better than you think.\"",
    "\"Progress is progress.\"",
    "\"Take one day at a time.\""
};
int quoteCount = 5;

time_t lastEntryTime = 0;

void push(char moodLog[]) {
    if (top < MAX_LOGS - 1) {
        top++;
        strcpy(stack[top], moodLog);
        printf("[STACK] Mood pushed to stack for Day %d.\n\n", top + 1);
    }
}

void pop() {
    if (top >= 0) {
        printf("[STACK] Mood popped from stack: %s\n", stack[top]);
        top--;
    } else {
        printf("[STACK] Stack is empty.\n");
    }
}

void displayStack() {
    if (top == -1) {
        printf("\nNo mood logs recorded.\n");
        return;
    }

    printf("\nStored Mood Logs:\n");
    for (int i = 0; i <= top; i++) {
        printf("Day %2d : %s\n", i + 1, stack[i]);
    }
}

void saveMoodToFile(int day, char moodLog[]) {
    FILE *fp = fopen("mood_log.txt", "a");
    if (!fp) {
        printf("Error opening mood log file.\n");
        return;
    }
    fprintf(fp, "Day %2d : %s\n", day, moodLog);
    fclose(fp);
}

void saveLastEntryTime() {
    FILE *fp = fopen("last_entry_time.txt", "w");
    if (!fp) {
        printf("Error saving last entry time.\n");
        return;
    }
    fprintf(fp, "%ld", (long)lastEntryTime);
    fclose(fp);
}

int loadLastEntryTime() {
    FILE *fp = fopen("last_entry_time.txt", "r");
    if (!fp) return 0;

    long storedTime = 0;
    fscanf(fp, "%ld", &storedTime);
    fclose(fp);

    lastEntryTime = (time_t)storedTime;
    return 1;
}

int canEnterMood(int currentDay) {
    if (currentDay == 0 && lastEntryTime == 0) return 1;  // Day 1 entry allowed on first login

    time_t currentTime = time(NULL);
    double secondsPassed = difftime(currentTime, lastEntryTime);

    if (secondsPassed >= 24 * 3600) return 1;

    int hoursLeft = (int)((24 * 3600 - secondsPassed) / 3600) + 1;
    printf("\nYou must wait %d more hour(s) before entering today's mood.\n", hoursLeft);
    return 0;
}

void printCalendarProgress(int currentDay) {
    printf("\nMood Tracking Calendar Progress:\n");
    for (int i = 0; i < MAX_LOGS; i++) {
        if (i < currentDay) printf("[%2d:#] ", i + 1);
        else printf("[%2d: ] ", i + 1);
        if ((i + 1) % 10 == 0) printf("\n");
    }
    printf("\n");
}

int main() {
    struct user user;
    char enteredUsername[20], enteredPassword[20];

    printf("\nWelcome to Your Digital Sigmunt Freud\n===================\n");

    printf("\nCreate your profile:\n");
    printf("Name: ");
    fgets(user.name, sizeof(user.name), stdin);
    user.name[strcspn(user.name, "\n")] = 0;

    printf("Username: ");
    scanf("%s", user.username);
    printf("Password: ");
    scanf("%s", user.password);

    do {
        printf("\nLogin:\nUsername: ");
        scanf("%s", enteredUsername);
        printf("Password: ");
        scanf("%s", enteredPassword);

        if (strcmp(user.username, enteredUsername) != 0 || strcmp(user.password, enteredPassword) != 0) {
            printf("Invalid login. Try again.\n");
        }
    } while (strcmp(user.username, enteredUsername) != 0 || strcmp(user.password, enteredPassword) != 0);

    printf("\nWelcome, %s!\n", user.name);

    loadLastEntryTime();

    for (int day = top + 1; day < MAX_LOGS;) {
        if (!canEnterMood(day)) {
            printf("Please try again later.\n");
            break;
        }

        int choice;
        char moodLog[MAX_LOG_LENGTH];

        printf("\nEnter 1: for Positive Moods\n");
        printf("Enter 2: for Negative Moods\n");
        printf("Enter 3: for Neutral Mood\n");
        printf("Enter 4: for Complex Mood\n");
        printf("Enter 5: for Mood Swings\n");
        printf("\nEnter the choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                printf("It's great to hear you're in such a positive mood! Can you explain it more?\n\n");
                int positive;
                printf("Please Enter 1: for Happy\n");
                printf("Please Enter 2: for Confident\n");
                printf("Please Enter 3: for Calm\n");
                printf("\nEnter your positive mood: ");
                scanf("%d", &positive);
                switch (positive) {
                    case 1:
                        strcpy(moodLog, "User is happy. A cheerful or content emotional state, often accompanied by feelings of joy or satisfaction.");
                        push(moodLog);
                        printf("You can capture your happy moments by:\n 1: Journal your day.\n 2: Take pictures.\n 3: Embrace the joy.\n");
                        break;
                    case 2:
                        strcpy(moodLog, "User is confident. A mood of self-assurance, belief in one's abilities or decisions.");
                        push(moodLog);
                        printf("Suggestions:\n 1: Keep your mindset strong.\n 2: Believe in yourself.\n 3: Reflect on past successes.\n");
                        break;
                    case 3:
                        strcpy(moodLog, "User is calm. A peaceful and relaxed emotional state.");
                        push(moodLog);
                        printf("Suggestions:\n 1: Deep breaths.\n 2: Let go of stress.\n 3: Enjoy quiet moments.\n");
                        break;
                    default:
                        printf("Invalid selection.\n");
                        continue;
                }
                break;
            }

            case 2: {
                printf("It is okay to feel a little negative sometimes in life.\n\n");
                int negative;
                printf("Please Enter 1: for Sad\n");
                printf("Please Enter 2: for Stressed\n");
                printf("Please Enter 3: for Angry\n");
                printf("\nEnter your negative mood: ");
                scanf("%d", &negative);
                switch (negative) {
                    case 1:
                        strcpy(moodLog, "User is sad. Take time to feel, talk to someone, and focus on something comforting.");
                        push(moodLog);
                        printf("Suggestions:\n 1: Acknowledge your sadness.\n 2: Talk it out.\n 3: Comfort activities help.\n");
                        break;
                    case 2:
                        strcpy(moodLog, "User is stressed. Take breaks, breathe, and divide tasks.");
                        push(moodLog);
                        printf("Suggestions:\n 1: Stretch or walk.\n 2: Deep breathing.\n 3: Break work into steps.\n");
                        break;
                    case 3:
                        strcpy(moodLog, "User is angry. Breathe, pause, and identify triggers.");
                        push(moodLog);
                        printf("Suggestions:\n 1: Calm down first.\n 2: Step away.\n 3: Understand your triggers.\n");
                        break;
                    default:
                        printf("Invalid selection.\n");
                        continue;
                }
                break;
            }

            case 3:
                strcpy(moodLog, "User is in a neutral mood. A stable emotional state.");
                push(moodLog);
                printf("Suggestions:\n 1: Do small enjoyable tasks.\n 2: Focus on the moment.\n 3: Stay balanced.\n");
                break;

            case 4:
                strcpy(moodLog, "User is in a complex mood. A mixture of different emotions.");
                push(moodLog);
                printf("Suggestions:\n 1: Journal your feelings.\n 2: Reflect calmly.\n 3: Practice mindfulness.\n");
                break;

            case 5:
                strcpy(moodLog, "User has mood swings. Breathe, check triggers, rest.");
                push(moodLog);
                printf("Suggestions:\n 1: Practice self-awareness.\n 2: Maintain health.\n 3: Track your triggers.\n");
                break;

            default:
                printf("Invalid mood choice.\n");
                continue;
        }

        saveMoodToFile(day + 1, moodLog);
        lastEntryTime = time(NULL);
        saveLastEntryTime();

        printf("\nQuote of the Day: %s\n", quotes[day % quoteCount]);

        printCalendarProgress(day + 1);

        printf("[STACK] Pop last mood? (1 = Yes, 0 = No): ");
        int popChoice;
        scanf("%d", &popChoice);
        if (popChoice == 1) pop();

        day++;
    }

    if (top + 1 == MAX_LOGS) {
        printf("\n Congrats %s! You've completed the 30-day mood journey! \n", user.name);
        displayStack();
    }

    return 0;
}
