#ifndef VIEW          // Header guard: prevents multiple inclusion of this file
#define VIEW

#include <stdio.h>      // For FILE, fopen, fread, etc.
#include <string.h>    // For string functions like strcmp, strcpy
#include "type.h"     // Contains Status and type enums

// Structure to store information needed to view MP3 file
typedef struct 
{
    char* file_name;   // Stores name of the mp3 file
    FILE *fptr;       // File pointer for the opened mp3 file
} viewInfo;

// Structure to store each tag and its information
typedef struct
{
    char tag_name[50];    // Human-readable tag name (TITLE, ARTIST, etc.)
    char info[100];      // Actual metadata (song name, artist, etc.)
} Content;

// Validates mp3 file name and initializes viewInfo structure
Status read_validate(char* , viewInfo*);

// Main function that reads and displays mp3 metadata
Status view_file_info(viewInfo*);

// Reads 4-byte ID3 tag from file and converts it to readable name
Status tag_reading(FILE* fptr, char* tag_name);

// Reads actual metadata text from file
Status info_reading(FILE* , char*, int);

// Finds size of each metadata frame in mp3 file
Status find_size(FILE*, int*);

#endif   // End of header guard