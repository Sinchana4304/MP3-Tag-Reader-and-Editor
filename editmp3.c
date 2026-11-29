/*
 * File        : editmp3.c
 * Description : Edits one tag (title, artist, album, year, content or comment)
 *               of an ID3v2.3 mp3 file by overwriting the text in its frame.
 * Author      : Sinchana
 * Date        : 24-10-2026
 */

#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include "main.h"

/*
 * Function    : editmp3
 * Description : Finds the frame for the chosen option and overwrites its text.
 *               The new text must fit in the old frame, the rest is padded with zeros.
 *               The file must already be checked by check_header().
 * Parameters  : edit_op       - option: -t title, -a artist, -A album,
 *                               -y year, -m content, -c comment
 *               updated_value - the new text
 *               filename      - name of the mp3 file
 * Returns     : e_success if the tag was changed, otherwise e_failure
 */
status editmp3(char *edit_op,char *updated_value,char *filename)
{
  char frame_id[5];                     // frame we want to edit, e.g. TIT2
  char name[5];                         // frame name read from the file
  unsigned char frame_size[4];          // 4 size bytes of a frame
  unsigned int size = 0;                // frame size as a number
  unsigned int new_len;                 // length of the new text
  unsigned int space;                   // bytes available for text in the frame
  unsigned int desc_len = 0;            // COMM only: length of the description including its 00
  int ch;                               // used to read the COMM description byte by byte
  int found = 0;                        // becomes 1 when the frame is found

  // choose the frame from the edit option
  if(strcmp(edit_op,"-t")==0)
  {
    strcpy(frame_id,"TIT2");            // title
  }
  else if(strcmp(edit_op,"-a")==0)
  {
    strcpy(frame_id,"TPE1");            // artist
  }
  else if(strcmp(edit_op,"-A")==0)
  {
    strcpy(frame_id,"TALB");            // album
  }
  else if(strcmp(edit_op,"-y")==0)
  {
    strcpy(frame_id,"TYER");            // year

    // the year must be exactly 4 digits
    if(strlen(updated_value) != 4)
    {
      printf("ERROR: year must be exactly 4 digits\n");
      return e_failure;
    }
    for(int i = 0;i<4;i++)
    {
      if(!isdigit((unsigned char)updated_value[i]))
      {
        printf("ERROR: year must contain only digits\n");
        return e_failure;
      }
    }
  }
  else if(strcmp(edit_op,"-m")==0)
  {
    strcpy(frame_id,"TCON");            // content type / music
  }
  else if(strcmp(edit_op,"-c")==0)
  {
    strcpy(frame_id,"COMM");            // comment
  }
  else
  {
    print_clausage();                   // invalid option
    return e_failure;
  }

  FILE *fptr = fopen(filename,"r+");    // r+ : read and write without erasing the file
  if(fptr == NULL)
  {
    printf("ERROR: unable to open file %s\n",filename);
    return e_failure;
  }
  printf("%s opened successfully\n",filename);

  fseek(fptr,10,SEEK_SET);              // skip the 10 byte header, first frame starts here

  // go through the frames one by one until we find the one we want
  while(1)
  {
    if(fread(name,1,4,fptr) != 4)       // end of file
    {
      break;
    }
    name[4]='\0';

    if(name[0]=='\0')                   // padding: no more frames
    {
      break;
    }

    if(fread(frame_size,1,4,fptr) != 4)
    {
      break;
    }
    size = 0;                           // reset, because the loop ORs into size
    for(int i = 0;i<4;i++)
    {
      size = size | (frame_size[i]<<(8*(3-i)));   // big-endian: shift 24, 16, 8, 0
    }

    if(strcmp(name,frame_id)==0)        // this is the frame we want
    {
      found = 1;
      break;
    }

    fseek(fptr,size+2,SEEK_CUR);        // not this frame: skip 2 flag bytes + its content
  }

  if(found == 0)
  {
    printf("ERROR: %s frame not found in the file\n",frame_id);
    fclose(fptr);
    return e_failure;
  }

  // move the pointer to the start of the text and find how much space we have
  if(strcmp(frame_id,"COMM")==0)
  {
    // COMM content = 1 encoding + 3 language + description + 00 + comment text
    fseek(fptr,6,SEEK_CUR);             // skip 2 flags + 1 encoding + 3 language bytes

    // read the description byte by byte until its 00 terminator
    while((ch = fgetc(fptr)) != EOF)
    {
      desc_len++;                       // counts the 00 as well
      if(ch == 0)
      {
        break;
      }
    }

    if(size < 4 + desc_len)             // frame is smaller than its own parts: damaged
    {
      printf("ERROR: %s frame is damaged\n",frame_id);
      fclose(fptr);
      return e_failure;
    }
    space = size - 4 - desc_len;        // size minus encoding, language and description
  }
  else
  {
    if(size < 1)
    {
      printf("ERROR: %s frame is damaged\n",frame_id);
      fclose(fptr);
      return e_failure;
    }
    fseek(fptr,3,SEEK_CUR);             // skip 2 flag bytes + 1 encoding byte
    space = size - 1;                   // size minus the encoding byte
  }

  // the new text must fit in the old frame
  new_len = strlen(updated_value);
  if(new_len > space)
  {
    printf("ERROR: new text is too long, this frame can hold only %u characters\n",space);
    fclose(fptr);
    return e_failure;
  }

  fwrite(updated_value,1,new_len,fptr); // write the new text (without '\0')

  for(unsigned int i = new_len;i<space;i++)
  {
    fputc(0,fptr);                      // pad the rest with zeros, so no old characters are left
  }

  printf("%s changed successfully\n",frame_id);

  fclose(fptr);
  return e_success;
}