/*---------------------------------------------------------------------------------------------------------
* Name       : Unnathi.N
* Date       : 25-06-25
* File       : mp3edit.h
* Title      : MP3 Edit header file
* Desciption : This header file defines the interface for editing MP3 metadata tags. It declares the edit_mp3_tag
               function, which modifies a specific tag in an MP3 file. 
------------------------------------------------------------------------------------------------------------*/

#ifndef MP3EDIT_H
#define MP3EDIT_H

void edit_mp3_tag(const char *option, const char *new_text, const char *filename);

#endif

