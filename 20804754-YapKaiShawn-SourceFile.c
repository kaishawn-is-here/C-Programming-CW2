// Include header files
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Define the maximum storage capacity for keywords and article words
#define MAX_KEYWORDS 50
#define MAX_KEYWORD_LENGTH 50
#define MAX_ARTICLE_WORDS 1000
#define MAX_WORD_LENGTH 50

// Define category values for positive and negative keywords
#define POSITIVE 1
#define NEGATIVE -1


// Function 1: Read an article from a text file and split it into individual words
// Returns the total number of words, or -1 if the file cannot be opened.
int readArticle(char article[MAX_ARTICLE_WORDS][MAX_WORD_LENGTH])
{
    // Temporary array to store the complete paragraph read from the file
    char paragraph[MAX_ARTICLE_WORDS * MAX_WORD_LENGTH];

    FILE *fptr;
    int i = 0; // Tracks the current character position in the paragraph
    int j = 0; // Tracks the character position within the current word
    int totalWords = 0; // Stores the number of words extracted

    // Open article.txt in read mode
    // If the file cannot be opened, display an error and return -1
    if ((fptr = fopen("article.txt", "r")) == NULL){
        printf("File could not be opened.\n");
        return -1;
    }

    // Read paragraph from text file
    if (fgets(paragraph, sizeof(paragraph), fptr) == NULL){
        fclose(fptr);
        return 0; // Return 0 if the file is empty
    }

    // Close the file after reading its contents
    fclose(fptr);

    // Extract individual words from the paragraph
    // Continue until the end of the paragraph or the maximum word capacity is reached
    while (paragraph[i] != '\0' && totalWords < MAX_ARTICLE_WORDS){

        // Check whether the current character is a letter or digit
        if (isalnum((unsigned char)paragraph[i])){
            j = 0;

            // Store consecutive letters and digits as one word
            while (isalnum((unsigned char)paragraph[i])){

                // Ensure the word does not exceed the available array space
                // One position is reserved for the null terminator '\0'
                if (j < MAX_WORD_LENGTH - 1){
                    article[totalWords][j] = paragraph[i];
                    j++;
                }

                i++;
            }

            // Add a null terminator to mark the end of the extracted word
            article[totalWords][j] = '\0';

            // Move to the next available word in the article array
            totalWords++;
        }
        else{
            // Ignore spaces, punctuation and other non-alphanumeric characters
            i++;
        }
    }

    // Return the total number of words extracted from the paragraph
    return totalWords;
}


// Function 2: Store the predefined keywords and their sentiment categories
// Returns the total number of keywords stored in the dictionary.
int retrieveDictionary(char dictionary[MAX_KEYWORDS][MAX_KEYWORD_LENGTH], int category[MAX_KEYWORDS])
{
    // Store positive financial keywords in the dictionary
    strcpy(dictionary[0], "growth");
    strcpy(dictionary[1], "profit");
    strcpy(dictionary[2], "strong");
    strcpy(dictionary[3], "increase");
    strcpy(dictionary[4], "record");
    strcpy(dictionary[5], "improved");

    // Store negative financial keywords in the dictionary
    strcpy(dictionary[6], "decline");
    strcpy(dictionary[7], "loss");
    strcpy(dictionary[8], "weak");
    strcpy(dictionary[9], "risk");
    strcpy(dictionary[10], "shortage");
    strcpy(dictionary[11], "impairment");

    // Assign positive category
    for (int i = 0; i < 6; i++){
        category[i] = POSITIVE;
    }

    // Assign negative category
    for (int i = 6; i < 12; i++){
        category[i] = NEGATIVE;
    }

    // Return the number of keywords stored in the dictionary
    return 12;
}


// Function 3: Convert all article words into lowercase
// This allows keyword matching to be case-insensitive.
void toLowerCase(char article[MAX_ARTICLE_WORDS][MAX_WORD_LENGTH], int totalWords)
{
    // Loop through every word stored in the article array
    for (int i = 0; i < totalWords; i++){

        // Start from the first character of the current word
        int j = 0;

        // Continue until the end of the current word is reached
        while (article[i][j] != '\0'){

            // Convert the current character into lowercase
            article[i][j] = tolower((unsigned char)article[i][j]);
            j++;
        }
    }
}


