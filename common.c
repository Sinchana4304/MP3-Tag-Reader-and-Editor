/*
 * File        : common.c
 * Description : Functions shared by the view and edit operations:
 *               checking the file (extension, ID3 tag, version) and
 *               reading one frame from the tag.
 * Author      : Sinchana S Shetty
 * Date        : 24-10-2026
 */

#include<stdio.h>
#include<string.h>
#include "main.h"

char buffer[4];                     // to store "ID3" (3 characters + '\0')
unsigned char version_bytes[2];     // ID3 version bytes, e.g. 03 00

/*
 * Function    : mp3_extension
                 (Checks that the file name ends with ".mp3")

 * Parameters  : filename - name of the file passed through the CLA
 * Returns     : e_success if the extension is .mp3, otherwise e_failure
 */
status mp3_extension(char *filename)
{
    // strrchr finds the LAST dot, so a name like ./sample.mp3 also works
    char *ext = strrchr(filename, '.');
    if(ext == NULL  || strcmp(ext,".mp3")!=0)
    {
        return e_failure;
    }
    return e_success;
}

/*
 * Function    : check_header
                 Checks that the file can be used: .mp3 extension, file opens,
 *               starts with "ID3" and the ID3 version is 3 (ID3v2.3).

 * Parameters  : filename - name of the mp3 file
 * Returns     : e_success if all checks pass, otherwise e_failure
                 (the error message is printed here)
 */
status check_header(char *filename)
{
    // check the .mp3 extension
    if(mp3_extension(filename) == e_failure)
    {
        printf("ERROR: %s is not a valid .mp3 file\n",filename);
        print_clausage();
        return e_failure;
    }

    FILE *fptr = fopen(filename,"r");
    if(fptr == NULL)
    {
        printf("ERROR: unable to open file %s\n",filename);
        return e_failure;
    }
    printf("%s opened successfully\n",filename);

    // first 3 bytes of the file must be "ID3"
    fread(buffer,1,3,fptr);
    buffer[3]= '\0';

    if(strcmp(buffer,"ID3")==0)
    {
        printf("ID3 Tag found\n");
    }
    else
    {
        printf("ID3 Tag didnt found\n");
        fclose(fptr);
        return e_failure;
    }

    // next 2 bytes are the version: 03 00 means ID3v2.3
    fread(version_bytes,1,2,fptr);
    unsigned int version =  version_bytes[0];

    if(version==3)
    {
        printf("This is ID3 version %u\n",version);
    }
    else
    {
        printf("This is ID3 version %u\n",version);
        printf("Can't proceed further\n");
        fclose(fptr);
        return e_failure;
    }

    fclose(fptr);
    return e_success;
}

/*
 * Function    : read_frame
 * Description : Reads one frame from the current position of the file.
 *               A frame is: 4 bytes name, 4 bytes size, 2 bytes flags,
 *               1 byte encoding, then the text.
 *               After this call the file pointer is at the start of the next frame.

 * Parameters  : fptr     - file pointer, already at the start of a frame
 *               frame_id - gives back the frame name, e.g. TIT2 (needs 5 bytes)
 *               text     - gives back the text stored in the frame
 *               max      - size of the text array, so it is never overflowed
 * Returns     : e_success if a frame was read, e_failure at padding / end of tag
 */

status read_frame(FILE *fptr, char *frame_id, char *text, unsigned int max)
{
    unsigned char frame_size[4];
    unsigned int size = 0;

    // frame name, 4 characters
    if(fread(frame_id,1,4,fptr) != 4)
    {
        return e_failure;
    }
    
    frame_id[4]='\0';

    if(frame_id[0]=='\0')          // padding (zero bytes), no more frames
    {
        return e_failure;
    }

    // frame size is stored big-endian: the first byte is the most significant
    if(fread(frame_size,1,4,fptr) != 4)
    {
        return e_failure;
    }
    for(int i = 0;i<4;i++)
    {
        size = size | (frame_size[i]<<(8*(3-i)));   // shift 24, 16, 8, 0 bits
    }

    if(size < 1)
    {
        return e_failure;
    }

    fseek(fptr,3,SEEK_CUR);        // skip 2 flag bytes + 1 encoding byte

    unsigned int len = size-1;                       // text length (size minus the encoding byte)
    unsigned int to_read = (len < max-1) ? len : max-1;   // never read more than the array holds

    fread(text,1,to_read,fptr);
    text[to_read]='\0';            // make it a proper string

    if(len > to_read)              // text bigger than our array: skip the rest
    {
        fseek(fptr,len-to_read,SEEK_CUR);
    }
    return e_success;
}