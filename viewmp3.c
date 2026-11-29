/*
 * File        : viewmp3.c
 * Description : Reads all the tags (title, artist, album, year, content
 *               and comment) from an ID3v2.3 mp3 file and displays them.
 * Author      : Sinchana
 * Date        : 24-10-2026
 */

#include<stdio.h>
#include<string.h>
#include "main.h"

/*
 * Function    : viewmp3
 * Description : Goes through all the frames in the tag, stores the ones we
 *               need in a structure and prints them in a table.
 *               The file must already be checked by check_header().
 * Parameters  : filename - name of the mp3 file
 * Returns     : e_success after displaying, e_failure if the file can't be opened
 */
status viewmp3(char *filename)
{
    Mp3Tags tags;                       // holds all the tags in one place
    char frame_id[5];                   // frame name, e.g. TIT2
    char text[100];                     // text read from one frame
    unsigned char tag_size_bytes[4];    // tag size bytes from the header
    unsigned int tag_size;              // total size of the tag (without the 10 byte header)

    memset(&tags,0,sizeof(tags));       // all tags start empty, so missing frames print blank

    FILE *fptr = fopen(filename,"r");
    if(fptr == NULL)
    {
        printf("ERROR: unable to open file %s\n",filename);
        return e_failure;
    }

    // header bytes 6 to 9 hold the tag size; only 7 bits of each byte are used
    fseek(fptr,6,SEEK_SET);
    fread(tag_size_bytes,1,4,fptr);
    tag_size = (tag_size_bytes[0]<<21) | (tag_size_bytes[1]<<14) | (tag_size_bytes[2]<<7) | tag_size_bytes[3];

    fseek(fptr,10,SEEK_SET);            // skip the 10 byte header, first frame starts here

    // read frames one by one until the tag ends
    while(ftell(fptr) + 10 <= 10 + tag_size)    // at least one frame header must fit in the tag
    {
        // stop at padding or at the end of the file
        if(read_frame(fptr,frame_id,text,sizeof(text)) == e_failure)
        {
            break;
        }

        // check which frame it is and copy its text to the matching tag
        if(strcmp(frame_id,"TIT2")==0)          // title
        {
            strcpy(tags.title,text);
        }
        else if(strcmp(frame_id,"TPE1")==0)     // artist
        {
            strcpy(tags.artist,text);
        }
        else if(strcmp(frame_id,"TALB")==0)     // album
        {
            strcpy(tags.album,text);
        }
        else if(strcmp(frame_id,"TYER")==0)     // year
        {
            strncpy(tags.year,text,sizeof(tags.year)-1);
        }
        else if(strcmp(frame_id,"TCON")==0)     // content type / music
        {
            strcpy(tags.content,text);
        }
        else if(strcmp(frame_id,"COMM")==0)     // comment
        {
            // COMM text = 3 bytes language + description + 00 + actual comment
            char *p = text + 3;                 // skip the language (e.g. "eng")
            p = p + strlen(p) + 1;              // skip the description and its 00
            strcpy(tags.comment,p);
        }
        // any other frame is read and ignored
    }

    fclose(fptr);

    // display all the tags in a table
    printf("\n------------------------------------------------------\n");
    printf("        MP3 TAG READER AND EDITOR FOR ID3v2\n");
    printf("------------------------------------------------------\n");
    printf("%-10s : %s\n","TITLE",tags.title);
    printf("%-10s : %s\n","ARTIST",tags.artist);
    printf("%-10s : %s\n","ALBUM",tags.album);
    printf("%-10s : %s\n","YEAR",tags.year);
    printf("%-10s : %s\n","MUSIC",tags.content);
    printf("%-10s : %s\n","COMMENT",tags.comment);
    printf("------------------------------------------------------\n");

    return e_success;
}