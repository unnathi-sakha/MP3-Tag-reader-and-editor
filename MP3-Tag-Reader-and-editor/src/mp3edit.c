/*---------------------------------------------------------------------------------------------------------
* Name        : Unnathi.N
* Date        : 25-06-25
* File        : mp3edit.c
* Title       : MP3 edit function
* Description : This C file implements editing of MP3 ID3v2.3 tags by locating specific frames and updating
                their content.
----------------------------------------------------------------------------------------------------------*/
// mp3edit.c
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "mp3edit.h"

const char* get_frame_id(const char *option) {
    if (strcmp(option, "-t") == 0) return "TIT2";
    if (strcmp(option, "-a") == 0) return "TPE1";
    if (strcmp(option, "-A") == 0) return "TALB";
    if (strcmp(option, "-y") == 0) return "TYER";
    if (strcmp(option, "-m") == 0) return "TCON";
    if (strcmp(option, "-c") == 0) return "COMM";
    return NULL;
}

void edit_mp3_tag(const char *option, const char *new_text, const char *filename) {
    FILE *fp = fopen(filename, "r+b");
    if (!fp) {
        printf("ERROR: Cannot open file %s\n", filename);
        return;
    }

    char header[10];
    fread(header, 1, 10, fp);
    if (strncmp(header, "ID3", 3) != 0 || header[3] != 3 || header[4] != 0) {
        printf("ERROR: Invalid ID3v2.3 tag\n");
        fclose(fp);
        return;
    }

    const char *target = get_frame_id(option);
    if (!target) {
        printf("ERROR: Invalid tag option\n");
        fclose(fp);
        return;
    }

    char frame_id[5] = {0};
    uint8_t frame_header[10];
    int frame_size;
    long pos;

    while (fread(frame_header, 1, 10, fp) == 10) {
        memcpy(frame_id, frame_header, 4);
        frame_size = (frame_header[4] << 24) | (frame_header[5] << 16) |
                     (frame_header[6] << 8) | frame_header[7];

        if (strcmp(frame_id, target) == 0) {
            pos = ftell(fp);
            fseek(fp, pos, SEEK_SET);

            if (strcmp(target, "COMM") == 0) {
                fseek(fp, 4, SEEK_CUR);
                fwrite(new_text, 1, strlen(new_text), fp);
            } else {
                fputc(0x00, fp);
                fwrite(new_text, 1, strlen(new_text), fp);
            }

            printf("Successfully updated %s\n", frame_id);
            fclose(fp);
            return;
        } else {
            fseek(fp, frame_size, SEEK_CUR);
        }
    }

    printf("ERROR: Frame %s not found\n", target);
    fclose(fp);
}

