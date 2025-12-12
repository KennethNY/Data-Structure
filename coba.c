// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <ctype.h>

// #define ALPHABET_SIZE 26

// struct TrieNode {
//     struct TrieNode *children[ALPHABET_SIZE];
//     char *description;
//     int isEndOfWord;
// };

// struct TrieNode *getNode() {
//     struct TrieNode *node = (struct TrieNode *)malloc(sizeof(struct TrieNode));
//     node->isEndOfWord = 0;
//     node->description = NULL;
//     for (int i = 0; i < ALPHABET_SIZE; i++) {
//         node->children[i] = NULL;
//     }
//     return node;
// }

// struct TrieNode *searchNode(struct TrieNode *root, const char *key) {
//     struct TrieNode *current = root;
//     int length = strlen(key);
//     for (int i = 0; i < length; i++) {
//         int index = tolower(key[i]) - 'a';
//         if (!current->children[index]) {
//             return NULL;
//         }
//         current = current->children[index];
//     }
//     if (current != NULL && current->isEndOfWord) {
//         return current;
//     }
//     return NULL;
// }


// void insert(struct TrieNode *root, const char *key, const char *description) {
//     struct TrieNode *current = root;
//     int length = strlen(key);
//     for (int i = 0; i < length; i++) {
//         int index = tolower(key[i]) - 'a';
//         if (!current->children[index]) {
//             current->children[index] = getNode();
//         }
//         current = current->children[index];
//     }
//     current->isEndOfWord = 1;
//     current->description = strdup(description);
// }

// void search(struct TrieNode *root, const char *key) {
//     struct TrieNode *current = root;
//     int length = strlen(key);
//     for (int i = 0; i < length; i++) {
//         int index = tolower(key[i]) - 'a';
//         if (!current->children[index]) {
//             printf("There is no word \"%s\" in the dictionary.\n", key);
//             return;
//         }
//         current = current->children[index];
//     }
//     if (current != NULL && current->isEndOfWord) {
//         printf("Slang word: %s\nDescription: %s\n", key, current->description);
//     }
// }

// void displayPrefixWords(struct TrieNode *root, const char *prefix, char *buffer, int depth) {
//     if (root->isEndOfWord) {
//         buffer[depth] = '\0';
//         printf("%s\n", buffer);
//     }
//     for (int i = 0; i < ALPHABET_SIZE; i++) {
//         if (root->children[i]) {
//             buffer[depth] = i + 'a';
//             displayPrefixWords(root->children[i], prefix, buffer, depth + 1);
//         }
//     }
// }

// void displayAllWords(struct TrieNode *root, char *buffer, int depth) {
//     if (root->isEndOfWord) {
//         buffer[depth] = '\0';
//         printf("%s\n", buffer);
//     }
//     for (int i = 0; i < ALPHABET_SIZE; i++) {
//         if (root->children[i]) {
//             buffer[depth] = i + 'a';
//             displayAllWords(root->children[i], buffer, depth + 1);
//         }
//     }
// }

// int countWords(const char *str) {
//     int count = 0;
//     int inWord = 0;
//     while (*str) {
//         if (isspace(*str)) {
//             inWord = 0;
//         } else if (!inWord) {
//             inWord = 1;
//             count++;
//         }
//         str++;
//     }
//     return count;
// }


// int main() {
//     struct TrieNode *root = getNode();
//     int choice;
//     char slang[100], description[100];

//     do {
//         printf("\n1. Release a new slang word\n");
//         printf("2. Search a slang word\n");
//         printf("3. View all slang words starting with a certain prefix word\n");
//         printf("4. View all slang words\n");
//         printf("5. Exit\n");
//         printf("Enter your choice: ");
//         scanf("%d", &choice);

//         switch (choice) {
//             case 1:
//                 printf("Input a new slang word [Must be more than 1 character and contains no space]: ");
//                 do {
//                     scanf("%s", slang);
//                     if (strlen(slang) <= 1 || strchr(slang, ' ')) {
//                         printf("Input a new slang word [Must be more than 1 character and contains no space]: ");
//                     }
//                 } while (strlen(slang) <= 1 || strchr(slang, ' '));
    
