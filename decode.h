#ifndef DECODE_H
#define DECODE_H

#include<stdio.h>
#include "types.h"

/* 
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */
typedef struct _DecodeInfo
{
    /* 2 file names */
    char *stego_image_fname;
    char *output_fname;
    /* 2 file pointers */
    FILE *fptr_stego_image;
    FILE *fptr_output;
    /* Decoding extn size */
    int extn_size;

} DecodeInfo;


/* Encoding function prototype */

/* Read and validate Decode args from argv*/
Status read_and_validate_dec_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
Status open_dec_files(DecodeInfo *decInfo);

/* Decode Magic String */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode byte to lsb */
char decode_byte_to_lsb(char *image_bytes);

/* Decode secret file extenstion size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo,char *extn_buffer);

/* Decode secret file extenstion */
Status decode_secret_file_extension(DecodeInfo *decInfo, char *extn_buffer);

/* Decode secret file extenstion size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret data */
Status decode_secret_data(DecodeInfo *decInfo, uint file_size);

#endif