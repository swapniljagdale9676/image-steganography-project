#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#include "common.h"
#include "decode.h"
#include "types.h"


// Read and validate decode arguments
Status read_and_validate_dec_args(char* argv[],DecodeInfo* decInfo)
{
    // Check if the input file is not passed
    if(argv[2]==NULL)
    {
        printf("Missing arguments....!\n");
        printf("Usage : ./a.out -d <input file> [output file]\n");
        return e_failure;
    }
    // Validate input file nust be .bmp
    if(strstr(argv[2],".bmp") == NULL)
    {
        printf("Error : input file must be a .bmp %s\n", argv[2]);
        return e_failure;
    }
    // Stores the argument[2] as the input filename
    decInfo->stego_image_fname = argv[2];
    // check if user passed the output.txt filename or not
    if (argv[3] != NULL)
    {
        char str[70];
        strcpy(str, argv[3]);

        // Extract the output file name (before extension)
        char *token = strtok(str, ".");

        decInfo->output_fname = malloc(50);
        strcpy(decInfo->output_fname , token);
    }
    // Default filename
    else
    {
        printf("INFO: Output File not mentioned. Creating stego_decoded.txt as default\n");
        decInfo->output_fname = malloc(50);
        strcpy(decInfo->output_fname, "stego_decoded");
    }

    return e_success;
}
/* 
Function : do_decoding
Purpose  : Main function to decode the stego image into the secret file 
*/
Status do_decoding(DecodeInfo* decInfo)
{
    printf("INFO: Opening required files\n");

    // Opened stego_image_file
    if (open_dec_files(decInfo) == e_failure)
    {
        printf("Error : failure opening file!\n");
        return e_failure;
    }

    printf("INFO: Opened %s\n", decInfo->stego_image_fname);

    // To skip the bmp headers (54 bytes)
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

    // Decode the Magic string
    printf("INFO: Decoding Magic string Signature\n");
    if (decode_magic_string(decInfo) == e_failure)
    {
        printf("Error : decoding magic string!\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    // Decode the Extension size
    printf("INFO: Decoding Output File Extension Size\n");
    char extn_buffer[32];
    if (decode_secret_file_extn_size(decInfo, extn_buffer) == e_failure)
    {
        return e_failure;
    }
    printf("INFO: Done\n");

    // Decode the Extension
    printf("INFO: Decoding Output File Extension\n");
    if (decode_secret_file_extension(decInfo, extn_buffer) == e_failure)
    {
        printf("Error : decoding extension!\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    // opening the output file with the decoded extension
   decInfo->fptr_output = fopen(decInfo->output_fname, "w");
    if (!decInfo->fptr_output)
    {
        printf("Error: Unable to open %s\n", decInfo->output_fname);
        return e_failure;
    }
    printf("INFO: Opened %s\n", decInfo->output_fname);
    printf("INFO: Done. Opened all required files\n");

    // Decode the Secret file size (32 bits)
    printf("INFO: Decoding %s File Size\n", decInfo->output_fname);
    uint secret_file_size = decode_secret_file_size(decInfo);
    if(secret_file_size==0)    
    {
        printf("Error: unable to decode the secret file size!\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    // Decode Secret Data
    printf("INFO: Decoding %s File Data\n", decInfo->output_fname);
    if (decode_secret_data(decInfo, secret_file_size) == e_failure)
    {
        printf("Error : decoding secret data!\n");
        return e_failure;
    }
    printf("INFO: Done\n");
    printf("---------------------------------------------------------\n");
    printf("---Decoding Done Successfully---\n");
    printf("INFO: This File is Created -> %s\n", decInfo->output_fname);
    printf("---------------------------------------------------------\n");


    /*close files*/
    if(decInfo->fptr_stego_image)
        fclose(decInfo->fptr_stego_image);
    if(decInfo->fptr_output)
        fclose(decInfo->fptr_output);

    return e_success;
}
/*
Function : Decode Magic String
Purpose  : Extract 2 characters of Magic string from lsbs and compare
*/
Status decode_magic_string(DecodeInfo *decInfo)
{
    char str[8];    // Temp buffer to read 8 bytes
    char temp[3];   // Decoded String
    temp[2] = '\0';
    for (int i = 0; i < 2; i++)
    {
        // Read 8 bytes from the stego image
        if(fread(str, 1, 8, decInfo->fptr_stego_image)!=8)
        {
            printf("Error : unable to read bytes for magic string!\n");
            return e_failure;
        }
        // Decode one charater
        temp[i] = decode_byte_to_lsb(str);
    }
    // Compare with MAGIC STRING (#*)
    if(strcmp(temp, MAGIC_STRING)!=0)
    {
        printf("Error : Decoded magic string is not equal! decoded = '%s'\n",temp);
        return e_failure;
    }
    return e_success;
}

/*
Function : decode_byte_to_lsb
Purpose  : Extract 8 LSB bits from 8 bytes to form 1 character
*/
char decode_byte_to_lsb(char *image_bytes)
{
    unsigned char ch = 0;
    for (int i = 0; i < 8; i++)
    {
        // Each bit of character is hidden in lsb of each image byte
        ch = ch | ((image_bytes[i] & 1) << i);
    }

    return ch;
}
/*
Function : decode_secret_file_extn_size
Purpose  : Decode extension size (1 byte = 8 bits hidden)
*/
Status decode_secret_file_extn_size(DecodeInfo* decInfo, char* extn_buffer)
{
    char buffer[8];
    // Read 8 bytes -> 1 character worth of bits -> extn size
    if(fread(buffer,1,8,decInfo->fptr_stego_image)!=8)
    {
        printf("Error : unable to read extn size bytes!\n");
        return e_failure;
    }
    decInfo->extn_size = (int) decode_byte_to_lsb(buffer);
    printf("INFO: Decoded Extension Size is %d\n", decInfo->extn_size);
    // To validate extension size cannot be zero
    if(decInfo->extn_size<=0)
    {
        printf("Error : invalid extn size decoded!\n");
        return e_failure;
    }
    return e_success;
}
/*
Function : decode_secret_file_extension
Purpose  : Decode file extension (ex: .txt)
*/
Status decode_secret_file_extension(DecodeInfo* decInfo, char* extn_buffer)
{
    char buffer[8];
    // Read each character of extension
    for (int i = 0; i < decInfo->extn_size; i++)
    {
        if(fread(buffer, 1, 8, decInfo->fptr_stego_image)!=8)
        {
            printf("Error : unable to read extension bytes!\n");
            return e_failure;
        }
        extn_buffer[i] = decode_byte_to_lsb(buffer);
    }
    // terminate the extension with the null('\0') character
    extn_buffer[decInfo->extn_size] = '\0';

    // Append extension to output file name
    strcat(decInfo->output_fname, extn_buffer);

    return e_success;
}
/*
Function : decode_secret_file_size
Purpose  : Decode 32-bit secret file size
*/
uint decode_secret_file_size(DecodeInfo* decInfo)
{
    char buffer[32];
    // Read 32 LSB bits -> secret file size
    if(fread(buffer,1,32,decInfo->fptr_stego_image) != 32)
    {
        printf("Error : cannot read secret file size!\n");
        return 0;
    }
    uint size = 0;
    // Extract each bit and store it in correct position
    // Combine bits to form integer
    for (int i = 0; i < 32; i++)
    {
        size |= (buffer[i] & 1) << i;
    }
    return size;
}
/*
Function : decode_secret_data
Purpose  : Decode actual secret file contents
*/
Status decode_secret_data(DecodeInfo* decInfo, uint file_size)
{
    char buffer[8];
    unsigned char ch;
    // Decode each byte of secret data
    for (int i = 0; i < file_size;i++)
    {
        if(fread(buffer, 1, 8, decInfo->fptr_stego_image) != 8)
        {
            printf("Error : unable to read the secret data!\n");
            return e_failure;
        }
        // Extract byte
        ch = decode_byte_to_lsb(buffer);

        // Write one decoded byte to output file
        if(fputc(ch, decInfo->fptr_output)==EOF)
        {
            printf("Error : unable to write to output file!\n");
            return e_failure;
        }
    }

    return e_success;
}
/*
Function : open_dec_file
Purpose  : Open stego image for decoding
*/
Status open_dec_files(DecodeInfo* decInfo)
{
    // Open BMP in read("r") mode
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    // Do error handling
    if(decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);
        return e_failure;
    }

    // No failure return e_success
    return e_success;
}