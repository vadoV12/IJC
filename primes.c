// primes.c
// Řešení IJC-DU1, příklad a), 9.3.2025
// Autor: Andrej Vadovsky,xvadova00, FIT

#include <math.h>
#include <time.h>
#include "bitset.h"
#include "eratosthenes.h"
#include "errors.h"

#define LOWEST_PRIME 30

int main() 
{
    bitset_create(array,333000000); 
    if(array[0]<LOWEST_PRIME)
    {
        error_exit("Size of array is too small to print 10 prime numbers");
    }
    unsigned long long size=array[0];
    clock_t start = clock();
    Eratosthenes(array);
    int count=0;
    unsigned long long plnka[10]={0};
    for(unsigned long long i=size-1;i>=1;i--)
    {
        if(bitset_getbit(array,i)==1)
        {
            plnka[count]=i;
            count++; 
        }
        if(count==10)
        {
            for(int p=9;p>=0;p--)
            {
                printf("%lld\n",plnka[p]);   
            }
            break;
        }
    }
    fprintf(stderr, "Time=%.3g\n", (double)(clock() - start) / CLOCKS_PER_SEC);
}