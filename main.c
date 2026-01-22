#include "type.h"     // Contains enum/type definitions like view, edit, help, success, failure
#include "view.h"    // Functions related to viewing MP3 metadata
#include "edit.h"   // Functions related to editing MP3 metadata

// Function prototype: decides whether operation is view/edit/help
type Type_of_operation(const char* );

int main(int argc, char* argv[])
{
    // If no command-line arguments are provided
    if(argc < 2)
    {
        printf("Invalid input in command lines\n");
        return 1;
    }

    // Case: viewing operation (e.g., ./a.out -v song.mp3)
    if(argc == 3)
    {
        // Check if first argument is "-v"
        if(Type_of_operation(argv[1]) != view)
        {
            printf("Invalid arguments\n");
            return 1;
        }

        printf("Operation checked successfully\n");

        // Structure to store MP3 view information
        viewInfo view_info;

        // Validate the MP3 file name and fill structure
        if(read_validate(argv[2], &view_info) == failure)
        {
            printf("Invalid arguments name\n");
            return 1;
        }
        
        // Read and display MP3 tag information
        if(view_file_info(&view_info) == failure)
        {
            printf("Unable to read data properly\n");
            return 1;
        }
    }

    // Case: editing operation (e.g., ./a.out -e -a "Artist" song.mp3)
    else if(argc == 5)
    {
        // Check if first argument is "-e"
        if(Type_of_operation(argv[1]) != edit)
        {
            printf("Invalid arguments\n");
            return 1;
        }

        printf("Operation checked successfully\n");

        // Validate tag and file name
        if(read_edit_validate(argv[2], argv[4]) == failure)
        {
            printf("Invalid arguments name\n");
            return 1;
        }

        printf("Validated successfully\n");
        
        // Perform editing operation
        if(edit_file_info(argv[2], argv[3], argv[4]) == failure)
        {
            printf("Unable to read data properly\n");
            return 1;
        }
    }

    // Case: help command (e.g., ./a.out --help)
    else if(argc == 2)
    {
        if(Type_of_operation(argv[1]) == help)
        {
            printf("-a Modifies Artist name\n"
                   "-A Modifies Album\n"
                   "-t Modifies Title\n"
                   "-y Modifies year\n"
                   "-c Modifies content type\n"
                   "-C Modifies comment\n"
                   "-i Modifies People involved list\n"
                   "-p Modifies copyrights\n"
                   "-s Modifies composer\n");
            return 0;
        }
    }

}

// Function to determine operation type from command line
type Type_of_operation(const char* operation)
{
    // If user enters -v → view mode
    if(!strcmp(operation , "-v"))
    {
        return view;
    }
    // If user enters -e → edit mode
    else if(!strcmp(operation, "-e"))
    {
        return edit;
    }
    // If user enters --help → help mode
    else if(!strcmp(operation, "--help"))
    {
        return help;
    }

    // Any other input is invalid
    return unsupported;
}
