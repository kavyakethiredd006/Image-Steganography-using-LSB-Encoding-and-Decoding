#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc, char *argv[])
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;
    int ret = check_operation_type(argv);

    if(ret == e_unsupported)
    {
        printf("invalid args\n");
        return e_unsupported;
    }

    if(ret == e_encode)
    {
        //encoding
       int  ret = read_and_validate_encode_args(argv, &encInfo);
        {
            if(ret == e_failure)
            {
                printf("invalid args\n");
                return e_failure;
            }

            //start encoding
            ret = do_encoding(&encInfo);
            if(ret == e_failure)
            {
                printf("encoding faild");
                return e_failure;
            }
            else
            {
                printf("encoding is sucessfull.....");
                return e_success;
            }

        }
    }
    else if(ret == e_decode)
    {
        //decoding
        /*
            1. call read_and_validate_decode_args(argv, &decInfo)
            2. do_decoding(&decInfo)
        */
      // printf("decode struct\n");
        DecodeInfo decInfo;

    if (read_and_validate_decode_args(argv, &decInfo) == e_failure)
    {
        printf("ERROR: Decoding arguments validation failed\n");
        return e_failure;
    }
    else{
        printf("Decoding arguments validation is a success\n");
        do_decoding(&decInfo);
        // if (do_decoding(&decInfo) == e_failure)
        // {
        //     printf("ERROR: Decoding failed\n");
        //     return e_failure;
        // }
        // else
        // {
        //     printf("Decoding is a success\n");
        //     return e_success;
        // }
    }

    

   // printf("Decoding completed successfully\n");
       


    
}
//decodeing
    }
    

OperationType check_operation_type(char *argv[])
{
    if(argv[1] == NULL)
    {
        return e_unsupported;
    }
    if(strcmp(argv[1],"-e") == 0)
    {
        return e_encode;
    }
    if(strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    else
    {
      return e_unsupported;
    }
   /*
      1.check argv[1] == NULL
      yes-> return e_unsupported

      2.if(strcmp(argv[1], "-e") == 0)
      yes-> return e_encoded

      3.if(strcmp(argv[1],"-d") == 0)
      {

      }

   */
  
    // Step 1 : Check whether the symbol is -e or not true - > return e_encode false -> Step 2
    //Step 2 : Check whether the symbol is -d or not true - > return e_decode false -> return e_unsupported
   // else if(strcmp(argv[1], "-d") == 0 )
    //{
     //   return e_decode;
   // }

}






    
