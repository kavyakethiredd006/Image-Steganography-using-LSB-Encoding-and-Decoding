#include <stdio.h>
#include <string.h>
#include "common.h"
#include "encode.h"
#include "types.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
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
    // Do Error handling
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


//do_encode()
//{}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{

    if(argv[2] == NULL)
    {
        printf(".bmp file is not passed please enter .bmp file in command line args\n");
        return e_failure;
    }

    else
    {
        if(strstr(argv[2], ".bmp") == 0)
        {
            printf("Entered invlaied image file name\n");
            return e_failure;
        }
    }

    encInfo->src_image_fname = argv[2];

    if(argv[3] == NULL)
    {
        printf(".txt file is not passed please enter the .txt file name\n");
        return e_failure;
    }

    if(strstr(argv[3], "txt") == NULL)
    {
        printf("Entered invalied secret file name\n");
        return e_failure;
    }

    encInfo-> secret_fname = argv[3];

    if(argv[4] == NULL)
    {
        encInfo->stego_image_fname = "stego.bmp";
    }
    else
    {
     if(strstr(argv[4], ".bmp") == NULL)
     {
        printf("Invalid stego image file name\n");
        return e_failure;
        
     }
     encInfo->stego_image_fname = argv[4];
    }

    char *ch = strchr(encInfo->secret_fname, '.');
    strcpy(encInfo->extn_secret_file, ch);

    return e_success;
    

    /*
    1.check argv[2] ==  NULL
    yes-> print .bmp file not passed
          return failure

    2.check argv[2] having ".bmp" substring?
    check strstr (argv[2], ".bmp") ==NULL // returns address of the string
    yes-> print invalid image file name
          return failure

    3.encInfo->src_image_fname = argv[2] // here that .bmp is stored in structure by dereferencing src_image_fname by  using ->
    4.check argv[3] == NULL
    yes-> printf .txt file is not passed
            retrun failure

    5.check strstr(argv[3], ".txt") == NULL
    yes-> printf invalid sec file name
    return failure

    6.encInfo->sec_fname = argv[3]

    9.return success
    */
}

