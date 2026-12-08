#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "edit.h"

int get_size(unsigned char size[])
{
    return ((size[0] & 0x7F) << 21) | ((size[1] & 0x7F) << 14) | ((size[2] & 0x7F) << 7) | (size[3] & 0x7F);
}

void put_size(unsigned char size[], int value)
{
    size[0] = (value >> 21) & 0x7F;
    size[1] = (value >> 14) & 0x7F;
    size[2] = (value >> 7) & 0x7F;
    size[3] = value & 0x7F;
}

void edit_mp3_tag(char *filename, char *tag)
{
    FILE *fp = fopen(filename, "r");

    if(fp == NULL)
    {
        printf("Unable to open file\n");
    }

    unsigned char header[10];

    if(fread(header, 1, 10, fp) != 10 || memcmp(header, "ID3", 3) != 0 || header[3] != 4 || header[5] != 0)
    {
        printf("Unsupported ID3 format\n");
    }

    int old_tag_size = get_size(header + 6);

    unsigned char *body = malloc(old_tag_size ? old_tag_size : 1);

    if(body == NULL)
    {
        printf("Memory allocation failed\n");
    }

    if(fread(body, 1, old_tag_size, fp) != (size_t)old_tag_size)
    {
        printf("Unable to read MP3 tags\n");
    }

    long audio_position = 10L + old_tag_size;

    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);

    if(file_size < audio_position)
    {
        printf("Invalid MP3 size\n");
    }

    long audio_size = file_size - audio_position;

    unsigned char *audio = malloc(audio_size ? audio_size : 1);

    if(audio == NULL)
    {
        printf("Memory allocation failed\n");
    }

    fseek(fp, audio_position, SEEK_SET);

    if(fread(audio, 1, audio_size, fp) != (size_t)audio_size)
    {
        printf("Unable to read audio data\n");
    }

    fclose(fp);

    char new_data[100];

    printf("Enter New tag value: ");

    if(scanf(" %99[^\n]", new_data) != 1)
    {
        printf("Invalid input\n");
    }

    // if(strlen(new_data) < 3)
    // {
    //     printf("Error: Enter at least 3 characters.\n");
    // }

    int old_frame_size = 0;
    int frame_position = -1;
    int position = 0;

    while (position + 10 <= old_tag_size)
    {
        if(body[position] == 0)
            break;

        unsigned char size[4];

        memcpy(size, body + position + 4, 4);

        int current_size = get_size(size);

        if(current_size > old_tag_size - position - 10)
            break;

        if(memcmp(body + position, tag, 4) == 0)
        {
            frame_position = position;
            old_frame_size = current_size;
            break;
        }

        position += 10 + current_size;
    }

    int adding_frame = 0;

    if(frame_position == -1)
    {
        if(strcmp(tag, "TCON") == 0 ||
            strcmp(tag, "TYER") == 0)
        {
            frame_position = position;
            old_frame_size = 0;
            adding_frame = 1;
        }
        else
        {
            printf("Requested tag not found\n");
        }
    }

    int prefix_size = strcmp(tag, "COMM") == 0 ? 5 : 1;

    int new_frame_size = prefix_size + strlen(new_data);

    int new_tag_size;

    if(adding_frame)
        new_tag_size = old_tag_size + 10 + new_frame_size;
    else
        new_tag_size = old_tag_size - 10 - old_frame_size + 10 + new_frame_size;

    if(new_tag_size > 0x0FFFFFFF)
    {
        printf("Tag is too large\n");
    }

    unsigned char *new_body = calloc(1, new_tag_size);

    if(new_body == NULL)
    {
        printf("Memory allocation failed\n");
    }

    int before_size = frame_position;
    int after_position;

    if(adding_frame)
        after_position = frame_position;
    else
        after_position = frame_position + 10 + old_frame_size;

    int after_size = old_tag_size - after_position;

    memcpy(new_body, body, before_size);

    memcpy(new_body + before_size, tag, 4);

    put_size(new_body + before_size + 4, new_frame_size);

    if(!adding_frame)
    {
        memcpy(new_body + before_size + 8, body + frame_position + 8, 2);
    }

    unsigned char *text = new_body + before_size + 10;

    text[0] = 0;

    if(strcmp(tag, "COMM") == 0)
    {
        memcpy(text + 1, "eng", 3);
        text[4] = 0;
    }

    memcpy(text + prefix_size, new_data, strlen(new_data));

    memcpy(new_body + before_size + 10 + new_frame_size, body + after_position, after_size);

    char temp_name[512];

    if(snprintf(temp_name, sizeof(temp_name), "%s.tmp", filename) >= (int)sizeof(temp_name))
    {
        printf("Filename is too long\n");
    }

    FILE *out = fopen(temp_name, "w");

    if(out == NULL)
    {
        printf("Unable to create temporary file\n");
    }

    put_size(header + 6, new_tag_size);

    int success = 1;

    if(fwrite(header, 1, 10, out) != 10 || fwrite(new_body, 1, new_tag_size, out) != (size_t)new_tag_size || fwrite(audio, 1, audio_size, out) != (size_t)audio_size)
    {
        success = 0;
    }
    if(fclose(out) != 0)
    {
        success = 0;
    }
    if(success && rename(temp_name, filename) == 0)
    {    
        printf("Tag updated successfully!\n");
    }
    else
    {
        printf("Unable to save MP3 file\n");
        remove(temp_name);
    }
    free(body);
    free(audio);
    free(new_body);
    return;
}
