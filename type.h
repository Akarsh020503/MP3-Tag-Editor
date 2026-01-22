#ifndef TYPES      // Header guard: prevents this file from being included multiple times
#define TYPES

// Enum to represent function success or failure status
typedef enum
{
    success,       // Indicates operation was successful
    failure       // Indicates operation failed
} Status;

// Enum to represent type of operation chosen by user
typedef enum
{
    view,            // For viewing MP3 metadata
    edit,           // For editing MP3 metadata
    help,          // For displaying help menu
    unsupported   // For invalid or unknown command
} type;

#endif         // End of header guard
