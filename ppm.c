// ppm.c
// Řešení IJC-DU1, příklad b), 9.3.2025
// Autor: Andrej Vadovsky,xvadova00,FIT

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ppm.h"
#include "errors.h"


struct ppm *ppm_read(const char * filename)
{
    FILE *f;
    f=fopen(filename,"rb");
    if(f==NULL)
    {
        warning("Wrong text file %s\n",filename);
        return NULL;
    }
    char buffer[4];
    unsigned xsize=0;
    unsigned ysize=0;
    unsigned number=0;
    if (fscanf(f, "%2s %u %u %u", buffer, &xsize, &ysize, &number) != 4) 
    {
        fclose(f);
        warning("Wrong text file %s\n",filename);
        return NULL;   
    }
    fgetc(f);
    if(strcmp(buffer,"P6")!=0 || number!=255 || xsize>16000 || ysize>16000)
    {
        fclose(f);
        warning("Wrong text file %s\n",filename);
        return NULL;
    }
    ppm *paint;
    paint=calloc(sizeof(ppm)+(xsize*ysize*3),sizeof(char));
    if(paint==NULL)
    {
        warning("Wrong allocation %s\n",filename);
        fclose(f);
        return NULL;
    }
    paint->xsize=xsize;
    paint->ysize=ysize;
    if(fread(paint->data,1,3*xsize*ysize,f)!=3*xsize*ysize)
    {
        warning("Wrong allocation %s\n",filename);
        fclose(f);
        free(paint);
        return NULL;
    }
    fclose(f);
    return paint;
} 
void ppm_free(struct ppm *p)
{
    free(p);
}
