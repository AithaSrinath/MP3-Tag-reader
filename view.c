#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "view.h"

void view_mp3_tags(char *filename)
{
    FILE *fp = fopen(filename, "r");

    if(fp == NULL)
    {
        printf("Unable to open file\n");
    }

    unsigned char header[10];

    if(fread(header, 1, 10, fp) != 10 || memcmp(header, "ID3", 3) != 0)
    {
        printf("Invalid MP3 ID3 header\n");
    }

    int tag_size = ((header[6] & 0x7F) << 21) | ((header[7] & 0x7F) << 14) | ((header[8] & 0x7F) << 7) | (header[9] & 0x7F);

    printf("\n------------------MP3 TAG DETAILS---------------------\n\n");
    
    char frame[5];
    unsigned char frame_size[4];
    unsigned char flags[2];
    char data[1000];

    char title[100];
    char artist[100];
    char album[100];
    char year[20];
    char genre[100];
    char comment[200];

    int position = 0;
    int year_found = 0;

    while (position + 10 <= tag_size)
    {
        if(fread(frame, 1, 4, fp) != 4)
            break;

        frame[4] = '\0';

        if(frame[0] == 0)
            break;

        if(fread(frame_size, 1, 4, fp) != 4)
            break;

        if(fread(flags, 1, 2, fp) != 2)
            break;

        int data_size = ((frame_size[0] & 0x7F) << 21)|((frame_size[1] & 0x7F) << 14)|((frame_size[2] & 0x7F) << 7)|(frame_size[3] & 0x7F);

        if(data_size <= 0 || position + 10 + data_size > tag_size)
            break;
        
        if(data_size >= sizeof(data))
        {
            fseek(fp, data_size, SEEK_CUR);
            position += 10 + data_size;
            continue;
        }
        if(fread(data, 1, data_size, fp) != (size_t)data_size)
            break;

        data[data_size] = '\0';

        position += 10 + data_size;

        if(frame[0] == 'T' && data_size > 1)
        {
            if(strcmp(frame, "TIT2") == 0)
                strcpy(title, data + 1);

            else if (strcmp(frame, "TPE1") == 0)
                strcpy(artist, data + 1);

            else if (strcmp(frame, "TALB") == 0)
                strcpy(album, data + 1);

            else if (strcmp(frame, "TYER") == 0)
                strcpy(year, data + 1);
           
            else if (strcmp(frame, "TCON") == 0)
                strcpy(genre, data + 1);
        }
        else if (strcmp(frame, "COMM") == 0 && data_size > 5)
        {
            int i = 4;

            while (i < data_size && data[i] != '\0')
               i++;

            if(i < data_size)
                strcpy(comment, data + i + 1);
        }
    }
    printf("ID3 Version :  ID3v2.%d.%d\n\n", header[3], header[4]);
    printf("Title       :  %s\n\n", title);
    printf("Artist      :  %s\n\n", artist);
    printf("Album       :  %s\n\n", album);
    printf("Year        :  %s\n\n", year); 
    printf("Genre       :  %s\n\n", genre); 
    printf("Comment     :  %s\n\n", comment);
    printf("-------------------------------------------------------\n");
    fclose(fp);
}


