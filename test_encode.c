/* 
Name        : Swapnil Jagdale
Date        : 05/12/2025
Title       : Image Stegonography using Least Significant Bit (LSB) Technique.
Description : Steganography is the technique of hiding secret data inside another file (called the cover file)
*             in such a way that the presence of the hidden information is not detectable. 
*             This project implements Image Steganography using the LSB (Least Significant Bit) method in a BMP image.
*             A secret text file (.txt) is hidden inside BMP image, and later extracted back without altering the visual appearance of the image.      
*/

#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

/*
Function : main
Purpose  : Entry point of Steganography application.
 *         Handles both Encoding (-e) and Decoding (-d)
 *         based on user input.
Inputs   : argc, argv[] from command line
Returns  : 0 on success, 1 on failure
*/
int main(int argc, char *argv[])
{
    EncodeInfo encInfo;    // Structure to hold encoding bits
    DecodeInfo decInfo;    // Structure to hold decoding bits

    /* Ensure at least 1 argument is provided */
    if (argc < 2)
    {
        printf("Error : No operation provided!\n");
        printf("Usage:\n");
        printf("For Encode : %s -e <input.bmp> <secret.txt> [output.bmp]\n", argv[0]);
        printf("For Decode : %s -d <input.bmp>  [output.txt]\n", argv[0]);

        return 1;  // to prevent the segmentation fault os must know that program is failed
    }

    /* Determine operation type (encode / decode) */

    OperationType op_type = check_operation_type(argv);

    if(op_type == e_encode)
    {
        // Validate encoding arguments
        if(read_and_validate_encode_args(argv, &encInfo)==e_failure)
        {
            printf("Error : validation failed!\n");
            return 1;
        }
        // perform encoding 
        if(do_encoding(&encInfo) == e_failure)
        {
            printf("Error : Encoding Output File\n");
        }
    }

    /* Performing decoding process */
    else if(op_type== e_decode)
    {
        // Validate decoding arguments
        if(read_and_validate_dec_args(argv, &decInfo)==e_failure)
        {
            printf("Error : validation failed!\n");
            return 1;
        }
        // Perform decoding
        if(do_decoding(&decInfo)== e_failure)
        {
            printf("Error : Failure Decoding Input File\n");
        }
    }
    /* Unsupported operation */
    else{
        printf("Error : Unsupported operation use -e or -d!\n");
    }

    return 0;  // Program executed successfully
}
