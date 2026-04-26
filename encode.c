#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Encoding Function Definitions */

/*
Function : check_operation_type
Purpose  : Identify whether user selected Encoding (-e) or Decoding (-d).           
Input    : argv[] -> command-line arguments
Returns  : e_encode, e_decode, or e_unsupported
*/
OperationType check_operation_type(char* argv[])
{
    if(argv[1] == NULL)   // if the argument is not provided
    {
        // printf("Error : input not provided! use -e or -d\n");
        return e_unsupported;
    }
    // Checking what user passed the argv[1] by that we have to perform the operation
    if(strcmp(argv[1],"-e") == 0)    
    {
        // printf("INFO: ## Encoding Procedure Started ##\n");
        return e_encode;
    }
    else if(strcmp(argv[1], "-d") == 0)
    {
        printf("#---Decoding Procedure Started---#\n");
        return e_decode;
    }
    else 
    {
        printf("Error : Use the -e or -d  after the ./a.out for the further process!\n");
        return e_unsupported;
    }
}
/*
Function : read_and_validate_encode_args
Purpose  : Validate the input arguments for encoding
Inputs   : argv[] → <input.bmp> <secret.txt> [output.bmp]
Output   : Stores filenames in encInfo structure
Returns  : e_success / e_failure
*/
Status read_and_validate_encode_args(char *argv[], EncodeInfo* encInfo)
{
    // At least source.bmp and secret.txt must be provided
    if(argv[2]==NULL || argv[3]==NULL)  
    {
        printf("Error : Missing required arguments....!\n");
        printf("Usage : ./a.out -e <input.bmp> <secret.txt> [output.bmp]\n");
        return e_failure;
    }
    // Check source image must be .bmp
    if(strstr(argv[2],".bmp") == NULL)
    {
        printf("Error : Source image must be a .bmp file -> %s\n",argv[2]);
        return e_failure;
    }
    encInfo->src_image_fname = argv[2];   // initializing that name as source image name
    
    // Checking secret file must be .txt
    if(strstr(argv[3], ".txt")==NULL)
    {
        printf("Error : Secret file must be a .txt file -> %s\n", argv[3]);  
        return e_failure;
    }
    encInfo->secret_fname = argv[3];
    // If the user didn't provided the output file -> use default
    if (argv[4] == NULL)
    {
        printf("INFO: Output file not provided -> using default: stego.bmp\n");
        encInfo->stego_image_fname = "stego.bmp";
    }
    else
    {
        // Validate output file extension
        char *address;
        address = strstr(argv[4], ".bmp");
        // To check after the '.bmp' there should be nothing
        if (address == NULL || *(address + strlen(".bmp")) != '\0') // by deferencing address we get everything before '.' and after the '.bmp' there should be '\0' present
        {
            printf("INFO: Output File must be a .bmp file only->%s\n", argv[4]);
            printf("INFO: After the .bmp there must be nothing\n");
            return e_failure;
        }
        encInfo->stego_image_fname = argv[4];
    }

    return e_success;
}
/*
Function : do_encoding
Purpose  : Perform all encoding operations step-by-step
*/
Status do_encoding(EncodeInfo* encInfo)
{
    printf("INFO: Opening required files\n");
    if (open_files(encInfo) == e_failure)   // Calling function
    {
        printf("Error : Failure opening file!\n");
        return e_failure;
    }
    printf("INFO: Opened %s\n", encInfo->src_image_fname);
    printf("INFO: Opened %s\n", encInfo->secret_fname);
    printf("INFO: Opened %s\n", encInfo->stego_image_fname);
    printf("INFO: Done\n");

    printf("#---Encoding Procedure Started---#\n");
    // printf("Checking for %s size\n", encInfo->secret_fname);
    /* Check image capacity for secret file */
    if (check_capacity(encInfo) == e_failure)
    {
        printf("Error : capacity of the image is not enough!\n");
        return e_failure;
    }

    /* Copy the BMP header into stego image */
    printf("INFO: Copying Image Header\n");
    if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("Error : cannot copy headers to the destination!\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    /* Encode Magic string */
    printf("INFO: Encoding Magic String Signature\n");
    if (encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
    {
        printf("Error : encoding magic string!\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    /* Encode secret file extn */
    printf("INFO: Encoding %s File Extension\n",encInfo->secret_fname);
    if (encode_secret_file_extn(SECRET_EXTN, encInfo) == e_failure)
    {
        printf("Error : encoding file extension!\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    /* Encode secret file extension size */
    printf("INFO: Encoding %s File Extension Size\n", encInfo->secret_fname);
    if (encode_secret_file_extn_size(encInfo->size_secret_file, encInfo) == e_failure)
    {
        printf("Error : encoding secret file extension size!\n");
    }
    printf("INFO: Done\n");

    /* Encode secret file data */
    printf("INFO: Encoding %s File Data\n", encInfo->secret_fname);
    if (encode_secret_file_data(encInfo) == e_failure)
    {
        printf("Error : encoding secret file data!\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    /* Copy remaining pixels of source image  */
    printf("INFO: Copying Left Over Data\n");
    if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("Error : copying remaining image file data!\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    printf("---------------------------------------------------------\n");
    printf("---Encoding Data Operation is Done Successfully---\n");
    printf("INFO: This File is Created %s\n", encInfo->stego_image_fname);
    printf("---------------------------------------------------------\n");


    return e_success;
}
/*
Function : check_capacity
Purpose  : Ensure source image has enough LSB space
*/
Status check_capacity(EncodeInfo* encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    // printf("Checking for %s size\n", encInfo->secret_fname);
    // printf("Size of secret file = %ld\n", encInfo->size_secret_file);
    // printf("Done. Not empty\n");
    // Required bits are 1. magic string 2. extn 3. extn size 4. file size 5. data
    if(encInfo->image_capacity < (16 + 32 + 32 + 32 + (encInfo->size_secret_file * 8)))
    {
        printf("Error : image capacity should be greater!\n");
        return e_failure;
    }
    return e_success;
}
/*
Function : get_file_size
Purpose  : Return size of secret.txt file in bytes
*/
uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);   // it will move the pointer to the end of the file
    long size = ftell(fptr);    // gives the position of the end of the file
    rewind(fptr);      // moves pointer to the starting position
    return size;
}
/*
Function : get_image_size_for_bmp
Purpose  : Read width & height from BMP header
*/
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);   // width is stored at the 18th pos

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    // printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    // printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3; // 3 bytes per pixel
}
/*
Function : copy_bmp_header
Purpose  : Copy first 54 bytes (header) from source to stego image
*/
Status copy_bmp_header(FILE *fptr_src_image, FILE* fptr_des_image)
{
    char arr[54];
    fseek(fptr_src_image, 0, SEEK_SET);    // pointer should be point at the start of the source file
    fseek(fptr_des_image, 0, SEEK_SET);    // pointer should be point at the start at the destination file
    fread(arr, 54, 1, fptr_src_image);     // read 54 at once
    fwrite(arr, 54, 1, fptr_des_image);    // copy in the des_image at once
    return e_success;
}
/*
Function : encode_magic_string
Purpose  : Encode MAGIC_STRING (#*)
*/
Status encode_magic_string(const char* magic_string,EncodeInfo* encInfo)
{
    // fseek(encInfo->fptr_src_image, 54, SEEK_SET);   // After the bmp header
    encode_data_to_image((char *)magic_string, strlen(magic_string), encInfo->fptr_src_image, encInfo->fptr_stego_image);

    return e_success;
}
/*
Function : encode_data_to_image
Purpose  : Encode 'size' bytes by modifying LSBs of image bytes
*/
Status encode_data_to_image(char* data,int size,FILE* fptr_src_image,FILE* fptr_stego_image)
{
    char str[8];
    for (int i = 0; i < size;i++)
    {
        fread(str, 8, 1, fptr_src_image);    // Read 8 bytes at once 
        encode_byte_to_lsb(data[i], str);    // Encode 1 byte into them
        fwrite(str, 8, 1, fptr_stego_image);  // write it in stego.image
    }

    return e_success;
}
/*
Function : encode_byte_to_lsb
Purpose  : Store one character into 8 image bytes (LSB)
*/
Status encode_byte_to_lsb(char data,char* image_buffer)
{
    for (int i = 0; i < 8;i++)
    {
        image_buffer[i] = image_buffer[i] & 0xFE;   // clear the lsb bit
        image_buffer[i] = image_buffer[i] | ((data >> i) & 1);   // store the secret bit at lsb
    }

    return e_success;
}
/*
Function : encode_secret_file_extn
Purpose  : Encode extension size + extension characters
*/
Status encode_secret_file_extn(const char* file_extn,EncodeInfo* encInfo)
{
    // firstly store the extension size (for e.g'txt=3')
    char extn_size = strlen(file_extn);
    // if we pass extn_size instead of 1 then it will pass 3 bytes and our size is 3 so it is 1 byte so we are passing 1 byte
    if(encode_data_to_image(&extn_size,1,encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_failure)
    {
        return e_failure;
    }
    // To encode the 3 extension characters
    if(encode_data_to_image((char *)file_extn,extn_size,encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_failure)
    {
        return e_failure;
    }
    return e_success;
}
/*
Function : encode_secret_file_extn_size
Purpose  : Encode secret file size (32 bits)
*/
Status encode_secret_file_extn_size(long file_size, EncodeInfo* encInfo)
{
    char buffer[32];    // read 32 bytes = 32 lsb bit places
    fread(buffer, 32, 1, encInfo->fptr_src_image);

    for (int i = 0; i < 32;i++)
    {
        buffer[i] = buffer[i] & 0xFE;   // clear lsb bit 
        buffer[i] = buffer[i] | ((file_size >> i) & 1);    // store to i
    }
    fwrite(buffer, 32, 1, encInfo->fptr_stego_image);   // write 32 bytes
    return e_success;
}
/*
Function : encode_secret_file_data
Purpose  : Encode actual secret file data (byte by byte)
*/
Status encode_secret_file_data(EncodeInfo* encInfo)
{
    char buffer[8];
    char ch;
    // To read secret file character by character
    while(fread(&ch ,1,1,encInfo->fptr_secret)==1)   // it will always return 1 until it reaches EOF
    {
        // To read 8 bytes from the source image
        fread(buffer, 8, 1, encInfo->fptr_src_image);
        // To encode 1 byte(8 bits) into those 8 bytes
        encode_byte_to_lsb(ch, buffer);
        // To write modified 8 bytes to stego image
        fwrite(buffer, 8, 1, encInfo->fptr_stego_image);
    }

    return e_success;
}
/*
Function : copy_remaining_img_data
Purpose  : After encoding, write remaining image bytes
*/
Status copy_remaining_img_data(FILE* fptr_src,FILE* fptr_des)
{
    char ch;
    //copying the data continuously because file size may be large so copy until EOF
    while(fread(&ch, 1, 1, fptr_src) == 1)
    {
        fwrite(&ch, 1, 1, fptr_des);
    }
    return e_success;
}

/* 
Function : open_files
Purpose  : Open source image, secret file, and stego output
Returns  : e_success / e_failure
*/
Status open_files(EncodeInfo *encInfo)
{
    // Open Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }
    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling for fptr
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}