//                 printf("Input a new slang word description [Must be more than 2 words]: ");
//                 do {
//                     scanf(" %[^\n]s", description);
//                     if (countWords(description) <= 2) {
//                         printf("Input a new slang word description [Must be more than 2 words]: ");
//                     }
//                 } while (countWords(description) <= 2);
    
//                 insert(root, slang, description);
//                 printf("Successfully released new slang word.\n");
//                 break;
 
//             case 2:
//                 printf("Input a slang word to be searched [Must be more than 1 characters and contains no space]: ");
//                 scanf("%s", slang);
//                 struct TrieNode *foundNode = searchNode(root, slang);
//                 if (foundNode) {
//                 printf("Slang word: %s\nDescription: %s\n", slang, foundNode->description);
//                 } else {
//                     printf("There is no word \"%s\" in the dictionary.\n", slang);
//                 }
//                 break;  
//             case 3:
//                 printf("Input a prefix to be searched: ");
//                 scanf("%s", slang);
//                 printf("Words starts with \"%s\":\n", slang);
//                 displayPrefixWords(root, slang, slang, 0);
//                 break;
//             case 4:
//                 printf("List of all slang words in the dictionary:\n");
//                 displayAllWords(root, slang, 0);
//                 break;
//             case 5:
//                 printf("Thank you... Have a nice day :)\n");
//                 break;
//             default:
//                 printf("Invalid choice. Please enter a number between 1 and 5.\n");
//         }
//     } while (choice != 5);

//     return 0;
// }

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

struct data {
    char *description;
    struct data *child[256];
    int endOfWord;
};

struct data *newNode(){
    struct data *temp=(struct data *)malloc(sizeof(struct data));
    temp->endOfWord=0;
    temp->description=NULL;
    for (int i=0; i<256; i++){
        temp->child[i]=NULL;
    }
    return temp;
}

struct data *searchNode(struct data *root, const char *slang) {
    struct data *curr=root;
    int length=strlen(slang);
    for (int i = 0; i < length; i++) {
        int index = tolower(slang[i]) - 'a';
        if (!curr->child[index]) {
            return NULL;
        }
        curr = curr->child[index];
    }
    if (curr!=NULL && curr->endOfWord) {
        return curr;
    }
    return NULL;
}

void insert(struct data *root,char slang[], char desc[]) {
    struct data *curr=root;
    int length=strlen(slang);
    for (int i = 0; i < length; i++) {
        int index=tolower(slang[i]) - 'a';
        if (!curr->child[index]) {
            curr->child[index]=newNode();
        }
        curr=curr->child[index];
    }
    curr->endOfWord=1;
    strcpy(curr->description,desc);
}



void search(struct data *root, const char *slang) {
    struct data *curr=root;
    int length=strlen(slang);
    for (int i=0; i<length; i++) {
        int index=tolower(slang[i]) - 'a';
        if (!curr->child[index]) {
            printf("There is no word \"%s\" in the dictionary.\n", slang);
            return;
        }
        curr=curr->child[index];
    }
    if (curr!=NULL && curr->endOfWord) {
        printf("Slang word: %s\n", slang);
        printf("Description: %s\n", curr->description);
    }
}



void getPrefixSlang(struct data *root, const char *prefix, char *buffer, int depth) {
    if (root->endOfWord){
        buffer[depth] = '\0';
        printf("%s\n", buffer);
    }
    for (int i=0; i<256; i++){
        if (root->child[i]){
            buffer[depth] = i + 'a';
            getPrefixSlang(root->child[i], prefix, buffer, depth+1);
        }
    }
}

void viewAll(struct data *root, char *buffer, int depth) {
    if (root->endOfWord){
        buffer[depth] = '\0';
        printf("%s\n", buffer);
    }
    for (int i=0; i<256; i++) {
        if (root->child[i]){
            buffer[depth] = i + 'a';
            viewAll(root->child[i], buffer, depth+1);
        }
    }
}