Status do_encoding(EncodeInfo *encInfo)
{
    int ret;
    ret = open_files(encInfo);
    if(ret == e_failure)
    {
        printf("file fail to open");
        return e_failure;
    }

    ret = check_capacity(encInfo);
    if(ret == e_failure)
    {
        return e_failure;
    }

    printf("before copying header\n");
    printf("src=%lu\n",ftell(encInfo-> fptr_src_image));
    printf("stego=%lu\n",ftell(encInfo-> fptr_stego_image));

    copy_bmp_header(encInfo-> fptr_src_image, encInfo-> fptr_stego_image);
    printf("after copying header\n");
    printf("src=%lu\n",ftell(encInfo-> fptr_src_image));
    printf("stego=%lu\n",ftell(encInfo-> fptr_stego_image));

    encode_magic_string(MAGIC_STRING,encInfo);
    printf("after magic string \n");
    printf("src=%lu\n",ftell(encInfo-> fptr_src_image));
    printf("stego=%lu\n",ftell(encInfo-> fptr_stego_image));

   encode_secret_file_extn_size(strlen(encInfo->extn_secret_file),encInfo);
   printf("after secret file extn size \n");
    printf("src=%lu\n",ftell(encInfo-> fptr_src_image));
    printf("stego=%lu\n",ftell(encInfo-> fptr_stego_image));
    
   encode_secret_file_extn(encInfo->extn_secret_file, encInfo);
   printf("after secret file extn \n");
    printf("src=%lu\n",ftell(encInfo-> fptr_src_image));
    printf("stego=%lu\n",ftell(encInfo-> fptr_stego_image));

    fseek(encInfo->fptr_secret, 0, SEEK_END);
    encInfo->size_secret_file = ftell(encInfo->fptr_secret);
    rewind(encInfo->fptr_secret); 

    
    encode_secret_file_size(encInfo->size_secret_file, encInfo);
    printf("after secret file size \n");
    printf("src=%lu\n",ftell(encInfo-> fptr_src_image));
    printf("stego=%lu\n",ftell(encInfo-> fptr_stego_image));

   encode_secret_file_data(encInfo);
   printf("after secret file data \n");
    printf("src=%lu\n",ftell(encInfo-> fptr_src_image));
    printf("stego=%lu\n",ftell(encInfo-> fptr_stego_image));

    copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image);
     printf("copy remaining image data \n");
    printf("src=%lu\n",ftell(encInfo-> fptr_src_image));
    printf("stego=%lu\n",ftell(encInfo-> fptr_stego_image));

    fclose(encInfo-> fptr_src_image);
    fclose(encInfo-> fptr_secret);
    fclose(encInfo-> fptr_stego_image);

    /*
    1.ret = open files(encInfo)
    2. check ret = failure
    yes-> print open file failed
    return failure
    3.ret = check_capacity(encInfo);
    4.check ret == failure
        return failure
    5.copy header 
    copy_bmp_header(encInfo-> fptr_src_image, encInfo-> fptr_stego_image)
    6. encode_magic_string(MAGIC_STRING , *encInfo)
     7.encode_secret_file_extn_size(strlen(file_extn_secret_size, *encInfo)
     8.Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
    9. cal sec_file_size --> make sure to set offset back to first byte
        9.encode_secret_file_size(sec_file_size, encInfo);
        10.encode_secret_file_data(encInfo);
        11.copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest);
        12.close 3 files
        13. return success
    */
   return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    int size_required;
    int scr_file_size;
    int sec_s;

    
    scr_file_size = get_image_size_for_bmp(encInfo->fptr_src_image);

    fseek(encInfo->fptr_secret, 0, SEEK_END);
    sec_s = ftell(encInfo->fptr_secret);
    rewind(encInfo->fptr_src_image);

    size_required = (strlen(MAGIC_STRING) + 
                          sizeof(int) + 
                          strlen(encInfo->extn_secret_file) + 
                          sizeof(int) + 
                          sec_s)*8 + 54;

    if(size_required <= scr_file_size)
    {
        return e_success;
    }

    return e_failure;

    /*
    1. Calculate no. of bytes needed for  encoding from src file
        count  = (magic_str_len +
        extn_size(int) +
        extn_len +
        file_size(int) +
        file_data_len )*8 + 54

    2. check count <= src_file_size
    yes-> return success
    no-> return failure
    */
}


Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char *temp[54];
    fread(temp, 54, 1, fptr_src_image);

    fwrite(temp, 54, 1, fptr_stego_image);

    return e_success;
    /*
        char temp[55];
        1.fread(fptr_src_image, 54, 1, temp )

        2.fwrite(fptr_dest_image, 54, 1, temp)
        char temp[55];
        fread(fptr_src_image, 54, 1, temp);

        fwrite(fptr_dest_image, 54, 1 temp);

        return success
    */
}
Status encode_byte_to_lsb(unsigned char data, unsigned char *image_buffer)
{
    for (int i = 0; i < 8; i++)
    {
        // Extract the bit from 'data' (starting from MSB)
        int bit = (data >> (7 - i)) & 1;

        // Clear the LSB of the image byte
        image_buffer[i] &= 0xFE;

        // Set the LSB to the extracted bit
        image_buffer[i] |= bit;
    }
    return e_success;
}
Status encode_size_to_lsb(int data, unsigned char *image_buffer)
{
    for (int i = 0; i < 32; i++)
    {
        // Extract the bit from 'data'
        int bit = (data >> (31 - i)) & 1;

        // Clear the LSB of the image byte
        image_buffer[i] &= 0xFE;

        // Set the LSB to the extracted bit
        image_buffer[i] |= bit;
    }
    return e_success;
}