// Function 4: Determine whether an article word matches a dictionary keyword
// Returns 1 if a match is found, otherwise returns 0.
int isKeywordMatch(char articleWord[], char keyword[])
{
    // Check for an exact match between the article word and dictionary keyword
    if (strcmp(articleWord, keyword) == 0){
        return 1;
    }

    // Check for a plural match where the article word ends with an additional 's'
    if (strlen(articleWord) == strlen(keyword) + 1){

        // Check whether the keyword matches the beginning of the article word and the final character is 's'
        if (strncmp(articleWord, keyword, strlen(keyword)) == 0 && articleWord[strlen(keyword)] == 's'){
            return 1;
        }
    }

    // Return 0 if neither an exact nor plural match is found
    return 0;
}


// Function 5: Count how many times each dictionary keyword appears in the article
void countKeywordsInArticle(char articleWord[MAX_ARTICLE_WORDS][MAX_WORD_LENGTH],
                            int totalWords,
                            char dictionary[MAX_KEYWORDS][MAX_KEYWORD_LENGTH],
                            int totalKeywords,
                            int count[MAX_KEYWORDS])
{
    // Loop through every word extracted from the article
    for (int i = 0; i < totalWords; i++){

        // Compare the current article word with every dictionary keyword
        for (int j = 0; j < totalKeywords; j++){

            // Call isKeywordMatch() to check whether the two words match
            if (isKeywordMatch(articleWord[i], dictionary[j])){

                // Increase the occurrence count of the matching keyword
                count[j]++;

                // Stop searching because each article word can only match one keyword
                break;
            }
        }
    }
}


// Function 6: Calculate keyword frequencies and overall sentiment statistics
// Pointer parameters are used to return P, N and S to the main() function.
void computeStatistics(int count[MAX_KEYWORDS],
                       int category[MAX_KEYWORDS],
                       int totalKeywords,
                       int totalWords,
                       double frequency[MAX_KEYWORDS],
                       int *P,
                       int *N,
                       double *S)
{
    // Initialise positive and negative keyword totals
    *P = 0;
    *N = 0;

    // Calculate the percentage frequency of each keyword
    for (int i = 0; i < totalKeywords; i++){

        // Calculate keyword frequency
        if (totalWords > 0){
            frequency[i] = (double)count[i] / totalWords * 100.0;
        }

        // Avoid division by zero if the article contains no words
        else{
            frequency[i] = 0.0;
        }

        // Calculate positive and negative keyword totals
        if (category[i] == POSITIVE){
            *P += count[i];
        }
        else if (category[i] == NEGATIVE){
            *N += count[i];
        }
    }

    // Calculate the net sentiment score
    if (*P + *N == 0){
        *S = 0.0;
    }
    else{
        *S = (double)(*P - *N) / (*P + *N);
    }
}


// Function 7: Sort keyword results in descending order using bubble sort
// Keywords with higher occurrence counts are placed before lower counts.
void sortResults(int totalKeywords,
                 char dictionary[MAX_KEYWORDS][MAX_KEYWORD_LENGTH],
                 int category[MAX_KEYWORDS],
                 int count[MAX_KEYWORDS],
                 double frequency[MAX_KEYWORDS])
{
    // Temporary variables used to swap keyword information
    char tempDictionary[MAX_KEYWORD_LENGTH];
    int tempCategory;
    int tempCount;
    double tempFrequency;

    // Flag indicates whether any swapping occurred during a pass
    int swapped = 1;

    // Repeat sorting passes until no more swaps are required
    while (swapped){
        swapped = 0;

        // Compare adjacent elements, starting from the end of the array
        for (int i = totalKeywords - 1; i > 0; i--) {

            // Swap when the current keyword has a higher count than the previous one
            if (count[i] > count[i - 1]){

                // Swap keyword names
                strcpy(tempDictionary, dictionary[i]);
                strcpy(dictionary[i], dictionary[i - 1]);
                strcpy(dictionary[i - 1], tempDictionary);

                // Swap sentiment categories
                tempCategory = category[i];
                category[i] = category[i - 1];
                category[i - 1] = tempCategory;

                // Swap occurrence counts
                tempCount = count[i];
                count[i] = count[i - 1];
                count[i - 1] = tempCount;

                // Swap frequency values
                tempFrequency = frequency[i];
                frequency[i] = frequency[i - 1];
                frequency[i - 1] = tempFrequency;

                // Record that a swap occurred, so another pass will be performed
                swapped = 1;
            }
        }
    }
}


