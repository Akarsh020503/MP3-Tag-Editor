#include "type.h"
//#include <stdlib.h>
#include "view.h"

// Converts ID3 frame codes (TIT2, TALB, etc.) into human-readable names
char* tag_matching(char* input)
{
    // Title frame
    if(strcmp(input, "TIT2") == 0)      
    {                               
        return "TITLE";                 
    }

    // Album frame
    if(strcmp(input, "TALB") == 0)      
    {                               
        return "ALBUM";                 
    }

    // Artist frame
    if(strcmp(input, "TPE1") == 0)      
    {                               
        return "Artist name";                 
    }

    // Year frame
    if(strcmp(input, "TYER") == 0)      
    {                               
        return "Year";                 
    }

    // Genre frame
    if(strcmp(input, "TCON") == 0)      
    {                               
        return "Content type";                 
    }

    // Comment frame
    if(strcmp(input, "COMM") == 0)      
    {                               
        return "Comment";                 
    }

    // Involved people frame
    if(strcmp(input, "IPLS") == 0)      
    {                               
        return "Involved People List";                 
    }

    // Copyright frame
    if(strcmp(input, "TCOP") == 0)      
    {                               
        return "Copyrights";                 
    }

    // Composer frame
    if(strcmp(input, "TCOM") == 0)      
    {                               
        return "Composer";                 
    }

    // If no match found
    return NULL;
}

// Validate file name and store it in structure
Status read_validate(char* input, viewInfo *view_info)
{
    // Check if file has .mp3 extension
    if(strstr(input, ".mp3") == NULL || strcmp(strstr(input, ".mp3"), ".mp3"))
    {
        return failure;
    }

    printf("File name : %s\n", input);

    // Store filename inside structure
    view_info->file_name = input;
    return success;
}

// Read 4-byte tag from file and convert to readable name
Status tag_reading(FILE* fptr, char* name)
{
    char buff[5];

    // Read 4-byte frame name from file
    fread(buff, 1, 4, fptr);

    // Null-terminate string
    buff[4] = '\0';

    // If tag is not recognized
    if(tag_matching(buff) == NULL)
    {
        printf("Tag name is not valid\n");
        return failure;
    }

    // Copy readable tag name into structure
    strcpy(name, tag_matching(buff));

    return success;
}

// Read size of frame from MP3 file
Status find_size(FILE* fptr, int* size)
{
    char buff[4];

    // Read 4 bytes of size
    fread(buff, 1, 4, fptr);

    // Convert bytes to integer size
    for(int j=0; j<4; j++)
    {
        for(int i=7; i>=0; i--)
        {
            if(buff[3-j]&(1<<i))
            {
                *size = (*size) | (1<<(j*7 + i));
            }
        }
    }

    // If size is zero, reading failed
    if(*size == 0)
    {
        return failure;
    }

    return success;
}

// Read actual tag information (text) from file
Status info_reading(FILE* fptr, char* info, int size)
{
    // Read size-1 bytes of data
    fread(info, 1, size-1, fptr);

    // Null-terminate string
    info[size-1] = '\0';

    if(info == NULL)
    {
        return failure;
    }

    return success;
}

// Main function to display MP3 metadata
Status view_file_info(viewInfo *view_info)
{
    // Print header for display
    printf("----------------------------------------------------\n");
    printf("\t\tmp3 file information\n");
    printf("----------------------------------------------------\n");

    // Open MP3 file
    view_info->fptr = fopen(view_info->file_name, "r");

    // Error handling
    if(view_info->fptr == NULL)
    {
        printf("Error : Unable to open file\n");
        return failure;
    }

    // Skip first 10 bytes (ID3 header)
    fseek(view_info->fptr, 10, SEEK_SET);

    if(ftell(view_info->fptr) != 10)
    {
        printf("Header not skipped properly\n");
        return failure;
    }

    // Array to store 6 pieces of metadata
    Content content[6];

    // Read 6 tags from MP3 file
    for(int i=0; i<6; i++)
    {

        // Read tag name
        if(tag_reading(view_info->fptr, content[i].tag_name) == failure)
        {
            printf("Unable to read tag properly in %d info\n", i);
            return failure;
        }

        // Print tag name in formatted way
        printf("%-22s", content[i].tag_name);

        int size = 0;

        // Find size of this tag's information
        if(find_size(view_info->fptr, &size) == failure)
        {
            printf("Unable to find size in %d information\n", i);
            return failure;
        }
        
        // Skip 3-byte flag
        fseek(view_info->fptr, 3, SEEK_CUR);
        
        // Read actual information (artist, title, etc.)
        if(info_reading(view_info->fptr, content[i].info, size) == failure)
        {
            printf("Unable to read information properly in %d info\n", i);
            return failure;
        }

        // Print information
        printf(":\t%s\n", content[i].info);
    }

    return success;
}
