/*
 * File        : main.c
 * Description : Entry point of the MP3 Tag Reader and Editor.
 *               Checks the command line arguments and calls the
 *               help, view or edit function accordingly.
 * Author      : Sinchana S Shetty
 * Date        : 24-10-2026
 */

#include<stdio.h>
#include<string.h>
#include "main.h"

/*
 * Function    : main
 * Description : Validates the command line arguments (CLA) and decides
 *               which operation to perform.

 *               ./a.out --help                             -> help menu
 *               ./a.out -v file.mp3                        -> view tags
 *               ./a.out -e -t/-a/-A/-y/-m/-c text file.mp3 -> edit a tag


 * Returns     : e_success (0) on success, e_failure (1) if no arguments were passed
 */

int main(int argc, char* argv[])
{
    if(argc<2)                                  // nothing passed, only ./a.out
    {
        print_clausage();
        return e_failure;
    }

    else if(strcmp(argv[1],"--help")==0)        // ./a.out --help
    {
        print_helpmenu();
    }

    else if((strcmp(argv[1],"-v")==0) && argc==3)   // ./a.out -v file.mp3
    {
        printf("View Option Selected\n");

        // view only if extension, ID3 and version are all fine
        if(check_header(argv[2]) == e_success)
        {
            viewmp3(argv[2]);
        }
    }

    else if((strcmp(argv[1],"-e")==0) && argc==5)   // ./a.out -e -t text file.mp3
    {
        printf("Edit option selected\n");

        // edit only if extension, ID3 and version are all fine
        // argv[2] = edit option, argv[3] = new text, argv[4] = file name
        if(check_header(argv[4]) == e_success)
        {
            editmp3(argv[2],argv[3],argv[4]);
        }
    }

    
    else                                        // any other combination is invalid
    {
        print_clausage();
    }

    return e_success;
}