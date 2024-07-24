#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <unistd.h>

int main() 
{
    DIR *dir;
    struct dirent *ent;

    // Create an "output" directory if it doesn't exist
    system("mkdir -p output");

    // Open the current directory
    if ((dir = opendir(".")) != NULL) 
    {
        // Iterate through each file in the directory
        while ((ent = readdir(dir)) != NULL) 
        {
            char *filename = ent->d_name;
            // Check if the file ends with ".c"
            if (strstr(filename, ".c") != NULL) 
            {
                char foldername[256];
                char command[256];

                // Create a folder name without the ".c" extension
                strncpy(foldername, filename, strlen(filename) - 2);
                foldername[strlen(filename) - 2] = '\0';

                // Create a folder for the .c file
                sprintf(command, "mkdir -p \"%s\"", foldername);
                system(command);

                // Move the .c file into the folder
                sprintf(command, "mv \"%s\" \"%s/\"", filename, foldername);
                system(command);

                // Check if there's a matching .exe file
                // we don't like .exe files cluttering our folders
                char exe_filename[256];
                sprintf(exe_filename, "%s.exe", foldername);
                if (access(exe_filename, F_OK) != -1) {
                    // Move the .exe file into the "output" folder
                    sprintf(command, "mv \"%s\" output/", exe_filename);
                    system(command);
                }

                // Check if there's a matching .o file
                char o_filename[256];
                sprintf(o_filename, "%s.o", foldername);
                if (access(o_filename, F_OK) != -1) {
                    // Move the .o file into the folder
                    sprintf(command, "mv \"%s\" \"%s/\"", o_filename, foldername);
                    system(command);
                }
            }
        }
        closedir(dir);
    } 
    else 
    {
        perror("Error opening directory");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
    // should return without any errors.
}
