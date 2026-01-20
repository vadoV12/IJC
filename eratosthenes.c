// eratosthenes.c
// Řešení IJC-DU1, příklad a),b), 9.3.2025
// Autor: Andrej Vadovsky,xvadova00,FIT

#include "eratosthenes.h"
#include "errors.h"    
#include <math.h>

void Eratosthenes(bitset_t pole)
{
    unsigned long long size=pole[0];
    bitset_fill(pole,true);
    bitset_setbit(pole,0,false);
    bitset_setbit(pole,1,false);
    unsigned long long index=2;
    unsigned long long n=2;

    while(index<=sqrt(size))
    {
        if(bitset_getbit(pole,index)==1)
        {
            n=2;
            while((index*n)<size)
            {
                bitset_setbit(pole,(index*n),false);
                n++;
            }
        }
        index++;
    }
}
