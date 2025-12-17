/*--------------------------------------------------------------------------------------------
* Name          : Unnathi.N
* Date          : 25-06-25
* File          : main.c
* Title         : MP3 Tag reader and editor main file
* Description   : This C program allows user to view and edit MP3 metadata tags via command line 
                  arguments. It supports viewing tag info and editing fields like title, artist,
                  album, year, music and comment. Help and error message guide users on usage.

* Sample I/P-1  : ./a.out
* Sample O/P-1  : ERROR: %s: INVALID ARGUMENTS
                  USAGE:
                  To view please pass like: %s -v mp3filename\n
                  To edit please pass like: %s -e -t/-a/-A/-m/-y/-c changing_text mp3filename
                  To get help pass like: %s --help

* Sample I/P-2  : ./a.out --help
* Sample O/P-2  : HELP MENU
                  1. -v -> to view mp3 file contents
                  2. -e -> to edit mp3 file contents
                       2.1. -t -> to edit song title
                       2.2. -a -> to edit artist name
                       2.3. -A -> to edit album name
                       2.4. -y -> to edit year
                       2.5. -m -> to edit content
                       2.6. -c -> to edit comment

* Sample I/P-3  : ./a.out -v sample.mp3
* Sample O/P-3  : SELECTED VIEW DETAILS
                  MP3 TAG READER AND EDITOR FOR ID3v2
                  TITLE   : Sample song
                  ARTIST  : chatgpt
                  ALBUM   : demo album
                  YEAR    : 2025
                  MUSIC   : chota chota
                  COMMENT : this is sample
                  DETAILS DISPLAYED SUCCESSFULLY

* Sample I/P-4  : ./a.out -e -t "SAMPLE SONG" sample.mp3
* Sample O/P-4  : SUCCESSFULLY UPDATED TIT2
---------------------------------------------------------------------------------------------*/

#include <stdio.h>
#include <string.h>
#include "mp3view.h"
#include "mp3edit.h"

int main(int argc, char *argv[]) {
    if (argc < 2) goto print_error;

    if (strcmp(argv[1], "--help") == 0) {
        printf("HELP MENU\n\n");
        printf("1. -v -> to view mp3 file contents\n");
        printf("2. -e -> to edit mp3 file contents\n\n");
        printf("    2.1. -t -> to edit song title\n");
        printf("    2.2. -a -> to edit artist name\n");
        printf("    2.3. -A -> to edit album name\n");
        printf("    2.4. -y -> to edit year\n");
        printf("    2.5. -m -> to edit content\n");
        printf("    2.6. -c -> to edit comment\n");
        return 0;
    }

    if (strcmp(argv[1], "-v") == 0 && argc == 3) {
        view_mp3_tags(argv[2]);
        return 0;
    }

    if (strcmp(argv[1], "-e") == 0 && argc == 5) {
        edit_mp3_tag(argv[2], argv[3], argv[4]);
        return 0;
    }

print_error:
    printf("ERROR: %s: INVALID ARGUMENTS\n\n", argv[0]);
    printf("USAGE:\n\n");
    printf("To view please pass like: %s -v mp3filename\n", argv[0]);
    printf("To edit please pass like: %s -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n", argv[0]);
    printf("To get help pass like: %s --help\n", argv[0]);
    return 1;
}

