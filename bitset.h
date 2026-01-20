// bitset.h
// Řešení IJC-DU1, příklad a),b), 9.3.2025
// Autor: Andrej Vadovsky,xvadova00,FIT
#ifndef BITSET_H
#define BITSET_H

#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>
#include <stdint.h>
#include "errors.h"

#if UINTPTR_MAX == 0xFFFFFFFF
    typedef uint32_t bitset_sizeof_ul;
#else
    typedef uint64_t bitset_sizeof_ul;
#endif

typedef bitset_sizeof_ul* bitset_t;
typedef bitset_sizeof_ul bitset_index_t;

#define SIZE(velikost) (velikost+(sizeof(bitset_sizeof_ul)*8)-1) / (sizeof(bitset_sizeof_ul)*8)

#define bitset_create(jmeno_pole,velikost) \
    static_assert((velikost) > 0); \
    bitset_sizeof_ul jmeno_pole[SIZE(velikost)+1] = {0}; \
    jmeno_pole[0]=velikost; \

#define bitset_alloc(jmeno_pole, velikost) \
    do{\
        assert(velikost>0 && velikost<__SIZE_MAX__);\
        jmeno_pole=calloc(SIZE(velikost)+1,sizeof(bitset_sizeof_ul)); \
        if (jmeno_pole==NULL) { \
            error_exit("bitset_alloc: Chyba alokace paměti\n",0); \
        } \
        jmeno_pole[0]=velikost; \
    } while(0)

#ifndef USE_INLINE

#define bitset_free(jmeno_pole) \
    do{\
        if (jmeno_pole != NULL) { \
            free(jmeno_pole); \
            jmeno_pole = NULL; \
        } \
    }while (0)
    
#define bitset_size(jmeno_pole) (jmeno_pole[0])

#define bitset_fill(jmeno_pole, bool_výraz)\
    do{\
        if(bool_výraz==false)       \
            for(bitset_index_t index=1;index<jmeno_pole[0];index++)     \
            {           \
                bitset_sizeof_ul unsigned_long_index = (index/(sizeof(bitset_sizeof_ul)*8))+1; \
                bitset_sizeof_ul bit_index = index % (sizeof(bitset_sizeof_ul)*8);  \
                jmeno_pole[unsigned_long_index]&=~(1UL << bit_index); \
            }       \
        if(bool_výraz==true) \
            for(bitset_index_t index=1;index<jmeno_pole[0];index++)     \
            {           \
                bitset_sizeof_ul unsigned_long_index = (index/(sizeof(bitset_sizeof_ul)*8))+1; \
                bitset_sizeof_ul bit_index = index % (sizeof(bitset_sizeof_ul)*8);  \
                jmeno_pole[unsigned_long_index]|=(1UL << bit_index); \
            }   \
    }while (0)

#define bitset_setbit(jmeno_pole,index,bool_výraz)\
    do{\
        if(index >= bitset_size(jmeno_pole)) \
        {       \
        error_exit("bitset_setbit: Index %lu mimo rozsah 0..%lu\n",(bitset_sizeof_ul)index,bitset_size(jmeno_pole),0);\
        }       \
        bitset_sizeof_ul unsigned_long_index = (index/(sizeof(bitset_sizeof_ul)*8)+1); \
        bitset_sizeof_ul bit_index = index % (sizeof(bitset_sizeof_ul)*8);  \
        if(bool_výraz==false) \
        jmeno_pole[unsigned_long_index]&=~(1UL << bit_index); \
        if(bool_výraz==true) \
        jmeno_pole[unsigned_long_index]|=(1UL << bit_index); \
    }while (0)
#define bitset_getbit(jmeno_pole, index) \
    ((index) < bitset_size(jmeno_pole) ? \
    ((index < bitset_size(jmeno_pole)) ? ((jmeno_pole[(index/(sizeof(bitset_sizeof_ul )*8))+1] >> (index % (sizeof(bitset_sizeof_ul )*8))) & 1UL) : 0): \
    (error_exit("bitset_getbit: Index %lu mimo rozsah 0..%lu\n",(bitset_sizeof_ul)(index),bitset_size(jmeno_pole)),0))



#endif

#ifdef USE_INLINE
inline void bitset_free(bitset_t jmeno_pole)
{
    if (jmeno_pole != NULL) { 
        free(jmeno_pole); 
        jmeno_pole = NULL; 
    } 
}

inline void bitset_fill(bitset_t jmeno_pole, bool bool_výraz)
    {
        if(bool_výraz==false)       
            for(bitset_index_t index=1;index<jmeno_pole[0];index++)     
            {           
                bitset_sizeof_ul  unsigned_long_index = (index/(sizeof(bitset_sizeof_ul )*8))+1; 
                bitset_sizeof_ul  bit_index = index % (sizeof(bitset_sizeof_ul)*8);  
                jmeno_pole[unsigned_long_index]&=~(1UL << bit_index); 
            }       
        if(bool_výraz==true) 
            for(bitset_index_t index=1;index<jmeno_pole[0];index++)     
            {           
                bitset_sizeof_ul  unsigned_long_index = (index/(sizeof(bitset_sizeof_ul)*8))+1; 
                bitset_sizeof_ul  bit_index = index % (sizeof(bitset_sizeof_ul )*8);  
                jmeno_pole[unsigned_long_index]|=(1UL << bit_index); 
            }   
    }

inline void bitset_setbit(bitset_t jmeno_pole,bitset_index_t index,bool bool_výraz)
    {
        if(index >= bitset_size(jmeno_pole)) 
        {       
        error_exit("bitset_setbit: Index %lu mimo rozsah 0..%lu\n",(unsigned long)index, bitset_size(jmeno_pole),0);
        }       
        bitset_sizeof_ul  unsigned_long_index =(index / (sizeof(bitset_sizeof_ul)*8))+1; 
        bitset_sizeof_ul  bit_index = index % (sizeof(bitset_sizeof_ul)*8);  
        if(bool_výraz==false) 
        jmeno_pole[unsigned_long_index]&=~(1UL << bit_index); 
        if(bool_výraz==true) 
        jmeno_pole[unsigned_long_index]|=(1UL << bit_index); 
    }
inline int bitset_getbit(bitset_t jmeno_pole,bitset_index_t index)
{    
    if(index >= bitset_size(jmeno_pole))    
    {       
        error_exit("bitset_setbit: Index %lu mimo rozsah 0..%lu\n",(bitset_sizeof_ul)index,bitset_size(jmeno_pole),0);\
    }       
    return ((index < bitset_size(jmeno_pole)) ? ((jmeno_pole[(index/(sizeof(bitset_sizeof_ul )*8))+1] >> (index % (sizeof(bitset_sizeof_ul )*8))) & 1UL) : 0);
}


#endif

#ifdef USE_INLINE
#ifndef __OPTIMIZE__
extern bitset_index_t bitset_size(bitset_t jmeno_pole);
extern void bitset_fill(bitset_t jmeno_pole, bool bool_výraz);
extern void bitset_setbit(bitset_t jmeno_pole,bitset_index_t index,bool bool_výraz);
extern int bitset_getbit(bitset_t jmeno_pole,bitset_index_t index);
extern void bitset_free(bitset_t jmeno_pole);
#endif
#endif
#endif