// Function 8: Display the sorted keyword results and overall sentiment statistics
void displayResults(int totalKeywords,
                    char dictionary[MAX_KEYWORDS][MAX_KEYWORD_LENGTH],
                    int category[MAX_KEYWORDS],
                    int count[MAX_KEYWORDS],
                    double frequency[MAX_KEYWORDS],
                    int totalWords,
                    int P,
                    int N,
                    double S)
{
    // Display the heading and column labels of the results table
    printf("=== FINANCIAL SENTIMENT KEYWORD RESULTS ===\n");
    printf("%-5s %-12s %-10s %-6s %13s\n", "No.", "Keyword", "Category", "Count", "Frequency (%)");
    printf("%-5s %-12s %-10s %-6s %13s\n", "---", "-------", "--------", "-----", "-------------");

    // Display each keyword's category, occurrence count and frequency
    for (int i = 0; i < totalKeywords; i++){

        // Display positive keyword results
        if (category[i] == POSITIVE){
            printf("%-5d %-12s %-10s %-8d %-11.2lf\n", i + 1, dictionary[i], "Positive", count[i], frequency[i]);
        }

        // Display negative keyword results
        else{
            printf("%-5d %-12s %-10s %-8d %-11.2lf\n", i + 1, dictionary[i], "Negative", count[i], frequency[i]);
        }
    }

    // Display the overall article and sentiment statistics
    printf("\n");
    printf("%-26s : %d\n", "Total words in article", totalWords);
    printf("%-26s : %d\n", "Positive keyword count", P);
    printf("%-26s : %d\n", "Negative keyword count", N);
    printf("%-26s : %.3lf\n", "Net sentiment score", S);

    // Classify the overall financial sentiment based on the net sentiment score
    if (S >= 0.1){
        printf("%-26s : Positive\n", "Overall tone");
    }
    else if (S <= -0.1){
        printf("%-26s : Negative\n", "Overall tone");
    }
    else{
        printf("%-26s : Neutral\n", "Overall tone");
    }
}


// Main function: Controls the execution of the financial sentiment analysis program
int main()
{
    // Declare static arrays to store article words, dictionary keywords and categories
    static char article[MAX_ARTICLE_WORDS][MAX_WORD_LENGTH];
    static char dictionary[MAX_KEYWORDS][MAX_KEYWORD_LENGTH];
    static int category[MAX_KEYWORDS];

    // Variables used to store the number of article words and dictionary keywords
    int totalWords;
    int totalKeywords;

    // Initialise keyword occurrence counts to zero
    int count[MAX_KEYWORDS] = {0};

    // Array to store the calculated frequency of each keyword
    double frequency[MAX_KEYWORDS];

    // Variables to store positive count, negative count and net sentiment score
    int P = 0;
    int N = 0;
    double S = 0.0;

    // Step 1: Read the article from article.txt and extract individual words
    totalWords = readArticle(article);

    // Stop program execution if the article file cannot be opened
    if (totalWords < 0){
        return 1;
    }

    // Step 2: Load dictionary keywords and assign their sentiment categories
    totalKeywords = retrieveDictionary(dictionary, category);

    // Step 3: Convert all article words into lowercase for consistent matching
    toLowerCase(article, totalWords);

    // Step 4: Count the occurrences of dictionary keywords in the article
    countKeywordsInArticle(article, totalWords, dictionary, totalKeywords, count);

    // Step 5: Calculate keyword frequencies and overall sentiment statistics
    computeStatistics(count, category, totalKeywords, totalWords, frequency, &P, &N, &S);

    // Step 6: Sort keyword results in descending order according to their counts
    sortResults(totalKeywords, dictionary, category, count, frequency);

    // Step 7: Display the sorted keyword table and overall sentiment summary
    displayResults(totalKeywords, dictionary, category, count, frequency, totalWords, P, N, S);

    // End of program
    return 0;
}
