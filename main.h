/*
 * File        : main.h
 * Description : Common header for the MP3 Tag Reader and Editor (ID3v2.3).
 *               Holds the status enum, the tag structure and the
 *               prototypes of all functions used across the project.
 * Author      : Sinchana S Shetty
 * Date        : 24-10-2026
 */

#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>      

/* Return type used by the functions to report success or failure */
typedef enum
{
    e_success,          // operation worked
    e_failure           // operation failed
} status;


/* Holds the text of all the tags we read from the mp3 file */
typedef struct
{
    char title[100];    // TIT2 : song title
    char artist[100];   // TPE1 : artist name
    char album[100];    // TALB : album name
    char year[10];      // TYER : year (always 4 characters)
    char content[100];  // TCON : content type / music
    char comment[100];  // COMM : comment
} Mp3Tags;



/* ---------------- help.c ---------------- */
void print_clausage(void);   // prints error and usage when invalid arguments are passed: get it when just ./a.out passed
void print_helpmenu(void);   // prints the help menu: ./a.out --help

/* ---------------- common.c ---------------- */
status mp3_extension(char *filename);   // checks that the file name ends with .mp3
status check_header(char *filename);    // checks .mp3 extension, "ID3" and version 3
status read_frame(FILE *fptr, char *frame_id, char *text, unsigned int max);
                                        // reads one frame: gives back its name and text

/* ---------------- viewmp3.c ---------------- */
status viewmp3(char *filename);         // reads all tags and displays them

/* ---------------- editmp3.c ---------------- */
status editmp3(char *edit_op, char *updated_value, char *filename);
                                        // edits the tag chosen by edit_op with updated_value

#endif