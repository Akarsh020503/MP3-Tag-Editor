#include <stdio.h>
#include <string.h>
#include "type.h"
#include "edit.h"

 // This function maps user command-line tags (-a, -A, etc.) 
// to actual ID3 MP3 frame names
char* search_tag(char* input)
{
    // Compare user input with different options
    if(strcmp(input, "-a") == 0)      
    {                               
        // Artist tag in ID3 format
        return "TPE1";                 
    }  

    if(strcmp(input, "-A") == 0)      
    {                               
        // Album tag in ID3 format
        return "TALB";                 
    } 

    if(strcmp(input, "-t") == 0)      
    {                               
        // Title tag in ID3 format
        return "TIT2";                 
    }

    if(strcmp(input, "-y") == 0)      
    {                               
        // Year tag in ID3 format
        return "TYER";                 
    }

    if(strcmp(input, "-c") == 0)      
    {                               
        // Genre tag in ID3 format
        return "TCON";                 
    }

    if(strcmp(input, "-C") == 0)      
    {                               
        // Comment tag in ID3 format
        return "COMM";                 
    }

    if(strcmp(input, "-i") == 0)      
    {                               
        // Involved people tag
        return "IPLS";                 
    }

    if(strcmp(input, "-p") == 0)      
    {                               
        // Copyright tag
        return "TCOP";                 
    }

    if(strcmp(input, "-s") == 0)      
    {                               
        // Composer tag
        return "TCOM";                 
    }

    // If no matching tag found
    return NULL;
}

// This function validates whether user input tag and filename are correct
Status read_edit_validate(char* tag, char* fname)
{
    // Check if tag is valid
    if(strcmp(tag, "-a")==0 || strcmp(tag, "-A")==0 || 
       strcmp(tag, "-y")==0 || strcmp(tag, "-t")==0 || 
       strcmp(tag, "-c")==0 || strcmp(tag, "-C")==0 
       || strcmp(tag, "-i") == 0 || strcmp(tag, "-p") == 0 
       || strcmp(tag, "-s") == 0)
    {
        // Check if file is .mp3
        if(strstr(fname, ".mp3") == NULL || strcmp(strstr(fname, ".mp3"), ".mp3"))
        {
            return failure;
        }  
    }
    else
    {
        // Invalid tag
        return failure;
    }
    
    return success;
}

// Copy first 10 bytes (ID3 header) from source to destination
Status copy_header(FILE* src, FILE* dest)
{
    char buff[10];

    // Read 10 bytes from source
    fread(buff, 1, 10, src);

    // Write 10 bytes to destination
    fwrite(buff, 1, 10, dest);

    // Check if both files moved exactly 10 bytes
    if(ftell(src)!=10 || ftell(dest)!=10)
    {
        return failure;
    }
    return success;
}

// Search for user tag in MP3 file
Status tag_copy_search(char* user_tag, FILE* src, FILE* dest)
{
    char buff[5];

    // Read 4 bytes (frame name)
    fread(buff, 1, 4, src);

    // Copy to destination file
    fwrite(buff, 1, 4, dest);

    // Null-terminate string
    buff[4] = '\0';

    // If this frame matches user tag
    if(strcmp(buff, user_tag) == 0)
    {
        return success;
    }
    return failure;
}

// Convert integer size to MP3 sync-safe format and write to file
void copy_user_size(FILE* dest, int len)
{
    char ch;
    for(int i=3; i>=0; i--)
    {
        ch = 0;
        for(int j=7; j>=0; j++)
        {
            if(len & (1<<(i*8 + j)))
            {
                ch = ch | (1<<j);
            }
        }
        fputc(ch, dest);
    }
}

// Read size of frame from source file
Status find_src_size(FILE* fptr, int* size)
{
    char buff[4];

    // Read 4 bytes of size
    fread(buff, 1, 4, fptr);

    // Convert bytes to integer size
    *size = *size>>24 | buff[0];
    *size = *size>>16 | buff[1];
    *size = *size>>8 | buff[2];
    *size = *size>>0 | buff[3];

    printf("Size found : %d\n", *size);

    if(*size == 0)
    {
        return failure;
    }

    printf("Successfully edited\n");
    return success;
}

// Copy 3-byte flag from source to destination
void copy_flag(FILE* src, FILE* dest)
{
    char buff[3];
    fread(buff, 1, 3, src);
    fwrite(buff, 1, 3, dest);
}

// Write user new information into file
void copy_user_data(FILE* dest, char* info)
{
    fwrite(info, 1, strlen(info), dest);
}

// Copy size field as it is
void copy_size(FILE* src, FILE* dest)
{
    char buff[4];
    fread(buff, 1, 4, src);
    fwrite(buff, 1, 4, dest);
}

// Copy actual frame data
void copy_data(int size, FILE* src, FILE* dest)
{
    char buff[size];
    fread(buff, 1, size, src);
    fwrite(buff, 1, size, dest);
}

// Main function that edits MP3 tag information
Status edit_file_info(char* tag, char* info, char* src_fname)
{
    // Open source MP3 file
    FILE* src = fopen(src_fname, "r+");

    // Create temporary file
    FILE* dest = fopen("temp.mp3", "w+");

    if(src == NULL || dest == NULL)
    {
        printf("Error : unable to open %s temp.mp3 file\n", src_fname);
        return failure;
    }
    
    // Copy ID3 header first
    if(copy_header(src, dest) == failure)
    {
        printf("Unable to copy whole header\n");
        return failure;
    }
    printf("Header copied successfully\n");

    // Get actual MP3 tag name
    char* tag_name = search_tag(tag);
    printf("%s\n", tag_name);

    // Search up to 6 frames in file
    for(int i=0; i<6; i++)
    {
        int size = 0;

        // If matching tag found
        if(tag_copy_search(tag_name, src, dest) ==  success)
        {
            // Write new size of user data
            copy_user_size(dest, strlen(info)+1);

            // Get original size
            if(find_src_size(src, &size) == failure)
            {
                printf("Unable to find size in original file information\n");
                return failure;
            }

            // Copy flag
            copy_flag(src, dest);

            // Write new user info
            copy_user_data(dest, info);

            // Skip old data
            fseek(src, size-1, SEEK_CUR);

            break;
        }

        // Copy size of frame
        copy_size(src, dest);

        // Move file pointer back
        fseek(src, -4, SEEK_CUR);

        // Find frame size
        if(find_src_size(src, &size) == failure)
        {
            printf("Unable to find size in original file information\n");
            return failure;
        }

        // Copy flag
        copy_flag(src, dest);

        // Copy old frame data
        copy_data(size-1, src, dest);
    }

    // Copy remaining file data
    int ch;
    while((ch = fgetc(src)) != EOF)
    {
        fputc(ch, dest);
    }

    // Reset file pointers to beginning
    fseek(src,0,SEEK_SET);
    fseek(dest,0,SEEK_SET);

    // Copy temp file back to original file
    while((ch = fgetc(dest)) != EOF)
    {
        fputc(ch, src);
    }

    fclose(src);
    fclose(dest);
    return success;
}
