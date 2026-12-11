/**
 * An implementation of the bible code but for ASCII characters
 * using the Equidistant letter sequence
 * 
 * 
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 4294967296 // This should be big enough for most texts. May change if it causes havoc
#define MAX_FILE_LENGTH 128
#define MAX_STRING_LEN 128
#define print printf // I've written too much python.

struct info{
    char *string;
    char *file;
};

struct info *init_stuff(int argc, char *argv[]);
void print_help();
char *read_file(char *f, int text_size);
char *clean_input_string(char *s);
int *find_sequence_indeces(char *text, char *s);

int main(int argc, char *argv[]){
    char *s = NULL;
    if(argc <= 1){
        printf("Error | No arguments given use -h\n");
        return -1;
    }
    struct info *inf = init_stuff(argc, argv);
    if (inf == 0) return -1;
    
    s = inf->string;
    
    char *characters = read_file(inf->file, strlen(inf->string));
    int *seq = find_sequence_indeces(characters, s);
    if(seq == 0){
        printf("No match found.");
        return 0;
    }
    printf("Match found at:\n");
    for(int i = 0; i < strlen(s); i++){
        printf("%d\n", seq[i]);
    }
    printf("hit\n");
    
    return 0;
}

/**
 * initialize the command line arguments.
 */
struct info *init_stuff(int argc, char *argv[]){
    struct info *items = malloc(sizeof(struct info));
    items->file = malloc(MAX_FILE_LENGTH);
    items->string = malloc(MAX_STRING_LEN);
    int i = 0;
    while(i < argc){
        if(strcmp(argv[i], "-f") == 0){
            i++;
            items->file = argv[i];
        } else if (strcmp(argv[i], "-s") == 0) {
            i++;
            items->string = argv[i];
        } else if(strcmp(argv[i], "-h") == 0){
            print_help();
            return 0;
        }
        i++;
    }
    if (items->string == 0){
        printf("Error | No string given to search for.");
        exit(-1);
        return 0;
    } else if (items->file == 0){
        print("Error | No File given.");
        exit(-1);
        return 0;
    }
    return items;
    
}

/**
 * Prints out what the arguments for the program.
 */
void print_help(){
    printf("-f [file] -s [string]\n");
    printf("-r search for reverse too.");
}

/**
 * Read the file and convert all characters to lower case and save 0-9.
 */
char *read_file(char *f, int text_size){
    int i = 0;
    FILE *fp = fopen(f, "r");
    char *string = calloc(0, MAX_TEXT_LENGTH); 
    char c;
    if (fp == 0){ 
        return 0;
    }
    
    while((c = fgetc(fp)) != 255){
        string[i] = c;
        i++;
    }
    
    string[i] = '\0';
    
    return string;
}

/**
 * Removes all non alphanumeric characters and lower cases all capital letters.
 */
char *clean_input_string(char *s){
    int l = strlen(s);
    char *string = calloc(0, l + 1);
    int j = 0;
    char c = 0;
    for(int i = 0; i < l; i++){
        c = s[i];
        if(c >= '0' && c <= '9'){
            string[j] = c;
            j++;
        } else if (c >= 'a' && c <= 'z'){
            string[j] = c;
            j++;
        } else if (c >='A' && c <='Z'){
            string[j] = c + 32; // lower case the item.
            j++;
        }
        
    }
    return string;
}

/**
 * Finds the sequence of indeces for the passage.
 * I think this implementation kinda sucks since its O(n^n) time or worse.
 */
int *find_sequence_indeces(char *text, char *s){
    int l = strlen(text);
    int slen = strlen(s);
    int dist = 2; // Minimum distance between characters.
    int *indeces = malloc(sizeof(int) * slen + 1);
    int x = 0; // index of string to look for.
    
    while(dist < l){ // Iterate through each distance.
        // printf("%d\n", dist);
        for(int j = 0; j < dist; j++){ // Search each between one. Could cause this to be absurdly huge.
            for(int i = 0; i < l; i += dist){ // Check for portion of the newly made distance.
                
                if (x == slen) return indeces;
                
                if(text[i + j] == s[x]){
                    indeces[x] = i + j;
                    x++;
                } else {
                    x = 0;
                }
    
            }
        }   
        dist++;    
    }
    indeces = NULL;
    return indeces;
}
