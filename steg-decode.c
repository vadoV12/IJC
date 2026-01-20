   // steg-decode.c
   // Řešení IJC-DU1, příklad b), 9.3.2025
   // Autor: Andrej Vadovsky,xvadova00, FIT
    
    #include <stdio.h>
    #include "ppm.h"
    #include "eratosthenes.h"
    #include "errors.h"
    #include "utf8_check.h"

    #define START_PRIME 101
    void decode(bitset_t array,ppm *paint)
    {
        unsigned char *string;
        string=calloc(sizeof(char)+(paint->xsize*paint->ysize*3)+1,sizeof(char));
        if(string==NULL)
        {
            ppm_free(paint);
            bitset_free(array);
            error_exit("Wrong allocation \n");
        }
        int count=0;
        char buffer=0;
        int bit=0;
        int count2=0;
        for(bitset_index_t index=START_PRIME;index<paint->xsize*paint->ysize*3;index++)
        {
            if(bitset_getbit(array,index)==1)
            {
                buffer |= (paint->data[index] & 1) << bit;
                bit++;
                if(bit==8)
                {
                    if(buffer=='\0')
                    {
                        count2++;
                        break;
                    }
                    string[count]=buffer;
                    bit=0;
                    buffer=0;
                    count++;
                }
            }
        }

        if(count2!=1)
        {
            free(string);
            ppm_free(paint);
            bitset_free(array);
            error_exit("Missing \0\n");
        }

        if (utf8_check(string)!=NULL) {
            ppm_free(paint);
            bitset_free(array);
            free(string);
            error_exit("Message is not UTF-8.\n");
        }

        string[count] = '\0'; 
        printf("%s\n", string);
        free(string); 
    }

int main(int argc, char *argv[])
{
    if(argc!=2)
    {
        warning("No arguments\n");
        return 1;
    }
    ppm *paint;
    if((paint=ppm_read(argv[1]))==NULL)
    {
        return 1;
    }
    bitset_t array;
    bitset_alloc(array,(paint->xsize*paint->ysize*3));
    if(array==NULL)
    {
        warning("Wrong allocation \n");
        ppm_free(paint);
        return 1;
    }
    Eratosthenes(array);
    decode(array,paint);
    ppm_free(paint);
    bitset_free(array);
    return 0;
}