#ifndef EDIT          // Header guard: prevents multiple inclusion of this file
#define EDIT

#include <stdio.h>      // Standard I/O functions (fopen, fread, fwrite, etc.)
#include <string.h>    // String functions (strcmp, strlen, etc.)
#include "type.h"     // Contains Status type (success/failure)

// Main function that edits MP3 tag information in the file
Status edit_file_info(char* tag, char* info, char* src_fname);

// (Commented out) Was probably intended for opening files separately
//Status open_files(FILE* src, FILE* dest, char* fname);

// Copies the first 10 bytes of the MP3 header (ID3 header)
Status copy_header(FILE* src, FILE* dest);

// Searches for the user tag in the MP3 file and copies frame name
Status tag_copy_search(char* user_tag, FILE* src, FILE* dest);

// Writes new size of user data in sync-safe format
void copy_user_size(FILE* dest, int len);

// Reads and extracts frame size from the source file
Status find_size(FILE* fptr, int* size);

// Copies 3-byte flag from source to destination
void copy_flag(FILE* src, FILE* dest);

// Writes new user-provided tag information into file
void copy_user_data(FILE* dest, char* info);

// Copies the existing frame size field
void copy_size(FILE* src, FILE* dest);

// Copies frame data of given size
void copy_data(int size, FILE* src, FILE* dest);

// Validates user tag and checks if file is .mp3
Status read_edit_validate(char* , char*);

#endif   // End of header guard
