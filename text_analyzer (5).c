#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 20
#define LABEL_SIZE 30
#define CONTENT_SIZE 200

struct TextEntry
{
    char label[LABEL_SIZE];
    char content[CONTENT_SIZE];
    int wordCount;
    int vowelCount;
    int consonantCount;
    int digitCount;
};

void readLine(char text[], int size)
{
    if (fgets(text, size, stdin) != NULL)
        text[strcspn(text, "\n")] = '\0';
}

void analyzeText(struct TextEntry *entry)
{
    int inWord = 0;

    entry->wordCount = 0;
    entry->vowelCount = 0;
    entry->consonantCount = 0;
    entry->digitCount = 0;

    for (int i = 0; entry->content[i] != '\0'; i++)
    {
        unsigned char ch = (unsigned char)entry->content[i];

        if (isspace(ch))
            inWord = 0;
        else if (!inWord)
        {
            entry->wordCount++;
            inWord = 1;
        }

        if (isalpha(ch))
        {
            char lower = (char)tolower(ch);

            if (lower == 'a' || lower == 'e' || lower == 'i' ||
                lower == 'o' || lower == 'u')
                entry->vowelCount++;
            else
                entry->consonantCount++;
        }
        else if (isdigit(ch))
            entry->digitCount++;
    }
}

void displaySummary(struct TextEntry entries[], int count)
{
    int highestIndex = 0;

    printf("\n================ TEXT ANALYSIS SUMMARY ================\n");
    printf("%-20s %-10s %-10s %-10s %-12s %-10s\n",
           "Label", "Characters", "Words", "Vowels",
           "Consonants", "Digits");
    printf("--------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++)
    {
        printf("%-20.20s %-10d %-10d %-10d %-12d %-10d\n",
               entries[i].label,
               (int)strlen(entries[i].content),
               entries[i].wordCount,
               entries[i].vowelCount,
               entries[i].consonantCount,
               entries[i].digitCount);

        if (entries[i].wordCount > entries[highestIndex].wordCount)
            highestIndex = i;
    }

    printf("\nEntry with the highest word count:\n");
    printf("Label: %s\n", entries[highestIndex].label);
    printf("Word count: %d\n", entries[highestIndex].wordCount);
}

int main(void)
{
    struct TextEntry entries[MAX_ENTRIES];
    int entryCount;

    printf("WORD & SENTENCE TEXT ANALYZER\n");
    printf("-----------------------------\n");

    do
    {
        printf("Enter number of text entries (1-%d): ", MAX_ENTRIES);

        if (scanf("%d", &entryCount) != 1)
        {
            printf("Invalid input. Please enter a number.\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
                ;
            entryCount = 0;
            continue;
        }

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;

    } while (entryCount < 1 || entryCount > MAX_ENTRIES);

    for (int i = 0; i < entryCount; i++)
    {
        printf("\n--- Text Entry %d ---\n", i + 1);

        printf("Enter label: ");
        readLine(entries[i].label, LABEL_SIZE);

        printf("Enter text (up to %d characters): ", CONTENT_SIZE - 1);
        readLine(entries[i].content, CONTENT_SIZE);

        analyzeText(&entries[i]);
    }

    displaySummary(entries, entryCount);
    return 0;
}
