/* A.Srinath
   15/11/2026
   Description : The MP3 Tag Reader and Editor is a C programming project that allows users to read, display, and edit ID3 metadata from MP3 audio files.
   It uses file handling concepts to access MP3 files in binary mode and provides options to view and modify individual tags.   
*/   

#include <stdio.h>
#include <string.h>
#include "view.h"
#include "edit.h"

int main(int argc, char *argv[])
{
    if(argc == 3 && strcmp(argv[1], "-v") == 0)
    {
        view_mp3_tags(argv[2]);
    }
    else if(argc == 4 && strcmp(argv[1], "-e") == 0)
    {
        if (strcmp(argv[2], "-t") == 0)
        {
            edit_mp3_tag(argv[3], "TIT2");
        }
        else if(strcmp(argv[2], "-A") == 0)
        {
            edit_mp3_tag(argv[3], "TPE1");
        }
        else if(strcmp(argv[2], "-a") == 0)
        {
            edit_mp3_tag(argv[3], "TALB");
        }
        else if(strcmp(argv[2], "-y") == 0)
        {
            edit_mp3_tag(argv[3], "TYER");
        }
        else if(strcmp(argv[2], "-c") == 0)
        {
            edit_mp3_tag(argv[3], "TCON");
        }
        else if(strcmp(argv[2], "-C") == 0)
        {
             edit_mp3_tag(argv[3], "COMM");
        }
        else
        {
            printf("Invalid tag option\n");
        }        
    }
    else
    {
        printf("Usage :\n");
        printf("./a.out -v Sample.mp3\n");        // View tag Details
        printf("./a.out -e -t Sample.mp3\n");     // Title 
        printf("./a.out -e -A Sample.mp3\n");     // Artiest
        printf("./a.out -e -a Sample.mp3\n");     // Album
        printf("./a.out -e -y Sample.mp3\n");     // Year
        printf("./a.out -e -c Sample.mp3\n");     // Genre
        printf("./a.out -e -C Sample.mp3\n");     // Comment
    }
    return 0;
}


