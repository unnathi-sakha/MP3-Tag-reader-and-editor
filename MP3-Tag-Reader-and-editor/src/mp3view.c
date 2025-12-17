/*---------------------------------------------------------------------------------------------------------
* Name        : Unnathi.N
* Date        : 25-06-25
* File        : mp3view.c
* Title       : MP3 view file
* Description : This function reads and displays MP3 metadata such as title, artist, album, music and comment
                from the given MP3 file.
-----------------------------------------------------------------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mp3view.h"
#include<stdint.h>
void view_mp3_tags(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("fopen");
        printf("ERROR: Cannot open file %s\n", filename);
        return;
    }

    // Read 10-byte ID3 header
    unsigned char header[10];
    fread(header, 1, 10, fp);

    // Check for "ID3" signature and version 2.3.0
    if (strncmp((char *)header, "ID3", 3) != 0 || header[3] != 3 || header[4] != 0) {
        printf("ERROR: Not a valid ID3v2.3 file.\n");
        fclose(fp);
        return;
    }

    // Read tag size (synchsafe integer)
    int tag_size = (header[6] << 21) | (header[7] << 14) | (header[8] << 7) | header[9];
    int bytes_read = 0;

    printf("SELECTED VIEW DETAILS\n\nMP3 TAG READER AND EDITOR FOR ID3v2\n\n");

    while (bytes_read < tag_size) {
        unsigned char frame_header[10];

        // Read next frame header
        if (fread(frame_header, 1, 10, fp) < 10)
            break;

        // Check if padding reached (no more frames)
        if (frame_header[0] == 0)
            break;

        // Extract frame ID and size
        char frame_id[5] = {0};
        memcpy(frame_id, frame_header, 4);

        int frame_size = (frame_header[4] << 24) | (frame_header[5] << 16) |
                         (frame_header[6] << 8) | frame_header[7];

        if (frame_size <= 0 || frame_size > 1024)  // simple bounds check
            break;

        // Read frame content
        unsigned char content[1025] = {0};
        if (fread(content, 1, frame_size, fp) < frame_size)
            break;

        // Optional debug print (uncomment to see what's being read)
        // printf("Reading frame: %s | size: %d\n", frame_id, frame_size);

        // Process known frames
        if (strcmp(frame_id, "TIT2") == 0)
            printf("TITLE   : %s\n", content + 1); // Skip encoding byte
        if (strcmp(frame_id, "TPE1") == 0)
            printf("ARTIST  : %s\n", content + 1);
        if (strcmp(frame_id, "TALB") == 0)
            printf("ALBUM   : %s\n", content + 1);
        if (strcmp(frame_id, "TYER") == 0)
            printf("YEAR    : %s\n", content + 1);
        if (strcmp(frame_id, "TCON") == 0)
            printf("MUSIC   : %s\n", content + 1);
        if (strcmp(frame_id, "COMM") == 0) {
            int i = 4;
            while(i < frame_size && content[i] != '\0'){
                i++;
            }
            i++;
            if(i < frame_size)
                printf("COMMENT : %s\n", content + i);
            else
                printf("COMMENT : (empty)\n");
        }
        bytes_read += 10 + frame_size;
    }

    printf("\n--DETAILS DISPLAYED SUCCESSFULLY--\n");

    fclose(fp);
}

