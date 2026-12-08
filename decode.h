#ifndef DECODE_H
#define DECODE_H
#include<stdio.h>
#include "types.h"

/*
 * Structure to store information required for
 * decoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */
typedef struct _DecodeInfo
{
    FILE *fptr_stego_image;
    FILE *fptr_output;
    char stego_image_fname[100];
    char output_fname[100];
    char extn_secret_file[10];
    int extn_size;
    long size_secret_file;
}DecodeInfo;


/* Read and validate Decode args from argv */
Status read_and_validate_Decode_args(char *argv[], DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
Status open_decode_files(DecodeInfo *decInfo);

/* Store Magic String */
Status Decode_magic_string(const char *magic_string, DecodeInfo *decInfo);

/*Decode extension size*/
Status Decode_secret_file_extn_size(int size, DecodeInfo *decInfo);

/* Decode secret file extenstion */
Status Decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode secret file size */
Status Decode_secret_file_size(long file_size, DecodeInfo *decInfo);

/* Decode secret file data*/
Status Decode_secret_file_data(DecodeInfo *decInfo);

/* Decode a byte into LSB of image data array */
Status Decode_byte_to_lsb(char *image_buffer,char *decode_char);

// decode a size to lsb
Status Decode_size_to_lsb(int *size, char *imageBuffer);

/* Perform the Decoding */
Status do_Decoding(DecodeInfo *decInfo);

#endif