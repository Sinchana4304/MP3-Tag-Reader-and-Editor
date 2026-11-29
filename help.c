#include<stdio.h>
#include "main.h"



//cla command usage
void print_clausage(void)
{
     printf("\n----------------------------------------------------------------\n");
    printf("Invlaid Arguements passed throgh the CLA\n");
    printf("To view: ./a.out -v filename.mp3\n");
    printf("To edit: ./a.out -e [-t/-a/-A/-y/-m/-c] filename.mp3\n");
    printf("For help: .a.out --help\n");
     printf("\n----------------------------------------------------------------\n");

}

//to view the help menu
void print_helpmenu()
{
    printf("\n                  Selected Help Menu\n");
    printf("\n----------------------------------------------------------------\n");
    printf("\n                       HELP MENU\n");
    printf("\n----------------------------------------------------------------\n");
    printf("1. -v  -> to view mp3 file content\n");
    printf("2. -e  -> to edit mp3 file content\n");
    printf("      2.1. -t -> to edit song title\n");
    printf("      2.2. -a -> to edit artist name\n");
    printf("      2.3. -A -> to edit album name\n");
    printf("      2.4. -y -> to edit year\n");
    printf("      2.5. -m -> to edit content\n");
    printf("      2.6. -c -> to edit comment\n");
   

}