/*Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i=0;i<8;i++)
  {
    char mask = 1<<7-i;
    char bit =data & mask;
    image_buffer[i] = image_buffer[i] & 0xFE;
    bit = bit >> 7-i;
    image_buffer[i] = image_buffer[i] | bit;

  }
}
Status encode_size_to_lsb(char data, char *image_buffer)
{
  for(int i=0;i<32;i++)
  {
    char mask = 1<<31-i;
    char bit =data & mask;
    image_buffer[i] = image_buffer[i] & 0xFE;
    bit = bit >> 31-i;
    image_buffer[i] = image_buffer[i] | bit;

  }
}*/
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
   /* 1. for (i=1; i<=2; i++)
        {
            char temp[8];
            1.read 8 bytes buffer from src file and store to temp array
            2.byte_to_lsb(magic_string[i], temp);
            3.write temp array 8 bytes to stego file
        }
            */
    for(int i=0;i<2;i++)
    {
        char temp[8];
         fread( temp, 1, 8, encInfo->fptr_src_image);
         encode_byte_to_lsb(magic_string[i], temp);
         fwrite(temp, 1, 8, encInfo->fptr_stego_image);
    }
     return e_success;
}


/* Encode secret file extenstion size */
Status encode_secret_file_extn_size(int file_extn_size, EncodeInfo *encInfo)
{
    /*
        char temp_buffer[32];
        1.read 32 bytes buff from src file
        2. call size_to_lsb(file_extn_size, temp_buffer)
        3. write temp_buffer to stego file
    */
   char temp_buffer[32];
    fread(temp_buffer, 1, 32, encInfo->fptr_src_image);
    encode_size_to_lsb(file_extn_size, temp_buffer);
    fwrite(temp_buffer, 1, 32, encInfo->fptr_stego_image);

    return e_success; 

}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    /*
        1.run a loop 0 to file_extn_len-1 times
        {
            1.char temp[8];
            2.read 8 bytes of buffer from src file
            3.call byte_to_lsb(file_extn[i], temp);
            4. write 8 bytes temp to stego file
        }  
    */
      for (int i=0;i<strlen(file_extn); i++)
       {
     char temp[8];
        fread(temp, 1, 8, encInfo->fptr_src_image);
        encode_byte_to_lsb(file_extn[i], temp);
        fwrite(temp, 1, 8, encInfo->fptr_stego_image);
    }

    return e_success;
}

Status encode_secret_file_size(int file_size, EncodeInfo *encInfo)
{

    /*
        1. char temp[32];
        2. read 32 bytes of buff from src file
        3. cal size_to_lsb(file_size, temp);
        4. write temp to stego file
    */
    char temp[32];
    fread(temp, 1, 32, encInfo->fptr_src_image);
    encode_size_to_lsb(file_size, temp);
    fwrite(temp, 1, 32, encInfo->fptr_stego_image);

    return e_success;
}
Status encode_secret_file_data(EncodeInfo *encInfo)
{

    
    /*
        1. run a loop until src_file reaching EOF
        {
            1. read a ch from sec file
            2. read 8 bytes buff from src file
            3.call byte_to_lsb(ch, temp)
            4.write temp to stego file
        }
    */
    char ch;
    char temp[8];
    while ((ch = fgetc(encInfo->fptr_secret)) != EOF)
    {
         
        fread(temp, 1, 8, encInfo->fptr_src_image);
        encode_byte_to_lsb(ch, temp);
        fwrite(temp, 1, 8, encInfo->fptr_stego_image);
    }

    return e_success;
}
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    
    /*
        1. run a loop until src file is reaching EOF
        {
            1. read a 1 byte from src file
            2.write 1 byte to dest file
        }
    */
    int ch;

    // copy till EOF 
    while ((ch = fgetc(fptr_src)) != EOF)
    {
        fputc(ch, fptr_dest);
    }

    return e_success;
}