void clearScreen(){
    #ifdef _WIN32
        system("COLOR");
        printf ("\e[1;1H\e[2J");
    #else
        printf ("\e[1;1H\e[2J");
    #endif
}

void universalSleep(int milliseconds) {
    #ifdef _WIN32
        Sleep(milliseconds);
    #else
        usleep(milliseconds * 1000);
    #endif
}

void typingAnimation(char s[]){
    for (int i=0; i<strlen(s); i++){
        printf ("%c", s[i]);fflush(stdout);
        universalSleep(100);
    }
    printf ("\n");
}

void forceEnter(){
    typingAnimation("Press enter to continue...");
    getchar();
}




void exitBoogle(){
    clearScreen();
    typingAnimation("Thank you... Have a nice day :)");
    printf ("\n");
    typingAnimation("~ Kenneth Nathanael Yuwono - 2702224061");
}

int main (){
    struct data *root=newNode();
    int input=0;
    clearScreen();
    printf ("     _______      _________    _________    _________    ___          _________\n");
    printf ("    /  ___  \\    /  ___   /   /  ___   /   /  ___   /   /  /         /  ______/\n");
    printf ("   /  /__/  /   /  /  /  /   /  /  /  /   /  /__/  /   /  /         /  /_____\n");
    printf ("  /  ___   /   /  /  /  /   /  /  /  /   /______  /   /  /         /  ______/\n");
    printf (" /  /__/  /   /  /__/  /   /  /__/  /   ______/  /   /  /_____    /  /_____\n");
    printf ("/________/   /________/   /________/   /________/   /________/   /________/\n");
    printf ("===============================================================================\n");
    printf ("1. Release a new slang word\n");
    printf ("2. Search a slang word\n");
    printf ("3. View all slang words starting with a certain prefix word\n");
    printf ("4. View all slang words\n");
    printf ("5. Exit\n");
    while (input<1 || input>5){
        printf (">> ");
        scanf ("%d", &input);getchar();
        if (input<1 || input>5) typingAnimation("Input must be between 1-5!!!");
    }
    switch (input){
        case 1:
                clearScreen();
                int check=0;
                char slang[256], desc[256];
                while (check==0){
                    check++;
                    printf ("Input a new slang word [Must be more than 1 characters and contains no space]: ");
                    scanf ("%[^\n]", slang);getchar();
                    if (strlen(slang)==1){
                        check--;
                    }
                    else {
                        for (int i=0; i<strlen(slang); i++){
                            if (slang[i]==32){
                                check--;
                                break;
                            }
                        }
                    }
                }
                int space=0;
                while (space==0){
                    printf ("Input a new slang word description [Must be more than 2 words]: ");
                    scanf ("%[^\n]", desc);getchar();
                    for (int i=0; i<strlen(desc); i++){
                        if (desc[i]==32){
                            space++;
                        }
                    }
                    if (space==1) space--;
                    else if (space==2){
                        if (desc[strlen(desc)-1]==32) space-=2;
                    }
                }
                insert(root,slang,desc);
                printf ("\n");
                printf ("Successfully released new slang word.\n");
                
                forceEnter();
            break;

        case 2:
            clearScreen();
                int check2=0;
                char slang2[256];
                while (check2==0){
                    check2++;
                    printf ("Input a slang word to be searched [Must be more than 1 characters and contains no space]: ");
                    scanf ("%[^\n]", slang2);getchar();
                    if (strlen(slang2)==1){
                        check2--;
                    }
                    else {
                        for (int i=0; i<strlen(slang2); i++){
                            if (slang2[i]==32){
                                check2--;
                                break;
                            }
                        }
                    }
                }
                search(root,slang2);
                forceEnter();
            break;

        case 3:
            clearScreen();
                char prefix[256];
                printf ("Input a prefix to be searched: ");
                scanf ("%s", prefix);getchar();
                printf ("\n");
                getPrefixSlang(root,prefix,prefix,0);
                forceEnter();
            break;

        case 4:
            viewAll(root,"buffer",0);
            break;

        case 5:
            exitBoogle();
            break;
    }

    return 0;
}